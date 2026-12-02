#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

namespace {
    constexpr const char* FONTS[] = {"Default", "Minecraft", "Pixel", "Arcade"};
    constexpr const char* COLORS[] = {"Original", "Rainbow", "Red", "Orange", "Yellow", "Green", "Blue", "Purple", "Gradient"};
    constexpr int FONT_COUNT = 4;
    constexpr int COLOR_COUNT = 9;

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
            if (!CCLayerColor::initWithColor({0, 0, 0, 155})) return false;
            auto win = CCDirector::sharedDirector()->getWinSize();
            this->setContentSize(win);
            this->setTouchEnabled(true);

            m_font = this->findIndex(FONTS, FONT_COUNT, Mod::get()->getSavedValue<std::string>("font-style", "Default"));
            m_color = this->findIndex(COLORS, COLOR_COUNT, Mod::get()->getSavedValue<std::string>("color-mode", "Original"));
            m_animation = Mod::get()->getSavedValue<bool>("animation", true);

            auto panel = CCLayerColor::create({24, 17, 45, 248}, 370.f, 258.f);
            panel->setAnchorPoint({0.5f, 0.5f});
            panel->setPosition({win.width / 2.f, win.height / 2.f});
            this->addChild(panel, 1);

            auto title = CCLabelBMFont::create("Font Changer", "bigFont.fnt");
            title->setScale(0.62f);
            title->setColor({205, 170, 255});
            title->setPosition({185.f, 226.f});
            panel->addChild(title);

            auto close = this->makeButton("X", this, menu_selector(FontChangerPopup::onClose));
            close->setPosition({345.f, 226.f});
            auto closeMenu = CCMenu::create(close, nullptr);
            closeMenu->setPosition({0, 0});
            panel->addChild(closeMenu, 5);

            this->addRow(panel, "Font", 174.f, &m_fontValue,
                menu_selector(FontChangerPopup::onFontLeft), menu_selector(FontChangerPopup::onFontRight));
            this->addRow(panel, "Color", 126.f, &m_colorValue,
                menu_selector(FontChangerPopup::onColorLeft), menu_selector(FontChangerPopup::onColorRight));

            auto animTitle = CCLabelBMFont::create("Animation", "bigFont.fnt");
            animTitle->setScale(0.43f);
            animTitle->setAnchorPoint({0.f, 0.5f});
            animTitle->setPosition({28.f, 84.f});
            panel->addChild(animTitle);
            m_animationValue = CCLabelBMFont::create("ON", "bigFont.fnt");
            m_animationValue->setScale(0.48f);
            m_animationValue->setColor({110, 235, 150});
            m_animationValue->setPosition({294.f, 84.f});
            panel->addChild(m_animationValue);
            auto toggle = this->makeButton("[ Change ]", this, menu_selector(FontChangerPopup::onToggleAnimation));
            toggle->setPosition({294.f, 56.f});
            auto toggleMenu = CCMenu::create(toggle, nullptr);
            toggleMenu->setPosition({0, 0});
            panel->addChild(toggleMenu, 4);

            m_preview = CCLabelBMFont::create("Geometry Dash", "bigFont.fnt");
            m_preview->setScale(0.52f);
            m_preview->setPosition({185.f, 37.f});
            panel->addChild(m_preview);

            auto apply = this->makeButton("Apply", this, menu_selector(FontChangerPopup::onApply));
            apply->setPosition({112.f, 18.f});
            auto reset = this->makeButton("Reset", this, menu_selector(FontChangerPopup::onReset));
            reset->setPosition({258.f, 18.f});
            auto bottomMenu = CCMenu::create(apply, reset, nullptr);
            bottomMenu->setPosition({0, 0});
            panel->addChild(bottomMenu, 4);

