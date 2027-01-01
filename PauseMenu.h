#pragma once

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <string>

enum class PauseAction
{
    None,
    Resume,
    MainMenu,
    Exit
};

// PvZ-styled gravestone pause modal + top-right pause icon button.
class PauseMenu
{
private:
    sf::Font pvzFont;
    sf::Texture pauseBtnTex;
    sf::Sprite pauseBtnSprite;
    sf::Texture backdropTex;
    sf::Sprite backdropSprite;
    bool hasBackdrop = false;
    bool inSettings = false;

    void drawStoneButton(sf::RenderWindow& window, const sf::FloatRect& rect, const std::string& label, const sf::Vector2f& mousePos, unsigned int charSize = 42)
    {
        bool hovered = rect.contains(mousePos);

        // Outer dark border
        sf::RectangleShape outer(sf::Vector2f(rect.width, rect.height));
        outer.setPosition(rect.left, rect.top);
        outer.setFillColor(hovered ? sf::Color(102, 105, 140) : sf::Color(78, 80, 108));
        outer.setOutlineThickness(3.f);
        outer.setOutlineColor(sf::Color(28, 29, 42));
        window.draw(outer);

        // Top-left inner bevel highlight
        sf::RectangleShape topBevel(sf::Vector2f(rect.width - 6.f, 4.f));
        topBevel.setPosition(rect.left + 3.f, rect.top + 3.f);
        topBevel.setFillColor(hovered ? sf::Color(145, 148, 186) : sf::Color(115, 118, 152));
        window.draw(topBevel);

        // Bottom inner shadow
        sf::RectangleShape botBevel(sf::Vector2f(rect.width - 6.f, 4.f));
        botBevel.setPosition(rect.left + 3.f, rect.top + rect.height - 7.f);
        botBevel.setFillColor(sf::Color(46, 48, 68));
        window.draw(botBevel);

        // PvZ bright green button label with dark outline
        sf::Text txt(label, pvzFont, charSize);
        txt.setFillColor(hovered ? sf::Color(92, 245, 92) : sf::Color(52, 212, 52));
        txt.setOutlineColor(sf::Color(14, 22, 14));
        txt.setOutlineThickness(2.5f);
        sf::FloatRect b = txt.getLocalBounds();
        txt.setPosition(
            rect.left + (rect.width - b.width) * 0.5f - b.left,
            rect.top + (rect.height - b.height) * 0.5f - b.top
        );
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
            y + 56.f - tb.top
        );
        window.draw(titleText);
    }

    void drawVolumeRow(sf::RenderWindow& window, float x, float y, const std::string& label, int value, const sf::Vector2f& mousePos)
    {
        sf::Text lbl(label, pvzFont, 34);
        lbl.setFillColor(sf::Color(232, 196, 85));
        lbl.setOutlineColor(sf::Color(18, 16, 10));
        lbl.setOutlineThickness(2.f);
        lbl.setPosition(x, y);
        window.draw(lbl);

        sf::Text pct(std::to_string(value) + "%", pvzFont, 30);
        pct.setFillColor(sf::Color(220, 224, 240));
        pct.setPosition(x + 470.f, y + 4.f);
        window.draw(pct);

        float barY = y + 52.f;
        drawStoneButton(window, sf::FloatRect(x, barY, 64.f, 52.f), "-", mousePos, 40);
        drawStoneButton(window, sf::FloatRect(x + 476.f, barY, 64.f, 52.f), "+", mousePos, 40);

        // 10-segment volume bar
        int filled = value / 10;
        for (int i = 0; i < 10; ++i)
        {
            sf::RectangleShape seg(sf::Vector2f(32.f, 36.f));
            seg.setPosition(x + 82.f + i * 38.f, barY + 8.f);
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
        pauseBtnTex.loadFromFile("assets/Accessories/buttons/pause.png");
        pauseBtnSprite.setTexture(pauseBtnTex);
        pauseBtnSprite.setScale(1.4f, 1.4f);
        float btnW = pauseBtnTex.getSize().x * 1.4f;
        pauseBtnSprite.setPosition(1920.f - btnW - 20.f, 20.f);
    }

    void open(const sf::RenderWindow& window)
    {
        inSettings = false;
        sf::Vector2u sz = window.getSize();
        if (sz.x > 0 && sz.y > 0)
        {
            backdropTex.create(sz.x, sz.y);
            backdropTex.update(window);
            backdropSprite.setTexture(backdropTex, true);
            backdropSprite.setScale(1920.f / static_cast<float>(sz.x), 1080.f / static_cast<float>(sz.y));
            hasBackdrop = true;
        }
    }

    bool isInSettings() const { return inSettings; }
    void closeSettings() { inSettings = false; }

    sf::FloatRect getPauseButtonBounds() const
    {
        return pauseBtnSprite.getGlobalBounds();
    }

    void drawPauseButton(sf::RenderWindow& window)
    {
        sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        bool hovered = pauseBtnSprite.getGlobalBounds().contains(mousePos);
        pauseBtnSprite.setColor(hovered ? sf::Color(255, 255, 255, 255) : sf::Color(235, 235, 235, 230));
        window.draw(pauseBtnSprite);
    }

    PauseAction handleClick(sf::Vector2f mousePos, int& bg_volume, int& sfx_volume)
    {
        const float w = 720.f;
        const float h = 620.f;
        const float x = (1920.f - w) * 0.5f;
        const float y = (1080.f - h) * 0.5f + 20.f;

        if (!inSettings)
        {
            const float btnW = 460.f;
            const float btnH = 74.f;
            const float btnX = x + (w - btnW) * 0.5f;

            if (sf::FloatRect(btnX, y + 165.f, btnW, btnH).contains(mousePos))
                return PauseAction::Resume;
            if (sf::FloatRect(btnX, y + 260.f, btnW, btnH).contains(mousePos))
            {
                inSettings = true;
                return PauseAction::None;
            }
            if (sf::FloatRect(btnX, y + 355.f, btnW, btnH).contains(mousePos))
                return PauseAction::MainMenu;
            if (sf::FloatRect(btnX, y + 450.f, btnW, btnH).contains(mousePos))
                return PauseAction::Exit;
        }
        else
        {
            const float rowX = x + 90.f;
            // Music - / +
            if (sf::FloatRect(rowX, y + 217.f, 64.f, 52.f).contains(mousePos))
                bg_volume = std::max(0, bg_volume - 10);
            else if (sf::FloatRect(rowX + 476.f, y + 217.f, 64.f, 52.f).contains(mousePos))
                bg_volume = std::min(100, bg_volume + 10);
            // SFX - / +
            else if (sf::FloatRect(rowX, y + 357.f, 64.f, 52.f).contains(mousePos))
                sfx_volume = std::max(0, sfx_volume - 10);
            else if (sf::FloatRect(rowX + 476.f, y + 357.f, 64.f, 52.f).contains(mousePos))
                sfx_volume = std::min(100, sfx_volume + 10);
            // Back button
            else if (sf::FloatRect(x + (w - 360.f) * 0.5f, y + 465.f, 360.f, 74.f).contains(mousePos))
                inSettings = false;
        }

        return PauseAction::None;
    }

    void draw(sf::RenderWindow& window, int bg_volume, int sfx_volume)
    {
        if (hasBackdrop)
            window.draw(backdropSprite);

        sf::RectangleShape dim(sf::Vector2f(1920.f, 1080.f));
        dim.setFillColor(sf::Color(0, 0, 0, 155));
        window.draw(dim);

        const float w = 720.f;
        const float h = 620.f;
        const float x = (1920.f - w) * 0.5f;
        const float y = (1080.f - h) * 0.5f + 20.f;
        sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

        if (!inSettings)
        {
            drawGravestoneFrame(window, x, y, w, h, "PAUSED");

            const float btnW = 460.f;
            const float btnH = 74.f;
            const float btnX = x + (w - btnW) * 0.5f;

            drawStoneButton(window, sf::FloatRect(btnX, y + 165.f, btnW, btnH), "RESUME", mousePos);
            drawStoneButton(window, sf::FloatRect(btnX, y + 260.f, btnW, btnH), "SETTINGS", mousePos);
            drawStoneButton(window, sf::FloatRect(btnX, y + 355.f, btnW, btnH), "MAIN MENU", mousePos);
            drawStoneButton(window, sf::FloatRect(btnX, y + 450.f, btnW, btnH), "EXIT", mousePos);
        }
        else
        {
            drawGravestoneFrame(window, x, y, w, h, "SETTINGS");

            const float rowX = x + 90.f;
            drawVolumeRow(window, rowX, y + 165.f, "Music Volume", bg_volume, mousePos);
            drawVolumeRow(window, rowX, y + 305.f, "SFX Volume", sfx_volume, mousePos);
            drawStoneButton(window, sf::FloatRect(x + (w - 360.f) * 0.5f, y + 465.f, 360.f, 74.f), "BACK", mousePos);
        }
    }
};
