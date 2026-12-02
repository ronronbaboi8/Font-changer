
#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <cmath>
#include <string>
#include <vector>

using namespace geode::prelude;

namespace {
    constexpr const char* FONTS[] = {
        "Default",
        "Minecraft"
    };

    constexpr const char* COLORS[] = {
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

    ccColor3B rainbowColor(float time, float offset) {
        float hue = time + offset;

        auto channel = [hue](float shift) -> GLubyte {
            float value =
                (std::sin(hue + shift) + 1.f) * 127.5f;

            return static_cast<GLubyte>(value);
        };

        return {
            channel(0.f),
            channel(2.094f),
            channel(4.188f)
        };
    }

    class FontChangerPopup : public CCLayerColor {
    protected:
        int m_font = 0;
        int m_color = 0;
        bool m_animation = true;
        float m_rainbowTime = 0.f;

        CCLabelBMFont* m_fontValue = nullptr;
        CCLabelBMFont* m_colorValue = nullptr;
        CCLabelBMFont* m_animationValue = nullptr;

        CCNode* m_previewNode = nullptr;
        std::vector<CCLabelBMFont*> m_letters;

        bool init() {
            if (!CCLayerColor::initWithColor({0, 0, 0, 155}))
                return false;

            auto win = CCDirector::sharedDirector()->getWinSize();

            this->setContentSize(win);
            this->setTouchEnabled(true);

            m_font = findIndex(
                FONTS,
                FONT_COUNT,
                Mod::get()->getSavedValue<std::string>(
                    "font-style",
                    "Default"
                )
            );

            m_color = findIndex(
                COLORS,
                COLOR_COUNT,
                Mod::get()->getSavedValue<std::string>(
                    "color-mode",
                    "Original"
                )
            );

            m_animation =
                Mod::get()->getSavedValue<bool>(
                    "animation",
                    true
                );

            auto panel = CCLayerColor::create(
                {24, 17, 45, 248},
                370.f,
                258.f
            );

            panel->setAnchorPoint({0.5f, 0.5f});
            panel->setPosition({
                win.width / 2.f,
                win.height / 2.f
            });

            this->addChild(panel, 1);

            auto title = CCLabelBMFont::create(
                "Custom Font",
                "bigFont.fnt"
            );

            title->setScale(0.62f);
            title->setColor({205, 170, 255});
            title->setPosition({185.f, 226.f});
            panel->addChild(title);

            auto close = makeButton(
                "X",
                this,
                menu_selector(FontChangerPopup::onClose)
            );

            close->setPosition({345.f, 226.f});

            auto closeMenu = CCMenu::create(close, nullptr);
            closeMenu->setPosition({0, 0});
            panel->addChild(closeMenu, 5);

            addRow(
                panel,
                "Font",
                174.f,
                &m_fontValue,
                menu_selector(FontChangerPopup::onFontLeft),
                menu_selector(FontChangerPopup::onFontRight)
            );

            addRow(
                panel,
                "Color",
                126.f,
                &m_colorValue,
                menu_selector(FontChangerPopup::onColorLeft),
                menu_selector(FontChangerPopup::onColorRight)
            );

            auto animTitle = CCLabelBMFont::create(
                "Rainbow animation",
                "bigFont.fnt"
            );

            animTitle->setScale(0.38f);
            animTitle->setAnchorPoint({0.f, 0.5f});
            animTitle->setPosition({28.f, 84.f});
            panel->addChild(animTitle);

            m_animationValue = CCLabelBMFont::create(
                "ON",
                "bigFont.fnt"
            );

            m_animationValue->setScale(0.48f);
            m_animationValue->setPosition({294.f, 84.f});
            panel->addChild(m_animationValue);

            auto toggle = makeButton(
                "[ Change ]",
                this,
                menu_selector(
                    FontChangerPopup::onToggleAnimation
                )
            );

            toggle->setPosition({294.f, 56.f});

            auto toggleMenu = CCMenu::create(toggle, nullptr);
            toggleMenu->setPosition({0, 0});
            panel->addChild(toggleMenu, 4);

            m_previewNode = CCNode::create();
            m_previewNode->setPosition({185.f, 34.f});
            panel->addChild(m_previewNode);

            auto apply = makeButton(
                "Apply",
                this,
                menu_selector(FontChangerPopup::onApply)
            );

            apply->setPosition({112.f, 18.f});

            auto reset = makeButton(
                "Reset",
                this,
                menu_selector(FontChangerPopup::onReset)
            );

            reset->setPosition({258.f, 18.f});

            auto bottomMenu = CCMenu::create(
                apply,
                reset,
                nullptr
            );

            bottomMenu->setPosition({0, 0});
            panel->addChild(bottomMenu, 4);

            refreshValues();
            refreshPreview();

            scheduleUpdate();

            panel->setScale(0.82f);
            panel->setOpacity(0);

            panel->runAction(CCSpawn::create(
                CCEaseBackOut::create(
                    CCScaleTo::create(0.22f, 1.f)
                ),
                CCFadeIn::create(0.18f),
                nullptr
            ));

            return true;
        }

        template <size_t N>
        int findIndex(
            const char* const (&items)[N],
            int count,
            const std::string& value
        ) {
            for (int i = 0; i < count; i++) {
                if (value == items[i])
                    return i;
            }

            return 0;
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

            label->setScale(0.43f);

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

            heading->setScale(0.46f);
            heading->setAnchorPoint({0.f, 0.5f});
            heading->setPosition({28.f, y});
            panel->addChild(heading);

            *value = CCLabelBMFont::create(
                "",
                "bigFont.fnt"
            );

            (*value)->setScale(0.48f);
            (*value)->setPosition({224.f, y});
            panel->addChild(*value);

            auto prev = makeButton("<", this, left);
            prev->setPosition({145.f, y});

            auto next = makeButton(">", this, right);
            next->setPosition({303.f, y});

            auto menu = CCMenu::create(
                prev,
                next,
                nullptr
            );

            menu->setPosition({0, 0});
            panel->addChild(menu, 4);
        }

        ccColor3B getSelectedColor() {
            switch (m_color) {
                case 2:
                    return {255, 85, 85};

                case 3:
                    return {255, 160, 65};

                case 4:
                    return {255, 230, 75};

                case 5:
                    return {100, 235, 130};

                case 6:
                    return {90, 170, 255};

                case 7:
                    return {190, 130, 255};

                default:
                    return {255, 255, 255};
            }
        }

        const char* getFontFile() {
            if (m_font == 1)
                return "Minecraft.fnt"_spr;

            return "bigFont.fnt";
        }

        void refreshPreview() {
            if (!m_previewNode)
                return;

            m_previewNode->removeAllChildrenWithCleanup(true);
            m_letters.clear();

            const std::string preview = "Font Changer!";

            float scale = 0.48f;
            float totalWidth = 0.f;

            // Measure every character separately.
            for (char character : preview) {
                std::string oneLetter(1, character);

                auto label = CCLabelBMFont::create(
                    oneLetter.c_str(),
                    getFontFile()
                );

                if (!label)
                    continue;

                totalWidth +=
                    label->getContentSize().width * scale;

                label->release();
            }

            float x = -totalWidth / 2.f;

            for (size_t i = 0; i < preview.size(); i++) {
                std::string oneLetter(
                    1,
                    preview[i]
                );

                auto label = CCLabelBMFont::create(
                    oneLetter.c_str(),
                    getFontFile()
                );

                if (!label)
                    continue;

                label->setAnchorPoint({0.f, 0.5f});
                label->setScale(scale);

                float width =
                    label->getContentSize().width * scale;

                label->setPosition({x, 0.f});

                m_previewNode->addChild(label);
                m_letters.push_back(label);

                x += width;
            }

            updatePreviewColors();
        }

        void updatePreviewColors() {
            if (m_color == 1) {
                for (size_t i = 0; i < m_letters.size(); i++) {
                    float offset = static_cast<float>(i) * 0.65f;

                    m_letters[i]->setColor(
                        rainbowColor(
                            m_rainbowTime,
                            offset
                        )
                    );
                }
            }
            else {
                auto color = getSelectedColor();

                for (auto letter : m_letters)
                    letter->setColor(color);
            }
        }

        void refreshValues() {
            if (!m_fontValue || !m_colorValue)
                return;

            m_fontValue->setString(FONTS[m_font]);
            m_colorValue->setString(COLORS[m_color]);

            m_animationValue->setString(
                m_animation ? "ON" : "OFF"
            );

            m_animationValue->setColor(
                m_animation
                    ? ccColor3B{110, 235, 150}
                    : ccColor3B{235, 115, 115}
            );

            refreshPreview();
        }

        void update(float dt) override {
            CCLayerColor::update(dt);

            if (m_color == 1 && m_animation) {
                m_rainbowTime += dt * 2.f;
                updatePreviewColors();
            }
        }

        void onFontLeft(CCObject*) {
            m_font =
                (m_font + FONT_COUNT - 1) % FONT_COUNT;

            refreshValues();
        }

        void onFontRight(CCObject*) {
            m_font = (m_font + 1) % FONT_COUNT;
            refreshValues();
        }

        void onColorLeft(CCObject*) {
            m_color =
                (m_color + COLOR_COUNT - 1) % COLOR_COUNT;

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
                "Your settings have been saved.",
                "OK"
            )->show();

            onClose(nullptr);
        }

        void onReset(CCObject*) {
            m_font = 0;
            m_color = 0;
            m_animation = true;
            m_rainbowTime = 0.f;

            refreshValues();
        }

        void onClose(CCObject*) {
            runAction(CCSequence::create(
                CCFadeOut::create(0.12f),
                CCCallFunc::create(
                    this,
                    callfunc_selector(
                        FontChangerPopup::removeFromParent
                    )
                ),
                nullptr
            ));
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

class $modify(FontChangerMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init())
            return false;

        auto label = CCLabelBMFont::create(
            "Aa",
            "bigFont.fnt"
        );

        if (!label)
            return true;

        label->setScale(0.48f);
        label->setColor({190, 145, 255});

        auto button = CCMenuItemSpriteExtra::create(
            label,
            this,
            menu_selector(
                FontChangerMenuLayer::onOpenFontChanger
            )
        );

        if (!button)
            return true;

        button->setID("font-changer-shortcut"_spr);

        auto menu = CCMenu::create();
        menu->setID("font-changer-shortcut-menu"_spr);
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
        if (auto popup = FontChangerPopup::create())
            this->addChild(popup, 999);
    }
};
