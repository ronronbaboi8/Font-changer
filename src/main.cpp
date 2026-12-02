
#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/CCLabelBMFont.hpp>

using namespace geode::prelude;

namespace {

    static bool g_fontChangerOpen = false;

    static std::string getSelectedFont() {
        auto font = Mod::get()->getSavedValue<std::string>(
            "font-style", "Default"
        );

        if (font == "Minecraft") {
            return "Minecraft.fnt"_spr;
        }

        return "bigFont.fnt";
    }

    static std::string getSelectedColor() {
        return Mod::get()->getSavedValue<std::string>(
            "color-mode", "Original"
        );
    }

    static bool getRainbowAnimation() {
        return Mod::get()->getSavedValue<bool>(
            "animation", true
        );
    }

    static ccColor3B getTextColor() {
        auto color = getSelectedColor();

        if (color == "Red") return {255, 80, 80};
        if (color == "Orange") return {255, 155, 65};
        if (color == "Yellow") return {255, 230, 70};
        if (color == "Green") return {90, 230, 110};
        if (color == "Blue") return {85, 160, 255};
        if (color == "Purple") return {190, 120, 255};

        return {255, 255, 255};
    }

    static const char* FONTS[] = {
        "Default",
        "Minecraft"
    };

    static const char* COLORS[] = {
        "Original",
        "Rainbow",
        "Red",
        "Orange",
        "Yellow",
        "Green",
        "Blue",
        "Purple"
    };

    constexpr int FONT_COUNT = 2;
    constexpr int COLOR_COUNT = 8;

    class FontChangerPopup : public CCLayerColor {
    protected:

        int m_font = 0;
        int m_color = 0;
        bool m_animation = true;

        CCLabelBMFont* m_fontValue = nullptr;
        CCLabelBMFont* m_colorValue = nullptr;
        CCLabelBMFont* m_animationValue = nullptr;
        CCLabelBMFont* m_preview = nullptr;

        bool init() {
            if (!CCLayerColor::initWithColor({0, 0, 0, 170})) {
                return false;
            }

            auto win = CCDirector::sharedDirector()->getWinSize();

            this->setContentSize(win);
            this->setTouchEnabled(true);

            auto savedFont = Mod::get()->getSavedValue<std::string>(
                "font-style", "Default"
            );

            auto savedColor = Mod::get()->getSavedValue<std::string>(
                "color-mode", "Original"
            );

            for (int i = 0; i < FONT_COUNT; i++) {
                if (savedFont == FONTS[i]) m_font = i;
            }

            for (int i = 0; i < COLOR_COUNT; i++) {
                if (savedColor == COLORS[i]) m_color = i;
            }

            m_animation = getRainbowAnimation();

            auto panel = CCLayerColor::create(
                {35, 25, 55, 250},
                360.f,
                265.f
            );

            panel->setPosition({
                (win.width - 360.f) / 2.f,
                (win.height - 265.f) / 2.f
            });

            this->addChild(panel, 1);

            auto title = CCLabelBMFont::create(
                "Font Changer",
                "bigFont.fnt"
            );

            title->setScale(0.65f);
            title->setPosition({180.f, 235.f});
            title->setColor({195, 145, 255});
            panel->addChild(title);

            auto close = makeButton(
                "X",
                this,
                menu_selector(FontChangerPopup::onClose)
            );

            close->setPosition({335.f, 235.f});

            auto closeMenu = CCMenu::create(close, nullptr);
            closeMenu->setPosition({0, 0});
            panel->addChild(closeMenu, 5);

            addRow(
                panel,
                "Font",
                185.f,
                &m_fontValue,
                menu_selector(FontChangerPopup::onFontLeft),
                menu_selector(FontChangerPopup::onFontRight)
            );

            addRow(
                panel,
                "Color",
                135.f,
                &m_colorValue,
                menu_selector(FontChangerPopup::onColorLeft),
                menu_selector(FontChangerPopup::onColorRight)
            );

            auto animationTitle = CCLabelBMFont::create(
                "Rainbow Animation",
                "bigFont.fnt"
            );

            animationTitle->setScale(0.43f);
            animationTitle->setAnchorPoint({0.f, 0.5f});
            animationTitle->setPosition({25.f, 85.f});
            panel->addChild(animationTitle);

            m_animationValue = CCLabelBMFont::create(
                "",
                "bigFont.fnt"
            );

            m_animationValue->setScale(0.48f);
            m_animationValue->setPosition({280.f, 85.f});
            panel->addChild(m_animationValue);

            auto toggle = makeButton(
                "Toggle",
                this,
                menu_selector(FontChangerPopup::onToggleAnimation)
            );

            toggle->setPosition({280.f, 55.f});

            auto toggleMenu = CCMenu::create(toggle, nullptr);
            toggleMenu->setPosition({0, 0});
            panel->addChild(toggleMenu, 5);

            m_preview = CCLabelBMFont::create(
                "Font Changer!",
                "bigFont.fnt"
            );

            m_preview->setScale(0.55f);
            m_preview->setPosition({180.f, 35.f});
            panel->addChild(m_preview);

            auto apply = makeButton(
                "Apply",
                this,
                menu_selector(FontChangerPopup::onApply)
            );

            apply->setPosition({105.f, 12.f});

            auto reset = makeButton(
                "Reset",
                this,
                menu_selector(FontChangerPopup::onReset)
            );

            reset->setPosition({255.f, 12.f});

            auto bottomMenu = CCMenu::create(
                apply,
                reset,
                nullptr
            );

            bottomMenu->setPosition({0, 0});
            panel->addChild(bottomMenu, 5);

            refreshValues();

            panel->setScale(0.8f);
            panel->runAction(
                CCEaseBackOut::create(
                    CCScaleTo::create(0.2f, 1.f)
                )
            );

            return true;
        }

