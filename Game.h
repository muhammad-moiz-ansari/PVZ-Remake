#pragma once
#include <chrono>
#include <fstream>
#include <iostream>
#include <string>
#include <thread>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif
using namespace sf;

class Game
{
private:
    const int grid_block_size_x = 82;
    const int grid_block_size_y = 98;
    const int grid_start_point_x = 480;
    const int grid_start_point_y = 150;
    const float level_scale_x = 1.85f;
    const float level_scale_y = 1.7f;

    char** Game_grid;
    RenderWindow window;

    // Font
    Font* general_font;

    // Home screen
    Texture* Home_texture;
    Sprite* Home_sprite;

    // Level 1 setup
    Texture* DayTexture;

    // Volumes
    int sfx_volume;
    int bg_volume;

    // View & UI
    View* view;
    Menu* menu;
    Event* events;

    // Levels
    Day* level1;
    Night* level2;
    Fog* level3;

    PLANTS allPlants;
    PauseMenu pauseMenu;

    Music bgMusic;
    std::string currentTrack;
    float lastMusicVolume;

    int level_screen;
    int lastActiveLevel;
    bool isPaused;
    bool pauseRequested;

    // Scoring & HUD
    int sessionScore;
    bool runScoreSaved;
    Font scoreHudFont;
    Text scoreHudText;
    RectangleShape scoreHudBox;

    // Display mode (Fullscreen / Windowed / Small)
    DisplayMode activeDisplayMode;
    DisplayMode desiredDisplayMode;

    bool needManualPace;
    std::chrono::steady_clock::time_point nextFrameTime;

public:
    Game();

    // Getters
    Menu* getMenu();
    RenderWindow& getWindow();
    Sprite& getHomeSprite();
    View& getView();
    int& getsfx_Volume();
    int& getbg_volume();
    DisplayMode& getDisplayMode();

    // Functions
    void createGameGrid();
    void runWindowEvents();
    void initializeGameGrid();
    void createWindow();
    void applyDisplayMode(DisplayMode mode);
    void syncDisplayMode();
    void paceFrame();
    void resetSession();
    std::string getLevelLabel(int lvl, bool victory = false) const;
    void recordCurrentRunScore(bool victory = false);
    void drawScoreHud();
    void updateMusic();
    void drawGame();

    ~Game();
};

inline Game::Game()
{
    Game_grid = nullptr;
    level_screen = 1;
    lastActiveLevel = 1;
    isPaused = false;
    pauseRequested = false;
    sessionScore = 0;
    runScoreSaved = false;
    activeDisplayMode = DisplayMode::Fullscreen;
    desiredDisplayMode = DisplayMode::Fullscreen;
    lastMusicVolume = -1.f;
    needManualPace = false;

    // Font
    general_font = new Font();
    general_font->loadFromFile("assets/Fonts/Scary Zombie.ttf");

    scoreHudFont.loadFromFile("assets/Fonts/font_main.otf");
    scoreHudText.setFont(scoreHudFont);
    scoreHudText.setCharacterSize(34);
    scoreHudText.setFillColor(Color(255, 240, 175));
    scoreHudText.setOutlineColor(Color(18, 14, 10));
    scoreHudText.setOutlineThickness(3.5f);
    scoreHudBox.setFillColor(Color(42, 34, 52, 220));
    scoreHudBox.setOutlineColor(Color(156, 148, 178, 240));
    scoreHudBox.setOutlineThickness(3.f);

    // Home Screen
    Home_texture = new Texture();
    Home_sprite = new Sprite();
    Home_texture->loadFromFile("assets/backgrounds/menu.png");
    Home_sprite->setTexture(*Home_texture);
    Home_sprite->setPosition(0, 0);

    // Level setup
    DayTexture = new Texture();
    DayTexture->loadFromFile("assets/backgrounds/level1.png");
    level1 = new Day();
    level2 = new Night();
    level3 = new Fog();

    // Volumes
    sfx_volume = 50;
    bg_volume = 50;

    // View
    view = new View(FloatRect(0, 0, 1920, 1080));
    window.setView(*view);

    menu = new Menu();
    events = new Event();
}

inline Menu* Game::getMenu()
{
    return menu;
}

inline RenderWindow& Game::getWindow()
{
    return window;
}

inline Sprite& Game::getHomeSprite()
{
    return *Home_sprite;
}

inline View& Game::getView()
{
    return *view;
}

inline int& Game::getsfx_Volume()
{
    return sfx_volume;
}

inline int& Game::getbg_volume()
{
    return bg_volume;
}

inline DisplayMode& Game::getDisplayMode()
{
    return desiredDisplayMode;
}

inline void Game::createGameGrid()
{
    Game_grid = new char* [5];
    for (int i = 0; i < 5; i += 1)
    {
        Game_grid[i] = new char[9];
    }
}

