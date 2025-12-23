#include <iostream>
#include <ctime>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>
#include "Packets.h"
#include "plants.h"
#include "Accessories.h"
#include "Zombies.h"
#include "Collision.h"
#include "Levels.h"
#include "Game.h"

using namespace sf;

int main()
{

    srand(time(0));

    ///window
    RenderWindow window(VideoMode(1920, 1080), "Plants VS Zombies", Style::Fullscreen);

    //level 1 setup
    Game* I_poured_A_lot_of_effort_into_This = new Game;
    I_poured_A_lot_of_effort_into_This->main_game(window);


    delete I_poured_A_lot_of_effort_into_This;

    return 0;
}