        CCMenuItemSpriteExtra* makeButton(
            const char* text,
            CCObject* target,
            SEL_MenuHandler selector
        ) {
            auto label = CCLabelBMFont::create(
                text,
                "bigFont.fnt"
            );

            if (!label) return nullptr;

            label->setScale(0.45f);

            return CCMenuItemSpriteExtra::create(
                label,
                target,
                selector
            );
        }

        void addRow(
            CCLayerColor* panel,
            const char* name,
            float y,
            CCLabelBMFont** value,
            SEL_MenuHandler left,
            SEL_MenuHandler right
        ) {
            auto heading = CCLabelBMFont::create(
                name,
                "bigFont.fnt"
            );

            heading->setScale(0.5f);
            heading->setAnchorPoint({0.f, 0.5f});
            heading->setPosition({25.f, y});
            panel->addChild(heading);

            *value = CCLabelBMFont::create(
                "",
                "bigFont.fnt"
            );

            (*value)->setScale(0.48f);
            (*value)->setPosition({210.f, y});
            panel->addChild(*value);

            auto previous = makeButton("<", this, left);
            auto next = makeButton(">", this, right);

            previous->setPosition({135.f, y});
            next->setPosition({300.f, y});

            auto menu = CCMenu::create(
                previous,
                next,
                nullptr
            );

            menu->setPosition({0, 0});
            panel->addChild(menu, 5);
        }

        void refreshValues() {
            m_fontValue->setString(FONTS[m_font]);
            m_colorValue->setString(COLORS[m_color]);

            m_animationValue->setString(
                m_animation ? "ON" : "OFF"
            );

            m_animationValue->setColor(
                m_animation
                    ? ccColor3B{100, 235, 130}
                    : ccColor3B{255, 100, 100}
            );

            if (m_color == 1) {
                m_preview->setColor({255, 100, 220});
            }
            else if (m_color == 2) {
                m_preview->setColor({255, 80, 80});
            }
            else if (m_color == 3) {
                m_preview->setColor({255, 155, 65});
            }
            else if (m_color == 4) {
                m_preview->setColor({255, 230, 70});
            }
            else if (m_color == 5) {
                m_preview->setColor({90, 230, 110});
            }
            else if (m_color == 6) {
                m_preview->setColor({85, 160, 255});
            }
            else if (m_color == 7) {
                m_preview->setColor({190, 120, 255});
            }
            else {
                m_preview->setColor({255, 255, 255});
            }
        }

