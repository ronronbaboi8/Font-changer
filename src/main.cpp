// In refreshPreview(), DELETE the entire first loop
// that measures each character and calls label->release().
//
// Use this simpler version instead:

void refreshPreview() {
    if (!m_previewNode)
        return;

    m_previewNode->removeAllChildrenWithCleanup(true);
    m_letters.clear();

    const std::string preview = "Font Changer!";
    const float scale = 0.48f;

    float totalWidth = 0.f;

    // Measure each character.
    for (char character : preview) {
        std::string oneLetter(1, character);

        auto label = CCLabelBMFont::create(
            oneLetter.c_str(),
            getFontFile()
        );

        if (!label)
            continue;

        totalWidth += label->getContentSize().width * scale;
    }

    float x = -totalWidth / 2.f;

    // Create the visible preview letters.
    for (size_t i = 0; i < preview.size(); i++) {
        std::string oneLetter(1, preview[i]);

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
