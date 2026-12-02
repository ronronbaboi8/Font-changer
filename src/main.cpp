
#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/CCLabelBMFont.hpp>

using namespace geode::prelude;

namespace {

bool g_popupOpen = false;

std::string selectedFont() {
    return Mod::get()->getSavedValue<std::string>("font-style", "Default");
}

std::string selectedColor() {
    return Mod::get()->getSavedValue<std::string>("color-mode", "Original");
}

bool rainbowAnimation() {
    return Mod::get()->getSavedValue<bool>("animation", true);
}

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

ccColor3B colorForMode(const std::string& mode) {
    if (mode == "Red")    return {255, 80, 80};
    if (mode == "Orange") return {255, 155, 65};
    if (mode == "Yellow") return {255, 230, 70};
    if (mode == "Green")  return {90, 230, 110};
    if (mode == "Blue")   return {85, 160, 255};
    if (mode == "Purple") return {190, 120, 255};
    return {255, 255, 255};
}

ccColor3B rainbowColor(unsigned int index) {
    static const ccColor3B colors[] = {
        {255, 70, 70},
        {255, 160, 55},
        {255, 235, 65},
        {80, 230, 100},
        {70, 165, 255},
        {185, 100, 255}
    };

    return colors[index % 6];
}

class FontChangerPopup : public CCLayerColor {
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
        SEL_MenuHandler selector
    ) {
        auto label = CCLabelBMFont::create(text, "bigFont.fnt");
        if (!label) return nullptr;

        label->setScale(0.45f);

        return CCMenuItemSpriteExtra::create(
            label, target, selector
        );
    }

    void addRow(
        CCLayerColor* panel,
        const char* headingText,
        float y,
        CCLabelBMFont** value,
        SEL_MenuHandler left,
        SEL_MenuHandler right
    ) {
        auto heading = CCLabelBMFont::create(
            headingText, "bigFont.fnt"
        );

        heading->setScale(0.5f);
        heading->setAnchorPoint({0.f, 0.5f});
        heading->setPosition({25.f, y});
        panel->addChild(heading);

        *value = CCLabelBMFont::create("", "bigFont.fnt");
        (*value)->setScale(0.48f);
        (*value)->setPosition({215.f, y});
        panel->addChild(*value);

        auto previous = makeButton("<", this, left);
        auto next = makeButton(">", this, right);

        previous->setPosition({135.f, y});
        next->setPosition({305.f, y});

        auto menu = CCMenu::create(previous, next, nullptr);
        menu->setPosition({0, 0});
        panel->addChild(menu, 5);
    }

    void refresh() {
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
        } else if (m_color == 0) {
            m_preview->setColor({255, 255, 255});
        } else {
            m_preview->setColor(colorForMode(COLORS[m_color]));
        }

        if (m_font == 1) {
            m_preview->setString("Minecraft Font!");
        } else {
            m_preview->setString("Default Font!");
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

        FLAlertLayer::create(
            "Font Changer",
            "Settings saved! Restart Geometry Dash to refresh existing text.",
            "OK"
        )->show();

        onClose(nullptr);
    }

    void onReset(CCObject*) {
        m_font = 0;
        m_color = 0;
        m_animation = true;
        refresh();
    }

    void onClose(CCObject*) {
        g_popupOpen = false;
        this->removeFromParentAndCleanup(true);
    }

