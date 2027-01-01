#pragma once

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <string>
#include "DisplayMode.h"

enum class PauseAction
{
    None,
    Resume,
    MainMenu,
    Exit
};

// PvZ-styled gravestone pause modal (using menubutton.png) + top-right pause icon button.
class PauseMenu
{
private:
    sf::Font pvzFont;
    sf::Font numFont;
    sf::Texture menuBtnTex;
    sf::Texture pauseBtnTex;
    sf::Sprite pauseBtnSprite;
    sf::FloatRect pauseBaseBounds;
    sf::Texture backdropTex;
    sf::RenderTexture blurPass1;
    sf::RenderTexture blurPass2;
    sf::Sprite backdropSprite;
    bool hasBackdrop = false;
    bool inSettings = false;

    // Smooth hover animation scales
    static constexpr float PAUSE_BASE_SCALE = 1.2f;
    static constexpr float PAUSE_HOVER_SCALE = 1.32f;
    float pauseIconScale = PAUSE_BASE_SCALE;
    float btnScales[9] = { 1.f, 1.f, 1.f, 1.f, 1.f, 1.f, 1.f, 1.f, 1.f };

    static float lerp(float a, float b, float t)
    {
        return a + (b - a) * t;
    }

    void drawMenuButton(sf::RenderWindow& window, int id, const sf::FloatRect& rect, const std::string& label, const sf::Vector2f& mousePos, unsigned int charSize = 40, bool useNumFont = false)
    {
        bool hovered = rect.contains(mousePos);
        bool pressed = hovered && sf::Mouse::isButtonPressed(sf::Mouse::Left);
        float targetScale = pressed ? 0.97f : (hovered ? 1.05f : 1.0f);
        btnScales[id] = lerp(btnScales[id], targetScale, 0.22f);
        float s = btnScales[id];

        float cx = rect.left + rect.width * 0.5f;
        float cy = rect.top + rect.height * 0.5f;

        // Subtle drop shadow
        sf::RectangleShape shadow(sf::Vector2f(rect.width * s, rect.height * s));
        shadow.setOrigin(rect.width * s * 0.5f, rect.height * s * 0.5f);
        shadow.setPosition(cx, cy + 5.f);
        shadow.setFillColor(sf::Color(0, 0, 0, hovered ? 115 : 80));
        window.draw(shadow);

        // Textured menubutton.png sprite scaled to rect
        sf::Sprite btn(menuBtnTex);
        sf::Vector2u texSize = menuBtnTex.getSize();
        if (texSize.x > 0 && texSize.y > 0)
        {
            btn.setOrigin(texSize.x * 0.5f, texSize.y * 0.5f);
            btn.setScale((rect.width / static_cast<float>(texSize.x)) * s, (rect.height / static_cast<float>(texSize.y)) * s);
            btn.setPosition(cx, cy);
            btn.setColor(hovered ? sf::Color(255, 255, 255, 255) : sf::Color(228, 228, 238, 255));
            window.draw(btn);
        }

        // PvZ bright green label over menubutton.png
        sf::Text txt(label, useNumFont ? numFont : pvzFont, charSize);
        txt.setFillColor(hovered ? sf::Color(115, 255, 110) : sf::Color(56, 218, 56));
        txt.setOutlineColor(sf::Color(14, 22, 14));
        txt.setOutlineThickness(2.5f);
        sf::FloatRect b = txt.getLocalBounds();
        txt.setOrigin(b.left + b.width * 0.5f, b.top + b.height * 0.5f);
        txt.setScale(s, s);
        txt.setPosition(cx, cy - 2.f);
        window.draw(txt);
    }