inline void Game::initializeGameGrid()
{
    for (int i = 0; i < 5; i += 1)
    {
        for (int j = 0; j < 9; j += 1)
        {
            Game_grid[i][j] = 'Z';
        }
    }
}

inline void Game::applyDisplayMode(DisplayMode mode)
{
    activeDisplayMode = mode;
    desiredDisplayMode = mode;

    if (mode == DisplayMode::Fullscreen)
    {
        window.create(VideoMode(1920, 1080), "Plants VS Zombies", Style::Fullscreen);
    }
    else
    {
        unsigned int winW = (mode == DisplayMode::Small) ? 960u : 1280u;
        unsigned int winH = (mode == DisplayMode::Small) ? 540u : 720u;
        window.create(VideoMode(winW, winH), "Plants VS Zombies", Style::Titlebar | Style::Close);
        VideoMode desktop = VideoMode::getDesktopMode();
        int posX = std::max(0, static_cast<int>(desktop.width - winW) / 2);
        int posY = std::max(0, static_cast<int>(desktop.height - winH) / 2);
        window.setPosition(Vector2i(posX, posY));
    }

    window.setVerticalSyncEnabled(true);
    window.setView(*view);
    nextFrameTime = std::chrono::steady_clock::now();
}

inline void Game::syncDisplayMode()
{
    if (desiredDisplayMode != activeDisplayMode)
    {
        applyDisplayMode(desiredDisplayMode);
    }
}

inline void Game::createWindow()
{
    applyDisplayMode(desiredDisplayMode);

    needManualPace = false;
#ifdef _WIN32
    DEVMODEW dm{};
    dm.dmSize = sizeof(dm);
    if (EnumDisplaySettingsW(nullptr, ENUM_CURRENT_SETTINGS, &dm) && dm.dmDisplayFrequency > 62)
    {
        needManualPace = true;
    }
#endif
    nextFrameTime = std::chrono::steady_clock::now();
}

inline void Game::paceFrame()
{
    if (!needManualPace)
        return;

    constexpr auto frameDuration = std::chrono::microseconds(16667);
    nextFrameTime += frameDuration;
    auto now = std::chrono::steady_clock::now();

    if (now > nextFrameTime + frameDuration)
    {
        nextFrameTime = now;
        return;
    }

    while (now < nextFrameTime)
    {
        auto remaining = nextFrameTime - now;
        if (remaining > std::chrono::milliseconds(2))
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        else
            std::this_thread::yield();
        now = std::chrono::steady_clock::now();
    }
}

inline void Game::runWindowEvents()
{
    while (window.pollEvent(*events))
    {
        if (events->type == Event::Closed)
        {
            if (menu->getWindow() == 9)
                recordCurrentRunScore(false);
            window.close();
        }

        if (events->type == Event::KeyPressed)
        {
            if (menu->getWindow() == 1 && events->key.code == Keyboard::Enter)
            {
                menu->setWindow(2);
            }
            else if (events->key.code == Keyboard::Escape &&
                     (menu->getWindow() == 5 || menu->getWindow() == 6 || menu->getWindow() == 7 || menu->getWindow() == 8))
            {
                menu->returnToMainMenu(*view, *Home_sprite);
            }
            else if (menu->getWindow() == 9 && (events->key.code == Keyboard::Escape || events->key.code == Keyboard::P))
            {
                if (!isPaused)
                {
                    pauseRequested = true;
                }
                else if (pauseMenu.isInSettings())
                {
                    pauseMenu.closeSettings();
                }
                else
                {
                    isPaused = false;
                }
            }
        }

        if (events->type == Event::MouseButtonPressed && events->mouseButton.button == Mouse::Left && menu->getWindow() == 9)
        {
            Vector2f mousePos = window.mapPixelToCoords(Vector2i(events->mouseButton.x, events->mouseButton.y));
            if (!isPaused)
            {
                if (pauseMenu.getPauseButtonBounds().contains(mousePos))
                {
                    pauseRequested = true;
                }
            }
            else
            {
                PauseAction action = pauseMenu.handleClick(mousePos, bg_volume, sfx_volume, desiredDisplayMode);
                syncDisplayMode();
                if (action == PauseAction::Resume)
                {
                    isPaused = false;
                }
                else if (action == PauseAction::MainMenu)
                {
                    recordCurrentRunScore(false);
                    isPaused = false;
                    menu->setWindow(2);
                }
                else if (action == PauseAction::Exit)
                {
                    recordCurrentRunScore(false);
                    window.close();
                }
            }
        }

        if (menu->getWindow() == 6)
        {
            menu->scrollingInstructions(*view, window, *events, *Home_sprite);
        }
        if (menu->getWindow() == 7)
        {
            menu->scrollingCredits(*view, window, *events, *Home_sprite);
        }
    }
}

