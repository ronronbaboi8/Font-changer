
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

const char* FONTS[] = {"Default", "Minecraft"};

const char* COLORS[] = {
    "Original", "Rainbow", "Red", "Orange",
    "Yellow", "Green", "Blue", "Purple"
};

constexpr int FONT_COUNT = 2;
constexpr int COLOR_COUNT = 8;

ccColor3B colorForMode(const std::string& mode) {
    if (mode == "Red") return {255, 80, 80};
    if (mode == "Orange") return {255, 155, 65};
    if (mode == "Yellow") return {255, 230, 70};
    if (mode == "Green") return {90, 230, 110};
    if (mode == "Blue") return {85, 160, 255};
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
        float scale = 0.58f
    ) {
        auto label = CCLabelBMFont::create(text, "bigFont.fnt");
        if (!label) return nullptr;

        label->setScale(scale);
        label->setColor({220, 210, 255});

        return CCMenuItemSpriteExtra::create(label, target, selector);
    }

    void addDecoration() {
        auto size = m_mainLayer->getContentSize();

        // Blue and purple accent bars.
        auto topBlue = CCLayerColor::create(
            {65, 170, 255, 255}, size.width - 30.f, 3.f
        );
        topBlue->setPosition({15.f, size.height - 38.f});
        m_mainLayer->addChild(topBlue, 2);

        auto bottomPurple = CCLayerColor::create(
            {170, 95, 255, 255}, size.width - 30.f, 3.f
        );
        bottomPurple->setPosition({15.f, 15.f});
        m_mainLayer->addChild(bottomPurple, 2);

        auto leftAccent = CCLayerColor::create(
            {105, 100, 255, 255}, 3.f, size.height - 65.f
        );
        leftAccent->setPosition({15.f, 18.f});
        m_mainLayer->addChild(leftAccent, 2);

        auto rightAccent = CCLayerColor::create(
            {105, 100, 255, 255}, 3.f, size.height - 65.f
        );
        rightAccent->setPosition({size.width - 18.f, 18.f});
        m_mainLayer->addChild(rightAccent, 2);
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

        heading->setScale(0.52f);
        heading->setAnchorPoint({0.f, 0.5f});
        heading->setColor({115, 185, 255});
        heading->setPosition({35.f, y});
        m_mainLayer->addChild(heading);

        *value = CCLabelBMFont::create("", "bigFont.fnt");
        if (!*value) return;

        (*value)->setScale(0.48f);
        (*value)->setColor({205, 170, 255});
        (*value)->setPosition({215.f, y});
        m_mainLayer->addChild(*value);

        auto previous = makeButton("<", this, left, 0.75f);
        auto next = makeButton(">", this, right, 0.75f);

        if (!previous || !next) return;

        previous->setPosition({145.f, y});
        next->setPosition({310.f, y});

        auto menu = CCMenu::create(previous, next, nullptr);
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
                ? ccColor3B{90, 190, 255}
                : ccColor3B{180, 110, 255}
        );

        if (m_color == 1) {
            m_preview->setColor({180, 130, 255});
        } else if (m_color == 0) {
            m_preview->setColor({255, 255, 255});
        } else {
            m_preview->setColor(colorForMode(COLORS[m_color]));
        }

        m_preview->setString(
            m_font == 1 ? "Minecraft Font!" : "Default Font!"
        );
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

        Mod::get()->setSavedValue("animation", m_animation);

        FLAlertLayer::create(
            "Font Changer",
            "Settings saved! Restart Geometry Dash to refresh existing text.",
            "OK"
        )->show();

        onClose(nullptr);
    }

    bool init() {
        if (!Popup::init(360.f, 265.f, "GJ_square01.png")) {
            return false;
        }

        setTitle("Font Changer", "bigFont.fnt", 0.7f, 20.f);

        auto savedFont = selectedFont();
        auto savedColor = selectedColor();

        for (int i = 0; i < FONT_COUNT; i++) {
            if (savedFont == FONTS[i]) m_font = i;
        }

        for (int i = 0; i < COLOR_COUNT; i++) {
            if (savedColor == COLORS[i]) m_color = i;
        }

        m_animation = rainbowAnimation();

        addDecoration();

        addRow(
            "Font", 190.f, &m_fontValue,
            menu_selector(FontChangerPopup::onFontLeft),
            menu_selector(FontChangerPopup::onFontRight)
        );

        addRow(
            "Color", 140.f, &m_colorValue,
            menu_selector(FontChangerPopup::onColorLeft),
            menu_selector(FontChangerPopup::onColorRight)
        );

        auto animationTitle = CCLabelBMFont::create(
            "Rainbow Animation", "bigFont.fnt"
        );

        if (animationTitle) {
            animationTitle->setScale(0.43f);
            animationTitle->setAnchorPoint({0.f, 0.5f});
            animationTitle->setColor({115, 185, 255});
            animationTitle->setPosition({35.f, 90.f});
            m_mainLayer->addChild(animationTitle);
        }

        m_animationValue = CCLabelBMFont::create(
            "", "bigFont.fnt"
        );

        if (m_animationValue) {
            m_animationValue->setScale(0.48f);
            m_animationValue->setPosition({280.f, 90.f});
            m_mainLayer->addChild(m_animationValue);
        }

        auto toggle = makeButton(
            "Toggle", this,
            menu_selector(FontChangerPopup::onToggleAnimation)
        );

        if (toggle) {
            toggle->setPosition({280.f, 62.f});

            auto menu = CCMenu::create(toggle, nullptr);
            if (menu) {
                menu->setPosition({0.f, 0.f});
                m_mainLayer->addChild(menu, 10);
            }
        }

        m_preview = CCLabelBMFont::create(
            "Default Font!", "bigFont.fnt"
        );

        if (m_preview) {
            m_preview->setScale(0.55f);
            m_preview->setPosition({180.f, 35.f});
            m_mainLayer->addChild(m_preview);
        }

        auto apply = makeButton(
            "Apply", this, menu_selector(FontChangerPopup::onApply)
        );

        auto reset = makeButton(
            "Reset", this, menu_selector(FontChangerPopup::onReset)
        );

        if (apply && reset) {
            apply->setPosition({110.f, 5.f});
            reset->setPosition({250.f, 5.f});

            auto menu = CCMenu::create(apply, reset, nullptr);
            if (menu) {
                menu->setPosition({0.f, 0.f});
                m_mainLayer->addChild(menu, 10);
            }
        }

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
        std::string font = fntFile ? fntFile : "bigFont.fnt";

        if (selectedFont() == "Minecraft") {
            font = "Minecraft.fnt"_spr;
        }

        bool result = CCLabelBMFont::initWithString(
            str, font.c_str(), width, alignment, imageOffset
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

        if (mode == "Original") return;

        if (mode != "Rainbow") {
            CCLabelBMFont::setColor(colorForMode(mode));
            return;
        }

        CCLabelBMFont::setColor({255, 255, 255});

        auto children = this->getChildren();
        if (!children) return;

        for (unsigned int i = 0; i < children->count(); i++) {
            auto glyph = static_cast<CCSprite*>(
                children->objectAtIndex(i)
            );

            if (glyph) glyph->setColor(rainbowColor(i));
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

            if (glyph) glyph->setColor(rainbowColor(i + phase));
        }
    }
};

class $modify(FontChangerMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto label = CCLabelBMFont::create("Aa", "bigFont.fnt");
        if (!label) return true;

        label->setScale(0.75f);
        label->setColor({120, 175, 255});

        auto button = CCMenuItemSpriteExtra::create(
            label, this,
            menu_selector(FontChangerMenuLayer::onOpenFontChanger)
        );

        if (!button) return true;

        button->setID("font-changer-shortcut"_spr);

        auto menu = CCMenu::create();
        if (!menu) return true;

        menu->addChild(button);

        auto win = CCDirector::sharedDirector()->getWinSize();

        menu->setPosition({
            win.width - 35.f,
            win.height - 38.f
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