    bool init() {
        if (!CCLayerColor::initWithColor({0, 0, 0, 170})) {
            return false;
        }

        auto win = CCDirector::sharedDirector()->getWinSize();
        this->setContentSize(win);

        auto savedFont = selectedFont();
        auto savedColor = selectedColor();

        for (int i = 0; i < FONT_COUNT; i++) {
            if (savedFont == FONTS[i]) m_font = i;
        }

        for (int i = 0; i < COLOR_COUNT; i++) {
            if (savedColor == COLORS[i]) m_color = i;
        }

        m_animation = rainbowAnimation();

        auto panel = CCLayerColor::create(
            {35, 25, 55, 250}, 360.f, 265.f
        );

        panel->setPosition({
            (win.width - 360.f) / 2.f,
            (win.height - 265.f) / 2.f
        });

        this->addChild(panel, 1);

        auto title = CCLabelBMFont::create(
            "Font Changer", "bigFont.fnt"
        );
        title->setScale(0.65f);
        title->setColor({195, 145, 255});
        title->setPosition({180.f, 235.f});
        panel->addChild(title);

        auto close = makeButton(
            "X", this, menu_selector(FontChangerPopup::onClose)
        );
        close->setPosition({335.f, 235.f});

        auto closeMenu = CCMenu::create(close, nullptr);
        closeMenu->setPosition({0, 0});
        panel->addChild(closeMenu, 5);

        addRow(
            panel, "Font", 185.f, &m_fontValue,
            menu_selector(FontChangerPopup::onFontLeft),
            menu_selector(FontChangerPopup::onFontRight)
        );

        addRow(
            panel, "Color", 135.f, &m_colorValue,
            menu_selector(FontChangerPopup::onColorLeft),
            menu_selector(FontChangerPopup::onColorRight)
        );

        auto animationTitle = CCLabelBMFont::create(
            "Rainbow Animation", "bigFont.fnt"
        );
        animationTitle->setScale(0.43f);
        animationTitle->setAnchorPoint({0.f, 0.5f});
        animationTitle->setPosition({25.f, 85.f});
        panel->addChild(animationTitle);

        m_animationValue = CCLabelBMFont::create(
            "", "bigFont.fnt"
        );
        m_animationValue->setScale(0.48f);
        m_animationValue->setPosition({280.f, 85.f});
        panel->addChild(m_animationValue);

        auto toggle = makeButton(
            "Toggle", this,
            menu_selector(FontChangerPopup::onToggleAnimation)
        );
        toggle->setPosition({280.f, 55.f});

        auto toggleMenu = CCMenu::create(toggle, nullptr);
        toggleMenu->setPosition({0, 0});
        panel->addChild(toggleMenu, 5);

        m_preview = CCLabelBMFont::create(
            "Default Font!", "bigFont.fnt"
        );
        m_preview->setScale(0.55f);
        m_preview->setPosition({180.f, 35.f});
        panel->addChild(m_preview);

        auto apply = makeButton(
            "Apply", this, menu_selector(FontChangerPopup::onApply)
        );
        apply->setPosition({105.f, 12.f});

        auto reset = makeButton(
            "Reset", this, menu_selector(FontChangerPopup::onReset)
        );
        reset->setPosition({255.f, 12.f});

        auto bottomMenu = CCMenu::create(
            apply, reset, nullptr
        );
        bottomMenu->setPosition({0, 0});
        panel->addChild(bottomMenu, 5);

        refresh();

        panel->setScale(0.8f);
        panel->runAction(
            CCEaseBackOut::create(CCScaleTo::create(0.2f, 1.f))
        );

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
};

} // namespace

// Changes the font and color of BMFont labels initialized by the game.
class $modify(FontChangerLabel, CCLabelBMFont) {
    bool initWithString(
        const char* str,
        const char* fntFile,
        float width,
        CCTextAlignment alignment,
        CCPoint imageOffset
    ) {
        std::string font = fntFile ? fntFile : "bigFont.fnt";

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
            this->applyFontChangerStyle();
        }

        return result;
    }

    void setColor(const ccColor3B& color) {
        CCLabelBMFont::setColor(color);
        this->applyFontChangerStyle();
    }

    void applyFontChangerStyle() {
        auto mode = selectedColor();

        if (mode == "Original") {
            return;
        }

        if (mode != "Rainbow") {
            CCLabelBMFont::setColor(colorForMode(mode));
            return;
        }

        // Keep the parent label white so each visible glyph can
        // receive its own individual rainbow tint.
        CCLabelBMFont::setColor({255, 255, 255});

        auto children = this->getChildren();
        if (!children) return;

        for (unsigned int i = 0; i < children->count(); i++) {
            auto glyph = static_cast<CCSprite*>(
                children->objectAtIndex(i)
            );

            if (!glyph) continue;

            glyph->setColor(rainbowColor(i));
        }
    }

    void updateRainbow(float) {
        if (selectedColor() != "Rainbow" || !rainbowAnimation()) {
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

            if (!glyph) continue;

            glyph->setColor(rainbowColor(i + phase));
        }
    }
};

class $modify(FontChangerMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto label = CCLabelBMFont::create(
            "Aa", "bigFont.fnt"
        );

        if (!label) return true;

        label->setScale(0.5f);
        label->setColor({190, 145, 255});

        auto button = CCMenuItemSpriteExtra::create(
            label,
            this,
            menu_selector(FontChangerMenuLayer::onOpenFontChanger)
        );

        if (!button) return true;

        button->setID("font-changer-shortcut"_spr);

        auto menu = CCMenu::create();
        menu->addChild(button);

        auto win = CCDirector::sharedDirector()->getWinSize();

        // Shortcut position. This is kept clear of the screen edges.
        menu->setPosition({
            win.width - 30.f,
            win.height - 34.f
        });

        this->addChild(menu, 100);

        return true;
    }

    void onOpenFontChanger(CCObject*) {
        if (g_popupOpen) return;

        auto popup = FontChangerPopup::create();
        if (!popup) return;

        g_popupOpen = true;
        this->addChild(popup, 999);
    }
};