    void drawGravestoneFrame(sf::RenderWindow& window, float x, float y, float w, float h, const std::string& title)
    {
        const sf::Color stoneFill(124, 126, 156);
        const sf::Color stoneHighlight(168, 170, 200);
        const sf::Color stoneShadow(76, 78, 104);
        const sf::Color outlineDark(26, 27, 40);

        // Top arch crest behind main slab
        sf::CircleShape arch(120.f, 40);
        arch.setScale(1.25f, 0.72f);
        arch.setPosition(x + w * 0.5f - 150.f, y - 62.f);
        arch.setFillColor(stoneFill);
        arch.setOutlineThickness(5.f);
        arch.setOutlineColor(outlineDark);
        window.draw(arch);

        // Main gravestone outer slab
        sf::RectangleShape slab(sf::Vector2f(w, h));
        slab.setPosition(x, y);
        slab.setFillColor(stoneFill);
        slab.setOutlineThickness(5.f);
        slab.setOutlineColor(outlineDark);
        window.draw(slab);

        // Seam cover between arch and slab
        sf::RectangleShape archBlend(sf::Vector2f(270.f, 22.f));
        archBlend.setPosition(x + w * 0.5f - 135.f, y - 4.f);
        archBlend.setFillColor(stoneFill);
        window.draw(archBlend);

        // Stone bevel edges
        sf::RectangleShape topEdge(sf::Vector2f(w - 10.f, 6.f));
        topEdge.setPosition(x + 5.f, y + 5.f);
        topEdge.setFillColor(stoneHighlight);
        window.draw(topEdge);

        sf::RectangleShape botEdge(sf::Vector2f(w - 10.f, 8.f));
        botEdge.setPosition(x + 5.f, y + h - 13.f);
        botEdge.setFillColor(stoneShadow);
        window.draw(botEdge);

        // Stylized skull emblem inside arch crest
        float cx = x + w * 0.5f;
        float cy = y - 16.f;
        sf::CircleShape skullHead(24.f, 24);
        skullHead.setPosition(cx - 24.f, cy - 26.f);
        skullHead.setFillColor(sf::Color(150, 152, 180));
        skullHead.setOutlineThickness(3.f);
        skullHead.setOutlineColor(outlineDark);
        window.draw(skullHead);

        sf::RectangleShape skullJaw(sf::Vector2f(26.f, 16.f));
        skullJaw.setPosition(cx - 13.f, cy + 6.f);
        skullJaw.setFillColor(sf::Color(142, 144, 172));
        skullJaw.setOutlineThickness(2.5f);
        skullJaw.setOutlineColor(outlineDark);
        window.draw(skullJaw);

        sf::CircleShape leftEye(6.5f, 16);
        leftEye.setPosition(cx - 15.f, cy - 12.f);
        leftEye.setFillColor(outlineDark);
        window.draw(leftEye);

        sf::CircleShape rightEye(6.5f, 16);
        rightEye.setPosition(cx + 2.f, cy - 12.f);
        rightEye.setFillColor(outlineDark);
        window.draw(rightEye);

        sf::CircleShape nose(3.5f, 3);
        nose.setPosition(cx - 3.5f, cy + 1.f);
        nose.setFillColor(outlineDark);
        window.draw(nose);

        // Inner dark slate recess
        sf::RectangleShape inset(sf::Vector2f(w - 72.f, h - 72.f));
        inset.setPosition(x + 36.f, y + 36.f);
        inset.setFillColor(sf::Color(25, 27, 40));
        inset.setOutlineThickness(4.f);
        inset.setOutlineColor(sf::Color(48, 50, 72));
        window.draw(inset);

        // Golden-yellow PvZ title
        sf::Text titleText(title, pvzFont, 62);
        titleText.setFillColor(sf::Color(232, 196, 85));
        titleText.setOutlineColor(sf::Color(18, 16, 10));
        titleText.setOutlineThickness(3.f);
        sf::FloatRect tb = titleText.getLocalBounds();
        titleText.setPosition(
            x + (w - tb.width) * 0.5f - tb.left,
            y + 52.f - tb.top
        );
        window.draw(titleText);
    }

