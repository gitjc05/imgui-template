/**
 * @file main.cpp
 * @brief Application entry point and single-threaded queue-handoff demo.
 */

#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

#include <glad/glad.h>
#include <opencv2/core.hpp>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include "app_ui.h"
#include "texture_2d.h"
#include "ui_update.h"

namespace {
constexpr int kImageWidth = 512;
constexpr int kImageHeight = 384;

/**
 * @brief Logs GLFW errors to stderr.
 */
void glfwErrorCallback(int error, const char* description) {
    std::cerr << "GLFW error " << error << ": " << description << '\n';
}

/**
 * @brief Creates the sample 512x384 BGR image published through the UI queue.
 */
cv::Mat makeDemoImage() {
    cv::Mat image(kImageHeight, kImageWidth, CV_8UC3);
    for (int y = 0; y < kImageHeight; ++y) {
        cv::Vec3b* row = image.ptr<cv::Vec3b>(y);
        for (int x = 0; x < kImageWidth; ++x) {
            const bool alternate = ((x / 32) + (y / 32)) % 2 == 0;
            row[x] = cv::Vec3b(
                static_cast<std::uint8_t>(alternate ? 205 : 145),
                static_cast<std::uint8_t>(alternate ? 125 : 75),
                static_cast<std::uint8_t>(alternate ? 40 : 20));
        }
    }
    return image;
}

/**
 * @brief Builds sample text items for the scrollable panels.
 */
std::vector<std::string> makeItems(const std::string& label, int count) {
    std::vector<std::string> items;
    items.reserve(static_cast<std::size_t>(count));
    for (int index = 1; index <= count; ++index) {
        items.push_back(label + " " + std::to_string(index));
    }
    return items;
}
} // namespace

/**
 * @brief Initializes GLFW/ImGui, drains queued updates, and runs the render loop.
 */
int main() {
    glfwSetErrorCallback(glfwErrorCallback);
    if (glfwInit() == GLFW_FALSE) {
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(1024, 720, "ImGui OpenGL Template", nullptr, nullptr);
    if (window == nullptr) {
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);
    if (gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)) == 0) {
        std::cerr << "Failed to initialize GLAD\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    {
        Texture2D primaryTexture;
        AppUi ui(primaryTexture);
        UiUpdateQueue updates;
        if (!updates.tryPublish(UiUpdate{
                .primaryImage = makeDemoImage(),
                .rightColumnItems = makeItems("Column item", 80),
                .lowerRowItems = makeItems("Lower row item", 80),
            })) {
            std::cerr << "Failed to queue initial UI update\n";
        }

        while (glfwWindowShouldClose(window) == GLFW_FALSE) {
            glfwPollEvents();

            UiUpdate update;
            if (updates.tryConsumeLatest(update)) {
                ui.applyUpdate(std::move(update));
            }

            ImGui_ImplOpenGL3_NewFrame();
            ImGui_ImplGlfw_NewFrame();
            ImGui::NewFrame();
            ui.render();

            ImGui::Render();
            int displayWidth = 0;
            int displayHeight = 0;
            glfwGetFramebufferSize(window, &displayWidth, &displayHeight);
            glViewport(0, 0, displayWidth, displayHeight);
            glClearColor(0.07F, 0.07F, 0.09F, 1.0F);
            glClear(GL_COLOR_BUFFER_BIT);
            ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
            glfwSwapBuffers(window);
        }
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
