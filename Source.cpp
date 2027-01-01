#include <iostream>
#include <fstream>
#include <ctime>
#include <string>
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include "DisplayMode.h"
#include "HighscoreManager.h"
#include "Menu.h"
#include "SoundManager.h"
#include "plants.h"
#include "Accessories.h"
#include "Zombies.h"
#include "Collision.h"
#include "levels.h"
#include "PauseMenu.h"
#include "Game.h"

using namespace sf;

int main()
{
    Game* game = new Game();

    srand(static_cast<unsigned int>(time(0)));

    // Creating 5x9 game grid
    game->createGameGrid();
    game->initializeGameGrid();

    // Creating window
    game->createWindow();

    while (game->getWindow().isOpen())
    {
        // Window Events
        game->runWindowEvents();

        // Clear back buffer before drawing the new frame
        game->getWindow().clear();

        // Running Main Menu
        game->getMenu()->runMainMenu(game->getWindow(), game->getHomeSprite(), game->getView(), game->getsfx_Volume(), game->getbg_volume(), game->getDisplayMode());
        game->syncDisplayMode();

        // Gameplay / Level Rendering
        game->drawGame();

        // Present frame & pace cleanly on high-refresh displays
        game->getWindow().display();
        game->paceFrame();
    }

    delete game;

    return 0;
}
