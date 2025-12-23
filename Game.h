#pragma once

class Game
{
    Font general_font;
    char** Game_grid;
    PLANTS allPlants;
    int bg_volume = 50; 
    const int grid_block_size_x = 82;
    const int grid_block_size_y = 98;
    const int grid_start_point_x = 480;
    const int grid_start_point_y = 150;
    const float level_scale_x = 1.85;
    const float level_scale_y = 1.7;

    int level_screen = 1;
    Day level1;
    Night level2;
    Fog level3;

    //ostream saving;


public:

    int sfx_volume = 50;

    Game()
    {
        general_font.loadFromFile("Data/Misc/font_main.otf"); 
        Game_grid = new char* [5];
        for (int i = 0; i < 5; i += 1)
        {
            Game_grid[i] = new char[9];
        }

        int count = 0;

        for (int i = 0; i < 5; i += 1)
        {
            for (int j = 0; j < 9; j += 1)
            {
                Game_grid[i][j] = 'Z';
                count += 1;
            }
        }


    }


    void main_game(RenderWindow& window)
    {
    
        Event events;
        while (window.isOpen())
        {

            while (window.pollEvent(events))
            {

                if (Keyboard::isKeyPressed(Keyboard::Escape))
                    window.close();


                //pause system
                if (Keyboard::isKeyPressed(Keyboard::Z))
                {
                    while (1)
                    {
                        if (Keyboard::isKeyPressed(Keyboard::X))
                            break;
                    }
                }

            }

            ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
            ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

            window.clear();



            if (level_screen == 1)
            {
                level1.draw_level(window, grid_start_point_x, grid_start_point_y, grid_block_size_x, grid_block_size_y, level_scale_x, level_scale_y, Game_grid, sfx_volume, allPlants, level_screen);
                level1.level_collision_function(sfx_volume, allPlants);
                level1.draw_plants(window, level_scale_x, level_scale_y, grid_block_size_x, grid_block_size_y, grid_start_point_x, grid_start_point_y, Game_grid, sfx_volume, allPlants);
                level1.placement(window, grid_start_point_x, grid_block_size_x, level_scale_x, grid_start_point_y, grid_block_size_y, level_scale_y, Game_grid, sfx_volume, allPlants);
            }
            else if (level_screen == 2)
            {
                level2.draw_level(window, grid_start_point_x, grid_start_point_y, grid_block_size_x, grid_block_size_y, level_scale_x, level_scale_y, Game_grid, sfx_volume, allPlants,level_screen);
                level2.level_collision_function(sfx_volume, allPlants);
                level2.draw_plants(window, level_scale_x, level_scale_y, grid_block_size_x, grid_block_size_y, grid_start_point_x, grid_start_point_y, Game_grid, sfx_volume, allPlants);
                level2.placement(window, grid_start_point_x, grid_block_size_x, level_scale_x, grid_start_point_y, grid_block_size_y, level_scale_y, Game_grid, sfx_volume, allPlants);
            }
            else if (level_screen == 3)
            {
                level3.draw_level(window, grid_start_point_x, grid_start_point_y, grid_block_size_x, grid_block_size_y, level_scale_x, level_scale_y, Game_grid, sfx_volume, allPlants, level_screen);
                level3.level_collision_function(sfx_volume, allPlants);
                level3.draw_plants(window, level_scale_x, level_scale_y, grid_block_size_x, grid_block_size_y, grid_start_point_x, grid_start_point_y, Game_grid, sfx_volume, allPlants);
                level3.placement(window, grid_start_point_x, grid_block_size_x, level_scale_x, grid_start_point_y, grid_block_size_y, level_scale_y, Game_grid, sfx_volume, allPlants);
            }



            window.display();
        }
    
    }


    ~Game()
    {
       for (int i = 0; i < 9; i += 1)
           delete[]Game_grid[i];

        delete[]Game_grid;

    }

};
