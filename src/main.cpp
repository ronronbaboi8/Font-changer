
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

        // Dedicated panel: all popup elements use this coordinate space.
        CCNode* m_panel = nullptr;

        CCLabelBMFont* m_fontValue = nullptr;
        CCLabelBMFont* m_colorValue = nullptr;
        CCLabelBMFont* m_animationValue = nullptr;

        // Draw a rectangle centered at the requested position.
        void addRect(
            CCPoint position,
            CCSize size,
            ccColor4B color,
            int z = 0
        ) {
            if (!m_panel) return;

            auto rect = CCLayerColor::create(
                color, size.width, size.height
            );

            if (!rect) return;

            // CCLayerColor uses a bottom-left anchor.
            rect->setAnchorPoint({0.f, 0.f});

            rect->setPosition({
                position.x - size.width / 2.f,
                position.y - size.height / 2.f
            });

            m_panel->addChild(rect, z);
        }

        // Create the dedicated panel and position it at screen center.
        bool createPanel() {
            if (!m_mainLayer) return false;

            auto mainSize = m_mainLayer->getContentSize();

            m_panel = CCNode::create();
            if (!m_panel) return false;

            m_panel->setContentSize({
                PANEL_WIDTH,
                PANEL_HEIGHT
            });

            m_panel->setAnchorPoint({0.5f, 0.5f});

            m_panel->setPosition({
                mainSize.width / 2.f,
                mainSize.height / 2.f
            });

            m_mainLayer->addChild(m_panel, 5);

            return true;
        }

        // Build the dark panel and its blue/purple neon border.
        void buildBackground() {
            float w = PANEL_WIDTH;
            float h = PANEL_HEIGHT;

            // Main dark background.
            addRect(
                {w / 2.f, h / 2.f},
                {w - 10.f, h - 10.f},
                {5, 9, 29, 255},
                -10
            );

            // Outer blue border.
            addRect(
                {w / 2.f, h - 7.f},
                {w - 12.f, 5.f},
                {25, 125, 255, 255},
                -9
            );

            addRect(
                {w / 2.f, 7.f},
                {w - 12.f, 5.f},
                {65, 75, 255, 255},
                -9
            );

            addRect(
                {7.f, h / 2.f},
                {5.f, h - 12.f},
                {25, 125, 255, 255},
                -9
            );

            addRect(
                {w - 7.f, h / 2.f},
                {5.f, h - 12.f},
                {105, 55, 245, 255},
                -9
            );

            // Inner accent line.
            addRect(
                {w / 2.f, h - 19.f},
                {w - 34.f, 2.f},
                {35, 85, 190, 255},
                -8
            );

            // Small purple accent.
            addRect(
                {w - 43.f, h - 19.f},
                {45.f, 3.f},
                {135, 65, 255, 255},
                -7
            );

            // Divider above the bottom buttons.
            addRect(
                {w / 2.f, 72.f},
                {w - 48.f, 3.f},
                {30, 115, 245, 255},
                1
            );
        }

        CCLabelBMFont* makeLabel(
            char const* value,
            float scale,
            ccColor3B color = {235, 240, 255}
        ) {
            auto label = CCLabelBMFont::create(
                value, "bigFont.fnt"
            );

            if (!label) return nullptr;

            label->setScale(scale);
            label->setColor(color);

            return label;
        }

        void addLabel(
            char const* value,
            CCPoint position,
            float scale,
            ccColor3B color = {235, 240, 255}
        ) {
            auto label = makeLabel(value, scale, color);
            if (!label || !m_panel) return;

            label->setPosition(position);
            m_panel->addChild(label, 10);
        }

        // Underlined section labels.
        void addHeading(
            char const* value,
            CCPoint position,
            float lineWidth
        ) {
            auto label = makeLabel(
                value, 0.43f, {65, 165, 255}
            );

            if (!label || !m_panel) return;

            label->setAnchorPoint({0.f, 0.5f});
            label->setPosition(position);
            m_panel->addChild(label, 10);

            addRect(
                {
                    position.x + lineWidth / 2.f,
                    position.y - 14.f
                },
                {lineWidth, 2.5f},
                {30, 130, 255, 255},
                9
            );
        }

        // A small bordered box behind a selected value.
        void addValueBox(float y) {
            addRect(
                {225.f, y},
                {108.f, 36.f},
                {25, 105, 225, 255},
                2
            );

            addRect(
                {225.f, y},
                {100.f, 28.f},
                {5, 12, 38, 255},
                3
            );
        }

        // Arrow and action buttons.
        CCMenuItemSpriteExtra* makeButton(
            char const* value,
            SEL_MenuHandler selector,
            float scale = 0.55f
        ) {
            auto label = makeLabel(
                value, scale, {235, 245, 255}
            );

            if (!label) return nullptr;

            return CCMenuItemSpriteExtra::create(
                label, this, selector
            );
        }

        void addMenuButton(
            CCMenuItemSpriteExtra* button,
            CCPoint position
        ) {
            if (!button || !m_panel) return;

            auto menu = CCMenu::create();
            if (!menu) return;

            menu->addChild(button);
            menu->setPosition({0.f, 0.f});
            button->setPosition(position);

            m_panel->addChild(menu, 20);
        }

        void addSelectorRow(
            char const* heading,
            float y,
            CCLabelBMFont** value,
            SEL_MenuHandler previous,
            SEL_MenuHandler next
        ) {
            addHeading(heading, {32.f, y}, 72.f);
            addValueBox(y);

            *value = makeLabel(
                "", 0.43f, {240, 245, 255}
            );

            if (*value && m_panel) {
                (*value)->setPosition({225.f, y});
                m_panel->addChild(*value, 10);
            }

            // Existing arrow backgrounds.
            addRect(
                {155.f, y},
                {34.f, 34.f},
                {20, 105, 235, 255},
                3
            );

            addRect(
                {300.f, y},
                {34.f, 34.f},
                {85, 65, 235, 255},
                3
            );

            addMenuButton(
                makeButton("<", previous, 0.65f),
                {155.f, y}
            );

            addMenuButton(
                makeButton(">", next, 0.65f),
                {300.f, y}
            );
        }

        void refresh() {
            if (m_fontValue) {
                m_fontValue->setString(FONTS[m_font]);
            }

            if (m_colorValue) {
                m_colorValue->setString(COLORS[m_color]);
            }

            if (m_animationValue) {
                m_animationValue->setString(
                    m_animation ? "ON" : "OFF"
                );

                m_animationValue->setColor(
                    m_animation
                        ? ccColor3B{85, 230, 155}
                        : ccColor3B{255, 100, 110}
                );
            }
        }

        void onFontLeft(CCObject*) {
            m_font = (m_font + FONT_COUNT - 1) % FONT_COUNT;
            refresh();
        }

        void onFontRight(CCObject*) {
            m_font = (m_font + 1) % FONT_COUNT;
            refresh();
        }

        void onColorLeft(CCObject*) {
            m_color = (m_color + COLOR_COUNT - 1) % COLOR_COUNT;
            refresh();
        }

        void onColorRight(CCObject*) {
            m_color = (m_color + 1) % COLOR_COUNT;
            refresh();
        }

        void onToggleAnimation(CCObject*) {
            m_animation = !m_animation;
            refresh();
        }

        void onReset(CCObject*) {
            m_font = 0;
            m_color = 0;
            m_animation = true;
            refresh();
        }

        void onApply(CCObject*) {
            Mod::get()->setSavedValue(
                "font-style", std::string(FONTS[m_font])
            );

            Mod::get()->setSavedValue(
                "color-mode", std::string(COLORS[m_color])
            );

            Mod::get()->setSavedValue(
                "animation", m_animation
            );

            onClose(nullptr);
        }

    public:
        bool init() {
            if (!Popup::init(
                360.f, 310.f, "GJ_square01.png"
            )) {
                return false;
            }

            // Hide the original popup background.
            if (m_bgSprite) {
                m_bgSprite->setVisible(false);
            }

            // All custom UI now belongs to its own panel.
            if (!createPanel()) {
                return false;
            }

            buildBackground();

            // Title.
            addLabel(
                "FONT CHANGER",
                {180.f, 278.f},
                0.62f,
                {75, 175, 255}
            );

            // Title underline.
            addRect(
                {180.f, 260.f},
                {210.f, 3.f},
                {35, 120, 255, 255},
                9
            );

            addRect(
                {270.f, 260.f},
                {35.f, 3.f},
                {130, 65, 255, 255},
                10
            );

            // Load saved options.
            auto savedFont = getSavedFontStyle();
            auto savedColor = getSavedColorMode();

            for (int i = 0; i < FONT_COUNT; i++) {
                if (savedFont == FONTS[i]) {
                    m_font = i;
                }
            }

            for (int i = 0; i < COLOR_COUNT; i++) {
                if (savedColor == COLORS[i]) {
                    m_color = i;
                }
            }

            m_animation = isRainbowAnimationEnabled();

            // Font and color selectors.
            addSelectorRow(
                "Font",
                220.f,
                &m_fontValue,
                menu_selector(FontChangerPopup::onFontLeft),
                menu_selector(FontChangerPopup::onFontRight)
            );

            addSelectorRow(
                "Color",
                165.f,
                &m_colorValue,
                menu_selector(FontChangerPopup::onColorLeft),
                menu_selector(FontChangerPopup::onColorRight)
            );

            // Rainbow animation row.
            addHeading(
                "Rainbow Animation",
                {32.f, 108.f},
                145.f
            );

            addRect(
                {276.f, 108.f},
                {82.f, 34.f},
                {25, 110, 240, 255},
                3
            );

            addRect(
                {276.f, 108.f},
                {74.f, 26.f},
                {5, 12, 38, 255},
                4
            );

            m_animationValue = makeLabel(
                "", 0.48f, {255, 255, 255}
            );

            if (m_animationValue) {
                m_animationValue->setPosition({276.f, 108.f});
                m_panel->addChild(m_animationValue, 10);
            }

            addMenuButton(
                makeButton(
                    "Toggle",
                    menu_selector(FontChangerPopup::onToggleAnimation),
                    0.38f
                ),
                {276.f, 83.f}
            );

            // Bottom action buttons.
            addRect(
                {112.f, 41.f},
                {118.f, 42.f},
                {20, 105, 235, 255},
                3
            );

            addRect(
                {112.f, 41.f},
                {110.f, 34.f},
                {5, 12, 38, 255},
                4
            );

            addRect(
                {246.f, 41.f},
                {118.f, 42.f},
                {95, 65, 245, 255},
                3
            );

            addRect(
                {246.f, 41.f},
                {110.f, 34.f},
                {5, 12, 38, 255},
                4
            );

            addMenuButton(
                makeButton(
                    "Apply",
                    menu_selector(FontChangerPopup::onApply),
                    0.52f
                ),
                {112.f, 41.f}
            );

            addMenuButton(
                makeButton(
                    "Reset",
                    menu_selector(FontChangerPopup::onReset),
                    0.52f
                ),
                {246.f, 41.f}
            );

            refresh();
            return true;
        }

        static FontChangerPopup* create() {
            auto ret = new FontChangerPopup();

            if (ret && ret->init()) {
                ret->autorelease();
                return ret;
            }

            CC_SAFE_DELETE(ret);
            return nullptr;
        }

        void onClose(CCObject* sender) override {
            g_popupOpen = false;
            Popup::onClose(sender);
        }
    };
}