inline void Game::resetSession()
{
    delete level1;
    delete level2;
    delete level3;
    level1 = new Day();
    level2 = new Night();
    level3 = new Fog();

    for (int count = 0; count < 45; count += 1)
    {
        allPlants.cats[count].end_peaShooter();
        allPlants.fumePlant[count].end_peaShooter();
        allPlants.testPlant[count].end_peaShooter();
        allPlants.snowPlant[count].end_peaShooter();
        allPlants.repeater[count].end_peaShooter2();
        allPlants.sunflowers[count].end_sunflower();
        allPlants.wallnuts[count].end_wallnut();
    }

    isPaused = false;
    pauseRequested = false;
    sessionScore = 0;
    runScoreSaved = false;
    lastActiveLevel = 1;
}

inline std::string Game::getLevelLabel(int lvl, bool victory) const
{
    if (victory)
        return "Victory!";
    if (lvl == 1)
        return "Day (Lv 1)";
    if (lvl == 2)
        return "Night (Lv 2)";
    if (lvl == 3)
        return "Fog (Lv 3)";
    return "Day (Lv 1)";
}

inline void Game::recordCurrentRunScore(bool victory)
{
    if (!runScoreSaved && sessionScore > 0)
    {
        HighscoreManager::recordScore(sessionScore, getLevelLabel(lastActiveLevel, victory));
        runScoreSaved = true;
    }
}

inline void Game::drawScoreHud()
{
    scoreHudText.setString("SCORE : " + std::to_string(sessionScore));
    FloatRect tb = scoreHudText.getLocalBounds();
    FloatRect pauseRect = pauseMenu.getPauseBaseBounds();
    const float padX = 24.f;
    const float boxW = std::max(230.f, tb.width + padX * 2.f);
    const float boxH = pauseRect.height;
    const float rightEdge = pauseRect.left - 14.f;
    const float boxX = rightEdge - boxW;
    const float boxY = pauseRect.top;

    scoreHudBox.setSize(Vector2f(boxW, boxH));
    scoreHudBox.setPosition(boxX, boxY);
    scoreHudText.setOrigin(tb.left + tb.width * 0.5f, tb.top + tb.height * 0.5f);
    scoreHudText.setPosition(boxX + boxW * 0.5f, boxY + boxH * 0.5f - 1.f);

    window.draw(scoreHudBox);
    window.draw(scoreHudText);
}

inline void Game::updateMusic()
{
    std::string targetTrack;
    int screen = getMenu()->getWindow();

    if (screen == 1)
    {
        targetTrack = "assets/Music/intro_mus.ogg";
    }
    else if (screen == 9)
    {
        bool levelActive = (level_screen == 1 && level1->isStarted()) ||
                           (level_screen == 2 && level2->isStarted()) ||
                           (level_screen == 3 && level3->isStarted());

        if (!levelActive)
            targetTrack = "assets/Music/bowl.ogg";
        else if (level_screen == 1)
            targetTrack = "assets/Music/day.ogg";
        else if (level_screen == 2)
            targetTrack = "assets/Music/night.ogg";
        else if (level_screen == 3)
            targetTrack = "assets/Music/fog.ogg";
    }
    else
    {
        targetTrack = "assets/Music/menu.ogg";
    }

    if (!targetTrack.empty() && targetTrack != currentTrack)
    {
        bgMusic.stop();
        if (bgMusic.openFromFile(targetTrack))
        {
            currentTrack = targetTrack;
            bgMusic.setLoop(true);
            bgMusic.play();
        }
    }

    float vol = isPaused ? (bg_volume * 0.35f) : static_cast<float>(bg_volume);
    if (vol != lastMusicVolume)
    {
        bgMusic.setVolume(vol);
        lastMusicVolume = vol;
    }
}