    void drawVolumeRow(sf::RenderWindow& window, int minusId, int plusId, float x, float y, const std::string& label, int value, const sf::Vector2f& mousePos)
    {
        sf::Text lbl(label, pvzFont, 32);
        lbl.setFillColor(sf::Color(232, 196, 85));
        lbl.setOutlineColor(sf::Color(18, 16, 10));
        lbl.setOutlineThickness(2.f);
        lbl.setPosition(x, y);
        window.draw(lbl);

        sf::Text pct(std::to_string(value) + "%", numFont, 28);
        pct.setFillColor(sf::Color(220, 224, 240));
        pct.setOutlineColor(sf::Color(18, 16, 10));
        pct.setOutlineThickness(1.5f);
        pct.setPosition(x + 462.f, y + 2.f);
        window.draw(pct);

        float barY = y + 46.f;
        drawMenuButton(window, minusId, sf::FloatRect(x, barY, 68.f, 50.f), "-", mousePos, 38, true);
        drawMenuButton(window, plusId, sf::FloatRect(x + 472.f, barY, 68.f, 50.f), "+", mousePos, 38, true);

        // 10-segment volume bar
        int filled = value / 10;
        for (int i = 0; i < 10; ++i)
        {
            sf::RectangleShape seg(sf::Vector2f(31.f, 34.f));
            seg.setPosition(x + 84.f + i * 37.5f, barY + 8.f);
            seg.setFillColor(i < filled ? sf::Color(58, 214, 58) : sf::Color(48, 50, 70));
            seg.setOutlineThickness(2.f);
            seg.setOutlineColor(sf::Color(18, 20, 30));
            window.draw(seg);
        }
    }

public:
    PauseMenu()
    {
        pvzFont.loadFromFile("assets/Fonts/Dwarven PVZ Font.ttf");
        if (!numFont.loadFromFile("assets/Fonts/font_main.otf"))
            numFont = pvzFont;
        menuBtnTex.loadFromFile("assets/Accessories/buttons/menubutton.png");
        pauseBtnTex.loadFromFile("assets/Accessories/buttons/pause.png");

        pauseBtnSprite.setTexture(pauseBtnTex);
        sf::Vector2u sz = pauseBtnTex.getSize();
        pauseBtnSprite.setOrigin(sz.x * 0.5f, sz.y * 0.5f);
        pauseBtnSprite.setScale(PAUSE_BASE_SCALE, PAUSE_BASE_SCALE);

        // Align cleanly inside the lawn frame (background starts at y=30, hearts at y=50)
        const float halfW = sz.x * PAUSE_BASE_SCALE * 0.5f;
        const float halfH = sz.y * PAUSE_BASE_SCALE * 0.5f;
        const float rightMargin = 30.f;
        const float topY = 50.f;
        pauseBtnSprite.setPosition(1920.f - rightMargin - halfW, topY + halfH);
        pauseBaseBounds = pauseBtnSprite.getGlobalBounds();
    }

    void open(const sf::RenderWindow& window)
    {
        inSettings = false;
        for (float& s : btnScales) s = 1.f;

        sf::Vector2u sz = window.getSize();
        if (sz.x > 0 && sz.y > 0)
        {
            backdropTex.create(sz.x, sz.y);
            backdropTex.update(window);
            backdropTex.setSmooth(true);

            // Two-pass bilinear downsample for a smooth frosted-glass blur (runs once on pause)
            const unsigned int pass1W = 480;
            const unsigned int pass1H = 270;
            const unsigned int pass2W = 240;
            const unsigned int pass2H = 135;

            if (blurPass1.create(pass1W, pass1H) && blurPass2.create(pass2W, pass2H))
            {
                sf::Sprite s1(backdropTex);
                s1.setScale(static_cast<float>(pass1W) / static_cast<float>(sz.x),
                            static_cast<float>(pass1H) / static_cast<float>(sz.y));
                blurPass1.clear();
                blurPass1.draw(s1);
                blurPass1.display();
                blurPass1.setSmooth(true);

                sf::Sprite s2(blurPass1.getTexture());
                s2.setScale(static_cast<float>(pass2W) / static_cast<float>(pass1W),
                            static_cast<float>(pass2H) / static_cast<float>(pass1H));
                blurPass2.clear();
                blurPass2.draw(s2);
                blurPass2.display();
                blurPass2.setSmooth(true);

                backdropSprite.setTexture(blurPass2.getTexture(), true);
                backdropSprite.setScale(1920.f / static_cast<float>(pass2W),
                                        1080.f / static_cast<float>(pass2H));
            }
            else
            {
                backdropSprite.setTexture(backdropTex, true);
                backdropSprite.setScale(1920.f / static_cast<float>(sz.x),
                                        1080.f / static_cast<float>(sz.y));
            }

            backdropSprite.setPosition(0.f, 0.f);
            hasBackdrop = true;
        }
    }

    bool isInSettings() const { return inSettings; }
    void closeSettings() { inSettings = false; }

    sf::FloatRect getPauseButtonBounds() const
    {
        return pauseBtnSprite.getGlobalBounds();
    }

    sf::FloatRect getPauseBaseBounds() const
    {
        return pauseBaseBounds;
    }

    void drawPauseButton(sf::RenderWindow& window)
    {
        sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        bool hovered = pauseBaseBounds.contains(mousePos);
        pauseIconScale = lerp(pauseIconScale, hovered ? PAUSE_HOVER_SCALE : PAUSE_BASE_SCALE, 0.22f);
        pauseBtnSprite.setScale(pauseIconScale, pauseIconScale);
        pauseBtnSprite.setColor(hovered ? sf::Color(255, 255, 255, 255) : sf::Color(235, 235, 235, 240));
        window.draw(pauseBtnSprite);
    }