// Font and color changes for bitmap labels.
class $modify(FontChangerLabel, CCLabelBMFont) {
    bool initWithString(
        const char* str,
        const char* fntFile,
        float width,
        CCTextAlignment alignment,
        CCPoint imageOffset
    ) {
        std::string font = fntFile ? fntFile : "bigFont.fnt";

        if (getSavedFontStyle() == "Minecraft") {
            font = "Minecraft.fnt"_spr;
        }

        bool result = CCLabelBMFont::initWithString(
            str,
            font.c_str(),
            width,
            alignment,
            imageOffset
        );

        if (result) {
            applyFontChangerStyle();

            this->schedule(
                schedule_selector(FontChangerLabel::updateRainbow),
                0.12f
            );
        }

        return result;
    }

    void setColor(const ccColor3B& color) {
        CCLabelBMFont::setColor(color);
        applyFontChangerStyle();
    }

    void applyFontChangerStyle() {
        auto mode = getSavedColorMode();

        if (mode == "Original") return;

        if (mode != "Rainbow") {
            CCLabelBMFont::setColor(colorForMode(mode));
            return;
        }

        CCLabelBMFont::setColor({255, 255, 255});

        auto children = this->getChildren();
        if (!children) return;

        for (unsigned int i = 0; i < children->count(); i++) {
            auto glyph = typeinfo_cast<CCSprite*>(
                children->objectAtIndex(i)
            );

            if (glyph) {
                glyph->setColor(rainbowColor(i));
            }
        }
    }

