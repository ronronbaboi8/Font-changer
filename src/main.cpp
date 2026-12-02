#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/CCLabelBMFont.hpp>

using namespace geode::prelude;

namespace {
    bool g_popupOpen = false;

    constexpr int FONT_COUNT = 2;
    constexpr int COLOR_COUNT = 8;

    const char* FONTS[] = {
        "Default",
        "Minecraft"
    };

    const char* COLORS[] = {
        "Original",
        "Rainbow",
        "Red",
        "Orange",
        "Yellow",
        "Green",
        "Blue",
        "Purple"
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
        return Mod::get()->getSavedValue<bool>(
            "animation", true
        );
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

        CCLabelBMFont* m_fontValue = nullptr;
        CCLabelBMFont* m_colorValue = nullptr;
        CCLabelBMFont* m_animationValue = nullptr;

        CCLabelBMFont* makeLabel(
            char const* value,
            float scale,
            ccColor3B color = {255, 255, 255}
        ) {
            auto label = CCLabelBMFont::create(
                value, "bigFont.fnt"
            );

            if (!label) return nullptr;

            label->setScale(scale);
            label->setColor(color);

            return label;
        }

        CCMenuItemSpriteExtra* makeButton(
            char const* value,
            SEL_MenuHandler selector,
            float scale = 0.55f
        ) {
            auto label = makeLabel(
                value, scale, {225, 235, 255}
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
            if (!button) return;

            auto menu = CCMenu::create();
            if (!menu) return;

            menu->addChild(button);
            menu->setPosition({0, 0});

            button->setPosition(position);
            m_mainLayer->addChild(menu, 20);
        }

        void addUnderlinedHeading(
            char const* value,
            CCPoint position
        ) {
            auto label = makeLabel(
                value, 0.48f, {205, 225, 255}
            );

            if (!label) return;

            label->setAnchorPoint({0.f, 0.5f});
            label->setPosition(position);

            m_mainLayer->addChild(label, 5);

            auto line = CCLayerColor::create(
                {125, 185, 255, 255},
                72.f,
                1.5f
            );

            if (line) {
                line->setPosition({
                    position.x,
                    position.y - 13.f
                });

                m_mainLayer->addChild(line, 5);
            }
        }

        void addSelectorRow(
            char const* heading,
            float y,
            CCLabelBMFont** value,
            SEL_MenuHandler previous,
            SEL_MenuHandler next
        ) {
            addUnderlinedHeading(
                heading, {40.f, y}
            );

            *value = makeLabel(
                "", 0.48f, {225, 235, 255}
            );

            if (*value) {
                (*value)->setPosition({225.f, y});
                m_mainLayer->addChild(*value, 5);
            }

            auto left = makeButton(
                "<", previous, 0.75f
            );

            auto right = makeButton(
                ">", next, 0.75f
            );

            addMenuButton(left, {155.f, y});
            addMenuButton(right, {300.f, y});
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
                        ? ccColor3B{100, 225, 150}
                        : ccColor3B{255, 110, 110}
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
                "font-style",
                std::string(FONTS[m_font])
            );

            Mod::get()->setSavedValue(
                "color-mode",
                std::string(COLORS[m_color])
            );

            Mod::get()->setSavedValue(
                "animation",
                m_animation
            );

            onClose(nullptr);
        }

    public:
        bool init() {
            if (!Popup::init(
                360.f,
                310.f,
                "GJ_square01.png"
            )) {
                return false;
            }

            auto background = CCSprite::create(
                "Blue Font Changer Menu.png"_spr
            );

            if (background) {
                auto panelSize = m_mainLayer->getContentSize();
                auto imageSize = background->getContentSize();

                if (
                    imageSize.width > 0 &&
                    imageSize.height > 0
                ) {
                    background->setPosition({
                        panelSize.width / 2.f,
                        panelSize.height / 2.f
                    });

                    background->setScaleX(
                        panelSize.width / imageSize.width
                    );

                    background->setScaleY(
                        panelSize.height / imageSize.height
                    );

                    m_mainLayer->addChild(background, -10);
                }
            }

            setTitle(
                "FONT CHANGER",
                "bigFont.fnt",
                0.65f,
                20.f
            );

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

            addUnderlinedHeading(
                "Rainbow Animation",
                {40.f, 108.f}
            );

            m_animationValue = makeLabel(
                "", 0.48f, {255, 255, 255}
            );

            if (m_animationValue) {
                m_animationValue->setPosition({
                    245.f, 108.f
                });

                m_mainLayer->addChild(
                    m_animationValue, 5
                );
            }

            auto toggle = makeButton(
                "Toggle",
                menu_selector(
                    FontChangerPopup::onToggleAnimation
                )
            );

            addMenuButton(toggle, {245.f, 80.f});

            auto apply = makeButton(
                "Apply",
                menu_selector(FontChangerPopup::onApply)
            );

            auto reset = makeButton(
                "Reset",
                menu_selector(FontChangerPopup::onReset)
            );

            addMenuButton(apply, {115.f, 42.f});
            addMenuButton(reset, {245.f, 42.f});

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
        std::string font = fntFile
            ? fntFile
            : "bigFont.fnt";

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
                schedule_selector(
                    FontChangerLabel::updateRainbow
                ),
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

        if (mode == "Original") {
            return;
        }

        if (mode != "Rainbow") {
            CCLabelBMFont::setColor(
                colorForMode(mode)
            );

            return;
        }

        CCLabelBMFont::setColor({
            255, 255, 255
        });

        auto children = this->getChildren();
        if (!children) return;

        for (
            unsigned int i = 0;
            i < children->count();
            i++
        ) {
            auto glyph = typeinfo_cast<CCSprite*>(
                children->objectAtIndex(i)
            );

            if (glyph) {
                glyph->setColor(
                    rainbowColor(i)
                );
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

        for (
            unsigned int i = 0;
            i < children->count();
            i++
        ) {
            auto glyph = typeinfo_cast<CCSprite*>(
                children->objectAtIndex(i)
            );

            if (glyph) {
                glyph->setColor(
                    rainbowColor(i + phase)
                );
            }
        }
    }
};

// Add the custom shortcut logo to the main menu.
class $modify(FontChangerMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto logo = CCSprite::create(
            "Neon Double-Pentagon Aa Logo.png"_spr
        );

        if (!logo) {
            log::error(
                "Font Changer shortcut image could not load"
            );

            return true;
        }

        logo->setScale(0.42f);

        auto button = CCMenuItemSpriteExtra::create(
            logo,
            this,
            menu_selector(
                FontChangerMenuLayer::onOpenFontChanger
            )
        );

        if (!button) {
            return true;
        }

        button->setID("font-changer-shortcut");

        auto menu = CCMenu::create();
        if (!menu) {
            return true;
        }

        menu->addChild(button);

        menu->setPosition({
            CCDirector::sharedDirector()->getWinSize().width - 42.f,
            CCDirector::sharedDirector()->getWinSize().height - 45.f
        });

        this->addChild(menu, 100);

        return true;
    }

    void onOpenFontChanger(CCObject*) {
        if (g_popupOpen) {
            return;
        }

        auto popup = FontChangerPopup::create();
        if (!popup) {
            return;
        }

        g_popupOpen = true;
        popup->show();
    }
};
