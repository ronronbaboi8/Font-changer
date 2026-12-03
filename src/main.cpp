#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/CCLabelBMFont.hpp>

using namespace geode::prelude;

namespace {
    bool g_popupOpen = false;

    constexpr int FONT_COUNT = 2;
    constexpr int COLOR_COUNT = 8;

    constexpr float PANEL_WIDTH = 360.f;
    constexpr float PANEL_HEIGHT = 310.f;

    const char* FONTS[] = {"Default", "Minecraft"};

    const char* COLORS[] = {
        "Original", "Rainbow", "Red", "Orange",
        "Yellow", "Green", "Blue", "Purple"
    };

    std::string getSavedFontStyle() {
        return Mod::get()->getSavedValue<std::string>(
            "font-style", "Default"
        );
    }

    std::string getSavedColorMode() {
        return Mod::get()->getSavedValue<std::string>(
            "color-mode", "Original"
        );
    }

    bool isRainbowAnimationEnabled() {
        return Mod::get()->getSavedValue<bool>("animation", true);
    }

    ccColor3B colorForMode(std::string const& mode) {
        if (mode == "Red") return {255, 75, 75};
        if (mode == "Orange") return {255, 155, 55};
        if (mode == "Yellow") return {255, 230, 65};
        if (mode == "Green") return {80, 230, 100};
        if (mode == "Blue") return {75, 160, 255};
        if (mode == "Purple") return {185, 100, 255};
        return {255, 255, 255};
    }

    ccColor3B rainbowColor(unsigned int index) {
        static const ccColor3B colors[] = {
            {255, 65, 65},
            {255, 145, 45},
            {255, 230, 55},
            {75, 225, 100},
            {65, 155, 255},
            {185, 85, 255}
        };

        return colors[index % 6];
    }

    class FontChangerPopup : public Popup {
    protected:
        int m_font = 0;
        int m_color = 0;
        bool m_animation = true;

        CCNode* m_panel = nullptr;

        CCLabelBMFont* m_fontValue = nullptr;
        CCLabelBMFont* m_colorValue = nullptr;
        CCLabelBMFont* m_animationValue = nullptr;

        void addRect(
            CCPoint position,
            CCSize size,
            ccColor4B color,