inline void Game::drawGame()
{
    updateMusic();

    if (getMenu()->getWindow() != 9)
    {
        level1->getClock().restart();
        level2->getClock().restart();
        level3->getClock().restart();
    }

    // New Game
    if (getMenu()->getWindow() == 3)
    {
        resetSession();
        initializeGameGrid();
        level_screen = 1;
        getMenu()->getWindow() = 9;
    }

    // Continue (Load saved progress from savegame.dat)
    if (getMenu()->getWindow() == 4)
    {
        resetSession();

        string saveData;
        ifstream loading("savegame.dat");
        if (loading.is_open() && (loading >> saveData) && saveData.size() >= 46)
        {
            int count = 0;
            for (int i = 0; i < 5; i += 1)
            {
                for (int j = 0; j < 9; j += 1)
                {
                    char cell = saveData.at(count);
                    Game_grid[i][j] = cell;

                    if (cell == 'P') allPlants.testPlant[count].revive(5);
                    else if (cell == 'S') allPlants.sunflowers[count].revive(5);
                    else if (cell == 'W') allPlants.wallnuts[count].revive(30);
                    else if (cell == 'R') allPlants.repeater[count].revive(7);
                    else if (cell == 'T') allPlants.cats[count].revive(4);
                    else if (cell == 'N') allPlants.snowPlant[count].revive(4);
                    else if (cell == 'F') allPlants.fumePlant[count].revive(4);

                    count += 1;
                }
            }

            int savedLevel = saveData.at(45) - '0';
            level_screen = (savedLevel >= 1 && savedLevel <= 3) ? savedLevel : 1;
            lastActiveLevel = level_screen;

            int savedScore = 0;
            if (loading >> savedScore && savedScore >= 0)
                sessionScore = savedScore;
        }
        else
        {
            // Fallback cleanly to Level 1 if no valid save exists yet
            initializeGameGrid();
            level_screen = 1;
        }

        getMenu()->getWindow() = 9;
    }

    // Active Gameplay
    if (getMenu()->getWindow() == 9)
    {
        if (level_screen == 0)
        {
            bool fullVictory = (lastActiveLevel == 3 && level3->isWon());
            recordCurrentRunScore(fullVictory);
            isPaused = false;
            pauseRequested = false;
            level_screen = 1;
            getMenu()->setWindow(2);
            return;
        }

        if (isPaused)
        {
            pauseMenu.draw(window, bg_volume, sfx_volume, desiredDisplayMode);
            return;
        }

        lastActiveLevel = level_screen;

        if (level_screen == 1)
        {
            level1->draw_level(window, grid_start_point_x, grid_start_point_y, grid_block_size_x, grid_block_size_y, level_scale_x, level_scale_y, Game_grid, sfx_volume, allPlants, level_screen);
            if (!pauseRequested) level1->level_collision_function(sfx_volume, allPlants);
            level1->draw_plants(window, level_scale_x, level_scale_y, grid_block_size_x, grid_block_size_y, grid_start_point_x, grid_start_point_y, Game_grid, sfx_volume, allPlants);
            if (!pauseRequested) level1->placement(window, grid_start_point_x, grid_block_size_x, level_scale_x, grid_start_point_y, grid_block_size_y, level_scale_y, Game_grid, sfx_volume, allPlants);
            level1->updateScore(sessionScore);
        }
        else if (level_screen == 2)
        {
            level2->draw_level(window, grid_start_point_x, grid_start_point_y, grid_block_size_x, grid_block_size_y, level_scale_x, level_scale_y, Game_grid, sfx_volume, allPlants, level_screen);
            if (!pauseRequested) level2->level_collision_function(sfx_volume, allPlants);
            level2->draw_plants(window, level_scale_x, level_scale_y, grid_block_size_x, grid_block_size_y, grid_start_point_x, grid_start_point_y, Game_grid, sfx_volume, allPlants);
            if (!pauseRequested) level2->placement(window, grid_start_point_x, grid_block_size_x, level_scale_x, grid_start_point_y, grid_block_size_y, level_scale_y, Game_grid, sfx_volume, allPlants);
            level2->updateScore(sessionScore);
        }
        else if (level_screen == 3)
        {
            level3->draw_level(window, grid_start_point_x, grid_start_point_y, grid_block_size_x, grid_block_size_y, level_scale_x, level_scale_y, Game_grid, sfx_volume, allPlants, level_screen);
            if (!pauseRequested) level3->level_collision_function(sfx_volume, allPlants);
            level3->draw_plants(window, level_scale_x, level_scale_y, grid_block_size_x, grid_block_size_y, grid_start_point_x, grid_start_point_y, Game_grid, sfx_volume, allPlants);
            if (!pauseRequested) level3->placement(window, grid_start_point_x, grid_block_size_x, level_scale_x, grid_start_point_y, grid_block_size_y, level_scale_y, Game_grid, sfx_volume, allPlants);
            level3->updateScore(sessionScore);
        }

        drawScoreHud();

        if (pauseRequested)
        {
            pauseMenu.open(window);
            pauseRequested = false;
            isPaused = true;
            pauseMenu.draw(window, bg_volume, sfx_volume, desiredDisplayMode);
            return;
        }

        pauseMenu.drawPauseButton(window);
    }
}

inline Game::~Game()
{
    delete general_font;

    delete Home_texture;
    delete Home_sprite;

    delete DayTexture;
    delete level1;
    delete level2;
    delete level3;

    delete view;
    delete menu;
    delete events;

    if (Game_grid != nullptr)
    {
        for (int i = 0; i < 5; i += 1)
            delete[] Game_grid[i];
        delete[] Game_grid;
    }
}
