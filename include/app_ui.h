#pragma once

#include <string>
#include <vector>

#include "texture_2d.h"
#include "ui_update.h"

class AppUi {
public:
    explicit AppUi(Texture2D& primaryTexture) noexcept;

    void applyUpdate(UiUpdate update);
    void setRightColumnItems(std::vector<std::string> items) noexcept;
    void setLowerRowItems(std::vector<std::string> items) noexcept;
    void render();

private:
    static void renderTextItems(const std::vector<std::string>& items);

    Texture2D& primaryTexture_;
    std::vector<std::string> rightColumnItems_;
    std::vector<std::string> lowerRowItems_;
};