            this->refreshValues();
            panel->setScale(0.82f);
            panel->setOpacity(0);
            panel->runAction(CCSpawn::create(
                CCEaseBackOut::create(CCScaleTo::create(0.22f, 1.f)),
                CCFadeIn::create(0.18f), nullptr
            ));
            return true;
        }

        template <size_t N>
        int findIndex(const char* const (&items)[N], int count, std::string value) {
            for (int i = 0; i < count; ++i) if (value == items[i]) return i;
            return 0;
        }

        CCMenuItemSpriteExtra* makeButton(const char* text, CCObject* target, SEL_MenuHandler selector) {
            auto label = CCLabelBMFont::create(text, "bigFont.fnt");
            label->setScale(0.43f);
            return CCMenuItemSpriteExtra::create(label, target, selector);
        }

        void addRow(CCLayerColor* panel, const char* name, float y, CCLabelBMFont** value,
                    SEL_MenuHandler left, SEL_MenuHandler right) {
            auto heading = CCLabelBMFont::create(name, "bigFont.fnt");
            heading->setScale(0.46f);
            heading->setAnchorPoint({0.f, 0.5f});
            heading->setPosition({28.f, y});
            panel->addChild(heading);

            *value = CCLabelBMFont::create("", "bigFont.fnt");
            (*value)->setScale(0.48f);
            (*value)->setPosition({224.f, y});
            panel->addChild(*value);

            auto prev = this->makeButton("<", this, left);
            prev->setPosition({145.f, y});
            auto next = this->makeButton(">", this, right);
            next->setPosition({303.f, y});
            auto menu = CCMenu::create(prev, next, nullptr);
            menu->setPosition({0, 0});
            panel->addChild(menu, 4);
        }

        void refreshValues() {
            m_fontValue->setString(FONTS[m_font]);
            m_colorValue->setString(COLORS[m_color]);
            m_animationValue->setString(m_animation ? "ON" : "OFF");
            m_animationValue->setColor(m_animation ? ccColor3B{110, 235, 150} : ccColor3B{235, 115, 115});
            if (m_color == 1) m_preview->setColor({255, 100, 220});
            else if (m_color == 2) m_preview->setColor({255, 85, 85});
            else if (m_color == 3) m_preview->setColor({255, 160, 65});
            else if (m_color == 4) m_preview->setColor({255, 230, 75});
            else if (m_color == 5) m_preview->setColor({100, 235, 130});
            else if (m_color == 6) m_preview->setColor({90, 170, 255});
            else if (m_color == 7) m_preview->setColor({190, 130, 255});
            else m_preview->setColor({255, 255, 255});
        }

        void onFontLeft(CCObject*) { m_font = (m_font + FONT_COUNT - 1) % FONT_COUNT; this->refreshValues(); }
        void onFontRight(CCObject*) { m_font = (m_font + 1) % FONT_COUNT; this->refreshValues(); }
        void onColorLeft(CCObject*) { m_color = (m_color + COLOR_COUNT - 1) % COLOR_COUNT; this->refreshValues(); }
        void onColorRight(CCObject*) { m_color = (m_color + 1) % COLOR_COUNT; this->refreshValues(); }
        void onToggleAnimation(CCObject*) { m_animation = !m_animation; this->refreshValues(); }
        void onApply(CCObject*) {
            Mod::get()->setSavedValue("font-style", std::string(FONTS[m_font]));
            Mod::get()->setSavedValue("color-mode", std::string(COLORS[m_color]));
            Mod::get()->setSavedValue("animation", m_animation);
            FLAlertLayer::create("Font Changer", "Your preferences have been saved.", "OK")->show();
            this->onClose(nullptr);
        }
        void onReset(CCObject*) {
            m_font = 0; m_color = 0; m_animation = true;
            this->refreshValues();
        }
        void onClose(CCObject*) {
            this->runAction(CCSequence::create(CCFadeOut::create(0.12f), CCCallFunc::create(this, callfunc_selector(FontChangerPopup::removeFromParent)), nullptr));
        }

    public:
        static FontChangerPopup* create() {
            auto ret = new FontChangerPopup();
            if (ret && ret->init()) { ret->autorelease(); return ret; }
            CC_SAFE_DELETE(ret);
            return nullptr;
        }
    };
}

class $modify(FontChangerMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        // Small, understated Aa/brush shortcut in the lobby.
        auto label = CCLabelBMFont::create("Aa", "bigFont.fnt");
        if (!label) return true;
        label->setScale(0.48f);
        label->setColor({190, 145, 255});

        auto button = CCMenuItemSpriteExtra::create(label, this, menu_selector(FontChangerMenuLayer::onOpenFontChanger));
        if (!button) return true;
        button->setID("font-changer-shortcut"_spr);

        auto menu = CCMenu::create();
        menu->setID("font-changer-shortcut-menu"_spr);
        menu->addChild(button);
        auto win = CCDirector::sharedDirector()->getWinSize();
        menu->setPosition({win.width - 30.f, win.height - 34.f});
        this->addChild(menu, 100);
        return true;
    }

    void onOpenFontChanger(CCObject*) {
        if (auto popup = FontChangerPopup::create()) this->addChild(popup, 999);
    }
};