        void onFontLeft(CCObject*) {
            m_font = (m_font + FONT_COUNT - 1) % FONT_COUNT;
            refreshValues();
        }

        void onFontRight(CCObject*) {
            m_font = (m_font + 1) % FONT_COUNT;
            refreshValues();
        }

        void onColorLeft(CCObject*) {
            m_color = (m_color + COLOR_COUNT - 1) % COLOR_COUNT;
            refreshValues();
        }

        void onColorRight(CCObject*) {
            m_color = (m_color + 1) % COLOR_COUNT;
            refreshValues();
        }

        void onToggleAnimation(CCObject*) {
            m_animation = !m_animation;
            refreshValues();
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

            FLAlertLayer::create(
                "Font Changer",
                "Settings saved! Restart Geometry Dash to refresh text that was already created.",
                "OK"
            )->show();

            onClose(nullptr);
        }

        void onReset(CCObject*) {
            m_font = 0;
            m_color = 0;
            m_animation = true;
            refreshValues();
        }

        void onClose(CCObject*) {
            g_fontChangerOpen = false;

            this->runAction(
                CCSequence::create(
                    CCFadeOut::create(0.12f),
                    CCCallFunc::create(
                        this,
                        callfunc_selector(
                            FontChangerPopup::removeFromParent
                        )
                    ),
                    nullptr
                )
            );
        }

    public:

        static FontChangerPopup* create() {
            auto ret = new FontChangerPopup();

            if (ret && ret->init()) {
                ret->autorelease();
                return ret;
            }

            CC_SAFE_DELETE(ret);
            return nullptr;
        }
    };

}

// Apply selected font to BMFont labels created by the game.
class $modify(FontChangerLabel, CCLabelBMFont) {

    bool initWithString(
        const char* str,
        const char* fntFile,
        float width,
        CCTextAlignment alignment,
        CCPoint imageOffset
    ) {
        auto selected = getSelectedFont();

        if (selected == "Minecraft.fnt"_spr) {
            return CCLabelBMFont::initWithString(
                str,
                selected.c_str(),
                width,
                alignment,
                imageOffset
            );
        }

        return CCLabelBMFont::initWithString(
            str,
            fntFile,
            width,
            alignment,
            imageOffset
        );
    }

    void setColor(const ccColor3B& color) {
        auto mode = getSelectedColor();

        if (mode == "Original") {
            CCLabelBMFont::setColor(color);
            return;
        }

        if (mode == "Rainbow") {
            CCLabelBMFont::setColor({255, 100, 220});
            return;
        }

        CCLabelBMFont::setColor(getTextColor());
    }
}

class $modify(FontChangerMenuLayer, MenuLayer) {

    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto label = CCLabelBMFont::create(
            "Aa",
            "bigFont.fnt"
        );

        if (!label) return true;

        label->setScale(0.5f);
        label->setColor({190, 145, 255});

        auto button = CCMenuItemSpriteExtra::create(
            label,
            this,
            menu_selector(
                FontChangerMenuLayer::onOpenFontChanger
            )
        );

        if (!button) return true;

        button->setID("font-changer-shortcut"_spr);

        auto menu = CCMenu::create();
        menu->addChild(button);

        auto win = CCDirector::sharedDirector()->getWinSize();

        menu->setPosition({
            win.width - 30.f,
            win.height - 34.f
        });

        this->addChild(menu, 100);

        return true;
    }

    void onOpenFontChanger(CCObject*) {
        if (g_fontChangerOpen) return;

        auto popup = FontChangerPopup::create();

        if (popup) {
            g_fontChangerOpen = true;
            this->addChild(popup, 999);
        }
    }
};