    void updateRainbow(float) {
        if (
            getSavedColorMode() != "Rainbow" ||
            !isRainbowAnimationEnabled()
        ) {
            return;
        }

        static unsigned int phase = 0;
        ++phase;

        auto children = this->getChildren();
        if (!children) return;

        for (unsigned int i = 0; i < children->count(); i++) {
            auto glyph = typeinfo_cast<CCSprite*>(
                children->objectAtIndex(i)
            );

            if (glyph) {
                glyph->setColor(rainbowColor(i + phase));
            }
        }
    }
};

// Main-menu shortcut logo. Intentionally unchanged.
class $modify(FontChangerMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto logo = CCSprite::create(
            "Neon Double-Pentagon Aa Logo.png"_spr
        );

        if (!logo) {
            log::error("Font Changer shortcut image could not load");
            return true;
        }

        logo->setScale(0.12f);

        auto button = CCMenuItemSpriteExtra::create(
            logo,
            this,
            menu_selector(FontChangerMenuLayer::onOpenFontChanger)
        );

        if (!button) return true;

        button->setID("font-changer-shortcut");

        auto menu = CCMenu::create();
        if (!menu) return true;

        menu->addChild(button);

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        menu->setPosition({
            winSize.width - 35.f,
            winSize.height - 35.f
        });

        this->addChild(menu, 100);

        return true;
    }

    void onOpenFontChanger(CCObject*) {
        if (g_popupOpen) return;

        auto popup = FontChangerPopup::create();
        if (!popup) return;

        g_popupOpen = true;
        popup->show();
    }
};
