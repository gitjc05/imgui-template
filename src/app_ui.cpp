/**
 * @file app_ui.cpp
 * @brief Implementation of the primary image and text-panel ImGui workspace.
 */

#include "app_ui.h"

#include <algorithm>
#include <cstdint>
#include <utility>

#include <imgui.h>

#include "opencv_texture.h"

AppUi::AppUi(Texture2D& primaryTexture) noexcept : primaryTexture_(primaryTexture) {}

void AppUi::applyUpdate(UiUpdate update) {
    if (update.primaryImage.has_value()) {
        uploadCvMat(primaryTexture_, *update.primaryImage);
    }
    if (update.rightColumnItems.has_value()) {
        setRightColumnItems(std::move(*update.rightColumnItems));
    }
    if (update.lowerRowItems.has_value()) {
        setLowerRowItems(std::move(*update.lowerRowItems));
    }
}

void AppUi::setRightColumnItems(std::vector<std::string> items) noexcept {
    rightColumnItems_ = std::move(items);
}

void AppUi::setLowerRowItems(std::vector<std::string> items) noexcept {
    lowerRowItems_ = std::move(items);
}

void AppUi::renderTextItems(const std::vector<std::string>& items) {
    ImGuiListClipper clipper;
    clipper.Begin(static_cast<int>(items.size()));
    while (clipper.Step()) {
        for (int index = clipper.DisplayStart; index < clipper.DisplayEnd; ++index) {
            ImGui::Bullet();
            ImGui::SameLine();
            ImGui::TextUnformatted(items[static_cast<std::size_t>(index)].c_str());
        }
    }
}

void AppUi::render() {
    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);

    constexpr ImGuiWindowFlags workspaceFlags =
        ImGuiWindowFlags_NoDecoration |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoSavedSettings |
        ImGuiWindowFlags_NoBringToFrontOnFocus;

    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0F);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0F);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0F, 0.0F));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.0F, 0.0F));
    ImGui::Begin("Workspace", nullptr, workspaceFlags);

    const ImVec2 available = ImGui::GetContentRegionAvail();
    constexpr float aspectRatio = 512.0F / 384.0F;
    const float rightReserve = std::min(240.0F, available.x * 0.30F);
    const float lowerReserve = std::min(180.0F, available.y * 0.30F);
    const float imageWidth = std::max(
        1.0F,
        std::min(available.x - rightReserve, (available.y - lowerReserve) * aspectRatio));
    const float imageHeight = imageWidth / aspectRatio;
    const ImVec2 displaySize(imageWidth, imageHeight);

    ImGui::Image(
        static_cast<ImTextureID>(static_cast<std::intptr_t>(primaryTexture_.id())),
        displaySize);

    ImGui::SameLine(0.0F, 0.0F);
    ImGui::BeginChild("Text column", ImVec2(0.0F, imageHeight), ImGuiChildFlags_Borders);
    ImGui::TextUnformatted("Text column");
    ImGui::Separator();
    renderTextItems(rightColumnItems_);
    ImGui::EndChild();

    ImGui::BeginChild("Lower text section", ImVec2(0.0F, 0.0F), ImGuiChildFlags_Borders);
    ImGui::TextUnformatted("Lower text section");
    ImGui::Separator();
    renderTextItems(lowerRowItems_);
    ImGui::EndChild();

    ImGui::End();
    ImGui::PopStyleVar(4);
}
