
#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/CCLabelBMFont.hpp>
#include <Geode/cocos/draw_nodes/CCDrawNode.h>

using namespace geode::prelude;

namespace {

bool g_popupOpen = false;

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

constexpr int FONT_COUNT = 2;
constexpr int COLOR_COUNT = 8;

std::string selectedFont() {
    return Mod::get()->getSavedValue<std::string>(
        "font-style", "Default"
    );
}

std::string selectedColor() {
    return Mod::get()->getSavedValue<std::string>(
        "color-mode", "Original"
    );
}

bool rainbowAnimation() {
    return Mod::get()->getSavedValue<bool>(
        "animation", true
    );
}

ccColor3B colorForMode(const std::string& mode) {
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

class FontChangerPopup : public geode::Popup {
protected:
    int m_font = 0;
    int m_color = 0;
    bool m_animation = true;

    CCLabelBMFont* m_fontValue = nullptr;
    CCLabelBMFont* m_colorValue = nullptr;
    CCLabelBMFont* m_animationValue = nullptr;
    CCLabelBMFont* m_preview = nullptr;

    CCMenuItemSpriteExtra* makeButton(
        const char* text,
        CCObject* target,
        SEL_MenuHandler selector,
        float scale = 0.62f
    ) {
        auto label = CCLabelBMFont::create(
            text, "bigFont.fnt"
        );

        if (!label) return nullptr;

        label->setScale(scale);
        label->setColor({225, 220, 255});

        return CCMenuItemSpriteExtra::create(
            label, target, selector
        );
    }

    void addDecoration() {
        auto size = m_mainLayer->getContentSize();

        // Cyan and purple double-border accents.
        auto top = CCLayerColor::create(
            {65, 175, 255, 255},
            size.width - 30.f,
            3.f
        );

        top->setPosition({15.f, size.height - 40.f});
        m_mainLayer->addChild(top, 2);

        auto topInner = CCLayerColor::create(
            {125, 100, 255, 255},
            size.width - 44.f,
            2.f
        );

        topInner->setPosition({22.f, size.height - 46.f});
        m_mainLayer->addChild(topInner, 2);

        auto bottom = CCLayerColor::create(
            {165, 95, 255, 255},
            size.width - 30.f,
            3.f
        );

        bottom->setPosition({15.f, 12.f});
        m_mainLayer->addChild(bottom, 2);

        auto bottomInner = CCLayerColor::create(
            {65, 175, 255, 255},
            size.width - 44.f,
            2.f
        );

        bottomInner->setPosition({22.f, 18.f});
        m_mainLayer->addChild(bottomInner, 2);

        auto left = CCLayerColor::create(
            {100, 115, 255, 255},
            3.f,
            size.height - 65.f
        );

        left->setPosition({15.f, 22.f});
        m_mainLayer->addChild(left, 2);

        auto right = CCLayerColor::create(
            {100, 115, 255, 255},
            3.f,
            size.height - 65.f
        );

        right->setPosition({size.width - 18.f, 22.f});
        m_mainLayer->addChild(right, 2);
    }

    void addRow(
        const char* headingText,
        float y,
        CCLabelBMFont** value,
        SEL_MenuHandler left,
        SEL_MenuHandler right
    ) {
        auto heading = CCLabelBMFont::create(
            headingText, "bigFont.fnt"
        );

        if (heading) {
            heading->setScale(0.55f);
            heading->setAnchorPoint({0.f, 0.5f});
            heading->setColor({105, 185, 255});
            heading->setPosition({38.f, y});
            m_mainLayer->addChild(heading);
        }

        *value = CCLabelBMFont::create(
            "", "bigFont.fnt"
        );

        if (*value) {
            (*value)->setScale(0.48f);
            (*value)->setColor({205, 165, 255});
            (*value)->setPosition({225.f, y});
            m_mainLayer->addChild(*value);
        }

        auto previous = makeButton(
            "<", this, left, 0.85f
        );

        auto next = makeButton(
            ">", this, right, 0.85f
        );

        if (!previous || !next) return;

        previous->setPosition({145.f, y});
        next->setPosition({315.f, y});

        auto menu = CCMenu::create(
            previous, next, nullptr
        );

        if (!menu) return;

        menu->setPosition({0.f, 0.f});
        m_mainLayer->addChild(menu, 10);
    }

    void refresh() {
        if (!m_fontValue || !m_colorValue ||
            !m_animationValue || !m_preview) {
            return;
        }

        m_fontValue->setString(FONTS[m_font]);
        m_colorValue->setString(COLORS[m_color]);

        m_animationValue->setString(
            m_animation ? "ON" : "OFF"
        );

        m_animationValue->setColor(
            m_animation
                ? ccColor3B{80, 220, 130}
                : ccColor3B{255, 100, 100}
        );

        m_preview->setString(
            m_font == 1
                ? "Minecraft Font!"
                : "Default Font!"
        );

        if (m_color == 1) {
            m_preview->setColor({185, 125, 255});
        }
        else if (m_color == 0) {
            m_preview->setColor({255, 255, 255});
        }
        else {
            m_preview->setColor(
                colorForMode(COLORS[m_color])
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

    void addWarning() {
        const char* warningLines[] = {
            "WARNING: THIS IS A TEST MOD!",
            "IF SOMETHING LOOKS WRONG OR BREAKS,",
            "I'M WORKING HARD TO FIX IT!",
            "PLEASE BE PATIENT WITH FUTURE UPDATES!"
        };

        for (int i = 0; i < 4; i++) {
            auto warning = CCLabelBMFont::create(
                warningLines[i], "bigFont.fnt"
            );

            if (!warning) continue;

            warning->setScale(0.22f);
            warning->setColor({255, 65, 65});
            warning->setPosition({
                180.f,
                39.f - (i * 8.f)
            });

            m_mainLayer->addChild(warning, 5);
        }
    }

    bool init() {
        if (!Popup::init(
            360.f,
            310.f,
            "GJ_square01.png"
        )) {
            return false;
        }

        setTitle(
            "FONT CHANGER",
            "bigFont.fnt",
            0.7f,
            20.f
        );

        auto savedFont = selectedFont();
        auto savedColor = selectedColor();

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

        m_animation = rainbowAnimation();

        addDecoration();

        addRow(
            "Font",
            235.f,
            &m_fontValue,
            menu_selector(FontChangerPopup::onFontLeft),
            menu_selector(FontChangerPopup::onFontRight)
        );

        addRow(
            "Color",
            180.f,
            &m_colorValue,
            menu_selector(FontChangerPopup::onColorLeft),
            menu_selector(FontChangerPopup::onColorRight)
        );

        auto animationTitle = CCLabelBMFont::create(
            "Rainbow Animation",
            "bigFont.fnt"
        );

        if (animationTitle) {
            animationTitle->setScale(0.43f);
            animationTitle->setAnchorPoint({0.f, 0.5f});
            animationTitle->setColor({105, 185, 255});
            animationTitle->setPosition({38.f, 125.f});
            m_mainLayer->addChild(animationTitle);
        }

        m_animationValue = CCLabelBMFont::create(
            "", "bigFont.fnt"
        );

        if (m_animationValue) {
            m_animationValue->setScale(0.48f);
            m_animationValue->setPosition({280.f, 125.f});
            m_mainLayer->addChild(m_animationValue);
        }

        auto toggle = makeButton(
            "Toggle",
            this,
            menu_selector(FontChangerPopup::onToggleAnimation)
        );

        if (toggle) {
            toggle->setPosition({280.f, 98.f});

            auto menu = CCMenu::create(toggle, nullptr);

            if (menu) {
                menu->setPosition({0.f, 0.f});
                m_mainLayer->addChild(menu, 10);
            }
        }

        m_preview = CCLabelBMFont::create(
            "Default Font!",
            "bigFont.fnt"
        );

        if (m_preview) {
            m_preview->setScale(0.52f);
            m_preview->setPosition({180.f, 75.f});
            m_mainLayer->addChild(m_preview);
        }

        auto apply = makeButton(
            "Apply",
            this,
            menu_selector(FontChangerPopup::onApply)
        );

        auto reset = makeButton(
            "Reset",
            this,
            menu_selector(FontChangerPopup::onReset)
        );

        if (apply && reset) {
            apply->setPosition({115.f, 55.f});
            reset->setPosition({245.f, 55.f});

            auto menu = CCMenu::create(
                apply, reset, nullptr
            );

            if (menu) {
                menu->setPosition({0.f, 0.f});
                m_mainLayer->addChild(menu, 10);
            }
        }

        addWarning();
        refresh();

        return true;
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

    void onClose(CCObject* sender) override {
        g_popupOpen = false;
        Popup::onClose(sender);
    }
};

} // namespace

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

        if (selectedFont() == "Minecraft") {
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
        auto mode = selectedColor();

        if (mode == "Original") return;

        if (mode != "Rainbow") {
            CCLabelBMFont::setColor(
                colorForMode(mode)
            );
            return;
        }

        CCLabelBMFont::setColor(
            {255, 255, 255}
        );

        auto children = this->getChildren();

        if (!children) return;

        for (unsigned int i = 0; i < children->count(); i++) {
            auto glyph = static_cast<CCSprite*>(
                children->objectAtIndex(i)
            );

            if (glyph) {
                glyph->setColor(rainbowColor(i));
            }
        }
    }

    void updateRainbow(float) {
        if (selectedColor() != "Rainbow" ||
            !rainbowAnimation()) {
            return;
        }

        static unsigned int phase = 0;
        phase++;

        auto children = this->getChildren();

        if (!children) return;

        for (unsigned int i = 0; i < children->count(); i++) {
            auto glyph = static_cast<CCSprite*>(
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

class $modify(FontChangerMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        // Create the rainbow pentagon shortcut.
        auto icon = CCNode::create();

        if (!icon) return true;

        auto draw = CCDrawNode::create();

        if (!draw) return true;

        CCPoint points[] = {
            {-19.f, 10.f},
            {0.f, 24.f},
            {19.f, 10.f},
            {15.f, -15.f},
            {-15.f, -15.f}
        };

        draw->drawPolygon(
            points,
            5,
            {0.12f, 0.10f, 0.35f, 1.f},
            3.f,
            {0.25f, 0.75f, 1.f, 1.f}
        );

        icon->addChild(draw);

        auto label = CCLabelBMFont::create(
            "Aa", "bigFont.fnt"
        );

        if (label) {
            label->setScale(0.65f);
            label->setPosition({0.f, 1.f});
            label->setColor({255, 255, 255});

            auto glyphs = label->getChildren();

            if (glyphs) {
                for (unsigned int i = 0;
                    i < glyphs->count(); i++) {
                    auto glyph = static_cast<CCSprite*>(
                        glyphs->objectAtIndex(i)
                    );

                    if (glyph) {
                        glyph->setColor(
                            rainbowColor(i * 2)
                        );
                    }
                }
            }

            icon->addChild(label);
        }

        auto button = CCMenuItemSpriteExtra::create(
            icon,
            this,
            menu_selector(
                FontChangerMenuLayer::onOpenFontChanger
            )
        );

        if (!button) return true;

        button->setID("font-changer-shortcut"_spr);

        auto menu = CCMenu::create();

        if (!menu) return true;

        menu->addChild(button);

        auto win = CCDirector::sharedDirector()->getWinSize();

        menu->setPosition({
            win.width - 38.f,
            win.height - 42.f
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
