#pragma once
#include <fstream>
#include <iostream>
#include <string>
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

    int level_screen;
    bool isPaused;

public:
    Game();

    // Getters
    Menu* getMenu();
    RenderWindow& getWindow();
    Sprite& getHomeSprite();
    View& getView();
    int& getsfx_Volume();
    int& getbg_volume();

    // Functions
    void createGameGrid();
    void runWindowEvents();
    void initializeGameGrid();
    void createWindow();
    void resetSession();
    void drawGame();

    ~Game();
};

inline Game::Game()
{
    Game_grid = nullptr;
    level_screen = 1;
    isPaused = false;

    // Font
    general_font = new Font();
    general_font->loadFromFile("Data/Fonts/Scary Zombie.ttf");

    // Home Screen
    Home_texture = new Texture();
    Home_sprite = new Sprite();
    Home_texture->loadFromFile("Data/backgrounds/menu.png");
    Home_sprite->setTexture(*Home_texture);
    Home_sprite->setPosition(0, 0);

    // Level setup
    DayTexture = new Texture();
    DayTexture->loadFromFile("Data/backgrounds/level1.png");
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

inline void Game::createWindow()
{
    window.create(VideoMode(1920, 1080), "Plants VS Zombies", Style::Fullscreen);
    window.setFramerateLimit(60);
}

inline void Game::runWindowEvents()
{
    while (window.pollEvent(*events))
    {
        if (events->type == Event::Closed)
        {
            window.close();
        }

        if (events->type == Event::KeyPressed)
        {
            if (events->key.code == Keyboard::Escape)
            {
                window.close();
            }
            else if (menu->getWindow() == 1 && events->key.code == Keyboard::Enter)
            {
                menu->setWindow(2);
            }
            else if (menu->getWindow() == 9)
            {
                // Non-blocking pause toggle: Z to pause, X to resume
                if (events->key.code == Keyboard::Z)
                {
                    isPaused = true;
                }
                else if (events->key.code == Keyboard::X)
                {
                    isPaused = false;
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
}

inline void Game::drawGame()
{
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

    // Continue (Load saved progress from Text.txt)
    if (getMenu()->getWindow() == 4)
    {
        resetSession();

        string saveData;
        ifstream loading("Text.txt");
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
            isPaused = false;
            level_screen = 1;
            getMenu()->setWindow(2);
            return;
        }

        if (isPaused)
        {
            window.draw(*Home_sprite);
            RectangleShape dim(Vector2f(1920.f, 1080.f));
            dim.setFillColor(Color(0, 0, 0, 170));
            window.draw(dim);

            Text pauseTitle("PAUSED", *general_font, 110);
            pauseTitle.setFillColor(Color::White);
            FloatRect titleBounds = pauseTitle.getLocalBounds();
            pauseTitle.setPosition((1920.f - titleBounds.width) / 2.f, 380.f);
            window.draw(pauseTitle);

            Text pauseHint("Press X to Resume", *general_font, 50);
            pauseHint.setFillColor(Color(220, 220, 220));
            FloatRect hintBounds = pauseHint.getLocalBounds();
            pauseHint.setPosition((1920.f - hintBounds.width) / 2.f, 540.f);
            window.draw(pauseHint);
            return;
        }

        if (level_screen == 1)
        {
            level1->draw_level(window, grid_start_point_x, grid_start_point_y, grid_block_size_x, grid_block_size_y, level_scale_x, level_scale_y, Game_grid, sfx_volume, allPlants, level_screen);
            level1->level_collision_function(sfx_volume, allPlants);
            level1->draw_plants(window, level_scale_x, level_scale_y, grid_block_size_x, grid_block_size_y, grid_start_point_x, grid_start_point_y, Game_grid, sfx_volume, allPlants);
            level1->placement(window, grid_start_point_x, grid_block_size_x, level_scale_x, grid_start_point_y, grid_block_size_y, level_scale_y, Game_grid, sfx_volume, allPlants);
        }
        else if (level_screen == 2)
        {
            level2->draw_level(window, grid_start_point_x, grid_start_point_y, grid_block_size_x, grid_block_size_y, level_scale_x, level_scale_y, Game_grid, sfx_volume, allPlants, level_screen);
            level2->level_collision_function(sfx_volume, allPlants);
            level2->draw_plants(window, level_scale_x, level_scale_y, grid_block_size_x, grid_block_size_y, grid_start_point_x, grid_start_point_y, Game_grid, sfx_volume, allPlants);
            level2->placement(window, grid_start_point_x, grid_block_size_x, level_scale_x, grid_start_point_y, grid_block_size_y, level_scale_y, Game_grid, sfx_volume, allPlants);
        }
        else if (level_screen == 3)
        {
            level3->draw_level(window, grid_start_point_x, grid_start_point_y, grid_block_size_x, grid_block_size_y, level_scale_x, level_scale_y, Game_grid, sfx_volume, allPlants, level_screen);
            level3->level_collision_function(sfx_volume, allPlants);
            level3->draw_plants(window, level_scale_x, level_scale_y, grid_block_size_x, grid_block_size_y, grid_start_point_x, grid_start_point_y, Game_grid, sfx_volume, allPlants);
            level3->placement(window, grid_start_point_x, grid_block_size_x, level_scale_x, grid_start_point_y, grid_block_size_y, level_scale_y, Game_grid, sfx_volume, allPlants);
        }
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