    PauseAction handleClick(sf::Vector2f mousePos, int& bg_volume, int& sfx_volume, DisplayMode& displayMode)
    {
        const float w = 720.f;
        const float h = inSettings ? 690.f : 620.f;
        const float x = (1920.f - w) * 0.5f;
        const float y = (1080.f - h) * 0.5f + 20.f;

        if (!inSettings)
        {
            const float btnW = 460.f;
            const float btnH = 78.f;
            const float btnX = x + (w - btnW) * 0.5f;

            if (sf::FloatRect(btnX, y + 162.f, btnW, btnH).contains(mousePos))
                return PauseAction::Resume;
            if (sf::FloatRect(btnX, y + 258.f, btnW, btnH).contains(mousePos))
            {
                inSettings = true;
                return PauseAction::None;
            }
            if (sf::FloatRect(btnX, y + 354.f, btnW, btnH).contains(mousePos))
                return PauseAction::MainMenu;
            if (sf::FloatRect(btnX, y + 450.f, btnW, btnH).contains(mousePos))
                return PauseAction::Exit;
        }
        else
        {
            const float rowX = x + 90.f;
            // Music - / +
            if (sf::FloatRect(rowX, y + 196.f, 68.f, 50.f).contains(mousePos))
                bg_volume = std::max(0, bg_volume - 10);
            else if (sf::FloatRect(rowX + 472.f, y + 196.f, 68.f, 50.f).contains(mousePos))
                bg_volume = std::min(100, bg_volume + 10);
            // SFX - / +
            else if (sf::FloatRect(rowX, y + 316.f, 68.f, 50.f).contains(mousePos))
                sfx_volume = std::max(0, sfx_volume - 10);
            else if (sf::FloatRect(rowX + 472.f, y + 316.f, 68.f, 50.f).contains(mousePos))
                sfx_volume = std::min(100, sfx_volume + 10);
            // Display Mode cycle button
            else if (sf::FloatRect(rowX, y + 436.f, 540.f, 62.f).contains(mousePos))
                displayMode = nextDisplayMode(displayMode);
            // Back button
            else if (sf::FloatRect(x + (w - 360.f) * 0.5f, y + 542.f, 360.f, 74.f).contains(mousePos))
                inSettings = false;
        }

        return PauseAction::None;
    }

    void draw(sf::RenderWindow& window, int bg_volume, int sfx_volume, DisplayMode displayMode)
    {
        if (hasBackdrop)
            window.draw(backdropSprite);

        sf::RectangleShape dim(sf::Vector2f(1920.f, 1080.f));
        dim.setFillColor(sf::Color(8, 10, 18, 125));
        window.draw(dim);

        const float w = 720.f;
        const float h = inSettings ? 690.f : 620.f;
        const float x = (1920.f - w) * 0.5f;
        const float y = (1080.f - h) * 0.5f + 20.f;
        sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

        if (!inSettings)
        {
            drawGravestoneFrame(window, x, y, w, h, "PAUSED");

            const float btnW = 460.f;
            const float btnH = 78.f;
            const float btnX = x + (w - btnW) * 0.5f;

            drawMenuButton(window, 0, sf::FloatRect(btnX, y + 162.f, btnW, btnH), "RESUME", mousePos);
            drawMenuButton(window, 1, sf::FloatRect(btnX, y + 258.f, btnW, btnH), "SETTINGS", mousePos);
            drawMenuButton(window, 2, sf::FloatRect(btnX, y + 354.f, btnW, btnH), "MAIN MENU", mousePos);
            drawMenuButton(window, 3, sf::FloatRect(btnX, y + 450.f, btnW, btnH), "EXIT", mousePos);
        }
        else
        {
            drawGravestoneFrame(window, x, y, w, h, "SETTINGS");

            const float rowX = x + 90.f;
            drawVolumeRow(window, 4, 5, rowX, y + 150.f, "Music Volume", bg_volume, mousePos);
            drawVolumeRow(window, 6, 7, rowX, y + 270.f, "SFX Volume", sfx_volume, mousePos);

            sf::Text dispLbl("Screen Mode", pvzFont, 32);
            dispLbl.setFillColor(sf::Color(232, 196, 85));
            dispLbl.setOutlineColor(sf::Color(18, 16, 10));
            dispLbl.setOutlineThickness(2.f);
            dispLbl.setPosition(rowX, y + 390.f);
            window.draw(dispLbl);

            drawMenuButton(window, 8, sf::FloatRect(rowX, y + 436.f, 540.f, 62.f), displayModeLabel(displayMode), mousePos, 28, true);
            drawMenuButton(window, 0, sf::FloatRect(x + (w - 360.f) * 0.5f, y + 542.f, 360.f, 74.f), "BACK", mousePos);
        }
    }
};
