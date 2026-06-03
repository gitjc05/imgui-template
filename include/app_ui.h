/**
 * @file app_ui.h
 * @brief Dear ImGui workspace layout and GUI-thread update application.
 */

#pragma once

#include <string>
#include <vector>

#include "texture_2d.h"
#include "ui_update.h"

/**
 * @brief Owns the displayed UI state and renders the primary image/text layout.
 *
 * OpenGL and ImGui calls are intentionally kept on the GUI thread.
 */
class AppUi {
public:
    /**
     * @brief Binds the UI to the texture used by the primary image panel.
     * @param primaryTexture Texture updated and rendered by this UI.
     */
    explicit AppUi(Texture2D& primaryTexture) noexcept;

    /**
     * @brief Applies a queued producer update on the GUI thread.
     * @param update Optional image/list payloads moved into UI state.
     */
    void applyUpdate(UiUpdate update);

    /**
     * @brief Replaces the right-column text items.
     * @param items Items to display in the scrollable right column.
     */
    void setRightColumnItems(std::vector<std::string> items) noexcept;

    /**
     * @brief Replaces the lower-section text items.
     * @param items Items to display in the scrollable lower section.
     */
    void setLowerRowItems(std::vector<std::string> items) noexcept;

    /**
     * @brief Renders the complete workspace for the current frame.
     */
    void render();

private:
    /**
     * @brief Renders visible list rows using ImGui clipping.
     */
    static void renderTextItems(const std::vector<std::string>& items);

    Texture2D& primaryTexture_;
    std::vector<std::string> rightColumnItems_;
    std::vector<std::string> lowerRowItems_;
};
