#pragma once


using namespace sf;

/////////////////
//			   //
//     Day     //
//			   //
/////////////////

class Day
{

	Texture DayTexture;
	Wave waves;
	hearts lev_hearts;
	GameOver ded;

	Roster lev_roster;

	Collision_detecting collision;
	Mower mows[5];

	//	PLANTS allPlants;

	int score = 0;
	int lastSunCount = 500;
	bool clearBonusAwarded = false;

	BasicZombie zombies[9];
	int zombies_no = 9;

	FootballZombie zombiesF[9];
	int zombies_noF = 9;

	Sun level_sun;
	Sprite BG_sprite;
	Clock clock;
	Clock sun_clock;

	//in_game_currency
	int sun_count = 500;
	Text sun_count_text;
	Texture text_box_texture;
	Sprite text_box_sprite;
	char selected_identifier = 'Z';

	Ghost_block gb;
	Shovel sh;

	//////////////////////////////////////////////////////////

	bool won = true;

	bool fast_exit = false;
	bool packet_sfx_help = true;
	int sun_needed = 0;

	bool cherry_help = true;
	bool blover_help = true;
	bool heartBool[2];

	const float level_scale_x = 1.85;
	const float level_scale_y = 1.7;
	Font general_font;

public:

	SoundBuffer placeBuff;
	Sound placeSFX;

	SoundBuffer packBuff;
	Sound packSFX;


	bool* list_of_packs;

	Day()
	{
		DayTexture.loadFromFile("assets/backgrounds/level1.png");

		heartBool[0] = true;
		heartBool[1] = true;

		list_of_packs = new bool[9] {0};

		BG_sprite.setTexture(DayTexture);
		BG_sprite.setPosition(0, 30);
		BG_sprite.setScale(level_scale_x, level_scale_y);
		level_sun.setSun(1500, 700);




		/////////////////////////////////////////


		placeBuff.loadFromFile("assets/Sounds/planted.ogg");
		placeSFX.setBuffer(placeBuff);

		packBuff.loadFromFile("assets/Sounds/packet.ogg");
		packSFX.setBuffer(packBuff);


	}

	Clock& getClock()
	{
		return clock;
	}

	bool isStarted() const
	{
		return lev_roster.LETS_GOOOO;
	}

	bool isWon() const
	{
		return !won;
	}

	void updateScore(int& sessionScore)
	{
		if (sun_count > lastSunCount)
			sessionScore += (sun_count - lastSunCount);
		lastSunCount = sun_count;

		for (int i = 0; i < zombies_no; ++i)
		{
			if (zombies[i].health <= 0 && !zombies[i].scoreAwarded)
			{
				zombies[i].scoreAwarded = true;
				sessionScore += 100;
			}
		}
		for (int i = 0; i < zombies_noF; ++i)
		{
			if (zombiesF[i].health <= 0 && !zombiesF[i].scoreAwarded)
			{
				zombiesF[i].scoreAwarded = true;
				sessionScore += 200;
			}
		}

		if (!won && !clearBonusAwarded)
		{
			clearBonusAwarded = true;
			sessionScore += 500;
		}

		score = sessionScore;
	}

	void draw_level(RenderWindow& window, const int& grid_start_point_x, const int& grid_start_point_y, const int& grid_block_size_x, const int& grid_block_size_y, const float& level_scale_x, const float& level_scale_y, char** Game_grid, int& sfx_volume, PLANTS& allPlants, int& level_screens)
	{

		/////////////////////////////// background

		window.draw(BG_sprite);
		lev_hearts.draw(window, heartBool);

		if (!lev_roster.LETS_GOOOO)
		{
			sun_clock.restart();
			clock.restart();
			window.draw(BG_sprite);
			lev_roster.draw_Roster(window, list_of_packs, sfx_volume, packSFX, packet_sfx_help);
		}

		if (lev_roster.LETS_GOOOO)
		{

			sh.draw_shovel(window, Game_grid, selected_identifier, grid_block_size_x, grid_start_point_x, level_scale_x, grid_block_size_y, grid_start_point_y, level_scale_y, sfx_volume, allPlants);
			gb.draw_ghost_block(window, selected_identifier, grid_block_size_x, grid_start_point_x, level_scale_x, grid_block_size_y, grid_start_point_y, level_scale_y, 'Z');

			////////////////////////////////////// sun collection

			level_sun.sun_drop_and_collect(window, sun_count, sfx_volume, sun_clock);

			////////////////////////////////////	zombie spawn and collision calling, time ascending


			if (clock.getElapsedTime().asSeconds() > 45)
				zombiesF[0].draw_zombie_basic(window, 4, sfx_volume);
			else zombiesF[0].main_clock.restart();


			if (clock.getElapsedTime().asSeconds() > 50)
				zombiesF[1].draw_zombie_basic(window, 2, sfx_volume);
			else zombiesF[1].main_clock.restart();


			if (clock.getElapsedTime().asSeconds() > 55)
				zombiesF[2].draw_zombie_basic(window, 3, sfx_volume);
			else zombiesF[2].main_clock.restart();

			if (clock.getElapsedTime().asSeconds() > 60)
				zombiesF[3].draw_zombie_basic(window, 0, sfx_volume);
			else zombiesF[3].main_clock.restart();


			if (clock.getElapsedTime().asSeconds() > 65)
				zombiesF[4].draw_zombie_basic(window, 1, sfx_volume);
			else zombiesF[4].main_clock.restart();


			if (clock.getElapsedTime().asSeconds() > 100)
				zombiesF[5].draw_zombie_basic(window, 3, sfx_volume);
			else zombiesF[5].main_clock.restart();

			if (clock.getElapsedTime().asSeconds() > 110)
				zombiesF[6].draw_zombie_basic(window, 0, sfx_volume);
			else zombiesF[6].main_clock.restart();


			if (clock.getElapsedTime().asSeconds() > 120)
				zombiesF[7].draw_zombie_basic(window, 2, sfx_volume);
			else zombiesF[7].main_clock.restart();


			if (clock.getElapsedTime().asSeconds() > 130)
				zombiesF[8].draw_zombie_basic(window, 1, sfx_volume);
			else zombiesF[8].main_clock.restart();



			if (clock.getElapsedTime().asSeconds() > 10)
				zombies[0].draw_zombie_basic(window, 0, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 20)
				zombies[1].draw_zombie_basic(window, 2, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 25)
				zombies[2].draw_zombie_basic(window, 1, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 30)
				zombies[3].draw_zombie_basic(window, 4, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 35)
				zombies[4].draw_zombie_basic(window, 3, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 55)
				zombies[5].draw_zombie_basic(window, 0, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 75)
				zombies[6].draw_zombie_basic(window, 1, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 80)
				zombies[7].draw_zombie_basic(window, 2, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 90)
				zombies[8].draw_zombie_basic(window, 4, sfx_volume);

			///////////////// mowers

			mows[0].draw_mower(window, 0, sfx_volume);
			mows[1].draw_mower(window, 1, sfx_volume);
			mows[2].draw_mower(window, 2, sfx_volume);
			mows[3].draw_mower(window, 3, sfx_volume);
			mows[4].draw_mower(window, 4, sfx_volume);


			if (
				(zombiesF[8].health <= 0 && zombiesF[7].health <= 0 && zombiesF[6].health <= 0 && zombiesF[5].health <= 0) &&
				(zombies[8].health <= 0 && zombies[7].health <= 0 && zombies[6].health <= 0 && zombies[5].health <= 0)
				)

			{

				if (won)
				{
					won = false;
					clock.restart();
				}

				waves.win_func(sfx_volume);
				if (clock.getElapsedTime().asSeconds() >= 5)
				{
					level_screens = 2;
					ofstream output("savegame.dat");

					int count = 0;
					for (int i = 0; i < 5; i += 1)
					{
						for (int j = 0; j < 9; j += 1)
						{
							output << Game_grid[i][j];

							allPlants.cats[count].end_peaShooter();
							allPlants.fumePlant[count].end_peaShooter();
							allPlants.testPlant[count].end_peaShooter();
							allPlants.snowPlant[count].end_peaShooter();
							allPlants.repeater[count].end_peaShooter2();
							allPlants.sunflowers[count].end_sunflower();
							allPlants.wallnuts[count].end_wallnut();

							Game_grid[i][j] = 'Z';
							count += 1;
						}
					}
					output << to_string(2) << ' ' << score;
				}
			}
			if (!heartBool[0] && !heartBool[1])
			{
				int count = 0;
				for (int i = 0; i < 5; i += 1)
				{
					for (int j = 0; j < 9; j += 1)
					{
						allPlants.cats[count].end_peaShooter();
						allPlants.fumePlant[count].end_peaShooter();
						allPlants.testPlant[count].end_peaShooter();
						allPlants.snowPlant[count].end_peaShooter();
						allPlants.repeater[count].end_peaShooter2();
						allPlants.sunflowers[count].end_sunflower();
						allPlants.wallnuts[count].end_wallnut();
						Game_grid[i][j] = 'Z';
						count += 1;
					}
				}

				ded.Over_display(window, level_screens);
			}

			waves.zombie_waves(window, clock, sfx_volume);
		}

	}

	void level_collision_function(int& sfx_volume, PLANTS& allPlants)
	{
		for (int i = 0; i < 45; i += 1)
		{
			allPlants.testPlant[i].zombie_present = false;
			allPlants.snowPlant[i].zombie_present = false;
			allPlants.repeater[i].zombie_present = false;
			allPlants.fumePlant[i].zombie_present = false;
			allPlants.cats[i].zombie_present = false;
		}

		////////////////////////////////////zombie collision projectile	

		for (int i = 0; i < 45; i += 1)
		{
			for (int j = 0; j < zombies_no; j += 1)
			{
				collision.death_check(zombies[j], heartBool);
				collision.death_check(zombiesF[j], heartBool);

				//every plant aginst every zombie

				if (allPlants.testPlant[i].row_number == zombies[j].row_number && zombies[j].health >= -1)
				{
					collision.collision_projectile_pea(allPlants.testPlant[i], zombies[j], sfx_volume);
				}

				if (allPlants.testPlant[i].row_number == zombiesF[j].row_number && zombiesF[j].health >= -1)
				{
					collision.collision_projectile_pea(allPlants.testPlant[i], zombiesF[j], sfx_volume);
				}

				/////////////////////////////////////////

				if (allPlants.cats[i].row_number == zombiesF[j].row_number && zombiesF[j].health >= -1)
				{
					collision.collision_projectile_cattail(allPlants.cats[i], zombiesF[j], sfx_volume);
				}

				if (allPlants.cats[i].row_number == zombies[j].row_number && zombies[j].health >= -1)
				{
					collision.collision_projectile_cattail(allPlants.cats[i], zombies[j], sfx_volume);
				}

				/////////////////////////////////////////

				if (allPlants.snowPlant[i].row_number == zombies[j].row_number && zombies[j].health >= -1)
				{
					collision.collision_projectile_snow(allPlants.snowPlant[i], zombies[j], sfx_volume);
				}

				if (allPlants.snowPlant[i].row_number == zombiesF[j].row_number && zombiesF[j].health >= -1)
				{
					collision.collision_projectile_snow(allPlants.snowPlant[i], zombiesF[j], sfx_volume);
				}


				/////////////////////////////////////////

				if (allPlants.repeater[i].row_number == zombies[j].row_number && zombies[j].health >= -1)
				{
					collision.collision_projectile_repeater(allPlants.repeater[i], zombies[j], sfx_volume);
				}

				if (allPlants.repeater[i].row_number == zombiesF[j].row_number && zombiesF[j].health >= -1)
				{
					collision.collision_projectile_repeater(allPlants.repeater[i], zombiesF[j], sfx_volume);
				}


				/////////////////////////////////////////

				if (allPlants.fumePlant[i].row_number == zombies[j].row_number && zombies[j].health >= -1)
				{
					collision.collision_projectile_fume(allPlants.fumePlant[i], zombies[j], sfx_volume);
				}

				if (allPlants.fumePlant[i].row_number == zombiesF[j].row_number && zombiesF[j].health >= -1)
				{
					collision.collision_projectile_fume(allPlants.fumePlant[i], zombiesF[j], sfx_volume);
				}


				/////////////////////////////////////////

				if (allPlants.lev_cherry.main_clock.getElapsedTime().asSeconds() > 0.7 && allPlants.lev_cherry.main_clock.getElapsedTime().asSeconds() < 1.7
					&& zombies[j].health >= -1)
				{
					collision.collision_cherry(allPlants.lev_cherry, zombies[j], sfx_volume);
				}

				if (allPlants.lev_cherry.main_clock.getElapsedTime().asSeconds() > 0.7 && allPlants.lev_cherry.main_clock.getElapsedTime().asSeconds() < 1.7
					&& zombiesF[j].health >= -1)
				{
					collision.collision_cherry(allPlants.lev_cherry, zombiesF[j], sfx_volume);
				}

				/////////////////////////////////////////


				if (allPlants.lev_blover.main_clock.getElapsedTime().asSeconds() >= 0.6 && allPlants.lev_blover.main_clock.getElapsedTime().asSeconds() <= 1.7
					&& zombiesF[j].health >= -1)
				{
					collision.collision_blover(allPlants.lev_blover, zombiesF[j], sfx_volume);
				}


			}

		}

		//////////////////////////////////// zombie collision plant

		for (int i = 0; i < 45; i += 1)
		{

			allPlants.testPlant[i].existence_check();
			allPlants.fumePlant[i].existence_check();
			allPlants.snowPlant[i].existence_check();
			allPlants.sunflowers[i].existence_check();
			allPlants.repeater[i].existence_check();
			allPlants.cats[i].existence_check();
			allPlants.wallnuts[i].existence_check();

			for (int j = 0; j < zombies_no; j += 1)

			{
				//check if contact is made
				if (
					allPlants.testPlant[i].row_number == zombies[j].row_number
					&& zombies[j].health > 0 && allPlants.testPlant[i].health >= 0
					&& (allPlants.testPlant[i].position_x + 40 >= zombies[j].position_x && allPlants.testPlant[i].position_x <= zombies[j].position_x)
					)
				{
					collision.collision_eating(allPlants.testPlant[i], zombies[j], sfx_volume);
				}

				else if (
					allPlants.testPlant[i].row_number == zombiesF[j].row_number
					&& zombiesF[j].health > 0 && allPlants.testPlant[i].health >= 0
					&& (allPlants.testPlant[i].position_x <= zombiesF[j].position_x && allPlants.testPlant[i].position_x + 35 > zombiesF[j].position_x)
					&& zombiesF[j].main_clock.getElapsedTime().asSeconds() > 1
					)
				{
					collision.collision_eating(allPlants.testPlant[i], zombiesF[j], sfx_volume);
				}


				//////////////////////////////////////


				else if (
					allPlants.sunflowers[i].row_number == zombiesF[j].row_number
					&& zombiesF[j].health > 0 && allPlants.sunflowers[i].health >= 0
					&& (allPlants.sunflowers[i].position_x <= zombiesF[j].position_x && allPlants.sunflowers[i].position_x + 35 > zombiesF[j].position_x)
					&& zombiesF[j].main_clock.getElapsedTime().asSeconds() > 1

					)
				{
					collision.collision_eating(allPlants.sunflowers[i], zombiesF[j], sfx_volume);
				}


				else if (
					allPlants.sunflowers[i].row_number == zombies[j].row_number
					&& zombies[j].health > 0 && allPlants.sunflowers[i].health >= 0
					&& (allPlants.sunflowers[i].position_x + 40 >= zombies[j].position_x && allPlants.sunflowers[i].position_x <= zombies[j].position_x)
					)
				{
					collision.collision_eating(allPlants.sunflowers[i], zombies[j], sfx_volume);
				}

				//////////////////////////////////////

				else if (
					allPlants.wallnuts[i].row_number == zombies[j].row_number
					&& zombies[j].health > 0 && allPlants.wallnuts[i].health >= 0
					&& (allPlants.wallnuts[i].position_x + 40 >= zombies[j].position_x && allPlants.wallnuts[i].position_x <= zombies[j].position_x)
					)
				{
					collision.collision_eating(allPlants.wallnuts[i], zombies[j], sfx_volume);
				}


				else if (
					allPlants.wallnuts[i].row_number == zombiesF[j].row_number
					&& zombiesF[j].health > 0 && allPlants.wallnuts[i].health >= 0
					&& (allPlants.wallnuts[i].position_x <= zombiesF[j].position_x && allPlants.wallnuts[i].position_x + 35 > zombiesF[j].position_x)
					&& zombiesF[j].main_clock.getElapsedTime().asSeconds() > 1

					)
				{
					collision.collision_eating(allPlants.wallnuts[i], zombiesF[j], sfx_volume);
				}


				//////////////////////////////////////

				else if (
					allPlants.repeater[i].row_number == zombies[j].row_number
					&& zombies[j].health > 0 && allPlants.repeater[i].health >= 0
					&& (allPlants.repeater[i].position_x + 40 >= zombies[j].position_x && allPlants.repeater[i].position_x <= zombies[j].position_x)
					)
				{
					collision.collision_eating(allPlants.repeater[i], zombies[j], sfx_volume);
				}

				else if (
					allPlants.repeater[i].row_number == zombiesF[j].row_number
					&& zombiesF[j].health > 0 && allPlants.repeater[i].health >= 0
					&& (allPlants.repeater[i].position_x <= zombiesF[j].position_x && allPlants.repeater[i].position_x + 35 > zombiesF[j].position_x)
					&& zombiesF[j].main_clock.getElapsedTime().asSeconds() > 1
					)
				{
					collision.collision_eating(allPlants.repeater[i], zombiesF[j], sfx_volume);
				}


				//////////////////////////////////////

				else if (
					allPlants.cats[i].row_number == zombies[j].row_number
					&& zombies[j].health > 0 && allPlants.cats[i].health >= 0
					&& (allPlants.cats[i].position_x + 40 >= zombies[j].position_x && allPlants.cats[i].position_x <= zombies[j].position_x)
					)
				{
					collision.collision_eating(allPlants.cats[i], zombies[j], sfx_volume);
				}


				else if (
					allPlants.cats[i].row_number == zombiesF[j].row_number
					&& zombiesF[j].health > 0 && allPlants.cats[i].health >= 0
					&& (allPlants.cats[i].position_x <= zombiesF[j].position_x && allPlants.cats[i].position_x + 35 > zombiesF[j].position_x)
					&& zombiesF[j].main_clock.getElapsedTime().asSeconds() > 1

					)
				{
					collision.collision_eating(allPlants.cats[i], zombiesF[j], sfx_volume);
				}


				//////////////////////////////////////

				else if (
					allPlants.snowPlant[i].row_number == zombies[j].row_number
					&& zombies[j].health > 0 && allPlants.snowPlant[i].health >= 0
					&& (allPlants.snowPlant[i].position_x + 40 >= zombies[j].position_x && allPlants.snowPlant[i].position_x <= zombies[j].position_x)
					)
				{
					collision.collision_eating(allPlants.snowPlant[i], zombies[j], sfx_volume);
				}

				else if (
					allPlants.snowPlant[i].row_number == zombiesF[j].row_number
					&& zombiesF[j].health > 0 && allPlants.snowPlant[i].health >= 0
					&& (allPlants.snowPlant[i].position_x <= zombiesF[j].position_x && allPlants.snowPlant[i].position_x + 35 > zombiesF[j].position_x)
					&& zombiesF[j].main_clock.getElapsedTime().asSeconds() > 1
					)
				{
					collision.collision_eating(allPlants.snowPlant[i], zombiesF[j], sfx_volume);
				}


				//////////////////////////////////////

				else if (
					allPlants.fumePlant[i].row_number == zombies[j].row_number
					&& zombies[j].health > 0 && allPlants.fumePlant[i].health >= 0
					&& (allPlants.fumePlant[i].position_x + 40 >= zombies[j].position_x && allPlants.fumePlant[i].position_x <= zombies[j].position_x)
					)
				{
					collision.collision_eating(allPlants.fumePlant[i], zombies[j], sfx_volume);
				}

				else if (
					allPlants.fumePlant[i].row_number == zombiesF[j].row_number
					&& zombiesF[j].health > 0 && allPlants.fumePlant[i].health >= 0
					&& (allPlants.fumePlant[i].position_x <= zombiesF[j].position_x && allPlants.fumePlant[i].position_x + 35 > zombiesF[j].position_x)
					&& zombiesF[j].main_clock.getElapsedTime().asSeconds() > 1

					)
				{
					collision.collision_eating(allPlants.fumePlant[i], zombiesF[j], sfx_volume);
				}



			}
		}

		////////////////////////////////// zombie and mower

		for (int i = 0; i < 5; i += 1)
		{
			for (int j = 0; j < zombies_no; j += 1)

			{
				if (mows[i].row_no == zombies[j].row_number && zombies[j].health > 0)
				{
					collision.collision_mower(mows[i], zombies[j]);
				}

				else if (mows[i].row_no == zombiesF[j].row_number && zombiesF[j].health > 0)
				{
					collision.collision_mower(mows[i], zombiesF[j]);
				}

			}
		}
	}

	void draw_plants(RenderWindow& window, const float& level_scale_x, const float& level_scale_y, const int& grid_block_size_x, const int& grid_block_size_y, const int& grid_start_point_x, const int& grid_start_point_y, char** Game_grid, int& sfx_volume, PLANTS& allPlants)
	{

		if (cherry_help)
		{
			allPlants.lev_cherry.main_clock.restart();
			allPlants.lev_cherry.exp = true;
		}

		if (blover_help)
		{
			allPlants.lev_blover.main_clock.restart();
			allPlants.lev_blover.exp = true;
		}

		if (Mouse::isButtonPressed(Mouse::Right))
		{
			selected_identifier = 'Z';
		}

		/////////////////////////////////////// seeting plants according to grid
		int snow_count = 0;
		int fume_count = 0;
		int cats_count = 0;
		int peashooter_count = 0;
		int sunflower_count = 0;
		int repeater_count = 0;
		int wall_count = 0;

		for (int i = 0; i < 5; i += 1)
		{
			for (int j = 0; j < 9; j += 1)
			{

				if (Game_grid[i][j] == 'P')
				{
					float x = level_scale_x * grid_block_size_x * j + grid_start_point_x;
					float y = level_scale_y * grid_block_size_y * i + grid_start_point_y + 30;

					allPlants.testPlant[peashooter_count].position_set(x, y);
					allPlants.testPlant[peashooter_count].draw_peashooter(window, i, sfx_volume);
				}

				else if (Game_grid[i][j] == 'B')
				{
					cherry_help = false;

					float x = level_scale_x * grid_block_size_x * j + grid_start_point_x;
					float y = level_scale_y * grid_block_size_y * i + grid_start_point_y + 30;

					allPlants.lev_cherry.position_set(x, y);
					allPlants.lev_cherry.draw_peashooter(window, i, sfx_volume);

					if (allPlants.lev_cherry.main_clock.getElapsedTime().asSeconds() > 1.7)
					{
						cherry_help = true;
						Game_grid[i][j] = 'Z';
						allPlants.lev_cherry.animation_cycles = 0;
					}
				}

				else if (Game_grid[i][j] == 'V')
				{
					blover_help = false;

					float x = level_scale_x * grid_block_size_x * j + grid_start_point_x;
					float y = level_scale_y * grid_block_size_y * i + grid_start_point_y + 30;

					allPlants.lev_blover.position_set(x, y);
					allPlants.lev_blover.draw_peashooter(window, i, sfx_volume);

					if (allPlants.lev_blover.main_clock.getElapsedTime().asSeconds() > 1.7)
					{
						blover_help = true;
						Game_grid[i][j] = 'Z';
						allPlants.lev_blover.animation_cycles = 0;
					}
				}


				else if (Game_grid[i][j] == 'R')
				{
					float x = level_scale_x * grid_block_size_x * j + grid_start_point_x;
					float y = level_scale_y * grid_block_size_y * i + grid_start_point_y + 30;

					allPlants.repeater[repeater_count].position_set(x, y);
					allPlants.repeater[repeater_count].draw_peashooter2(window, i, sfx_volume);
				}

				else if (Game_grid[i][j] == 'F')
				{
					float x = level_scale_x * grid_block_size_x * j + grid_start_point_x;
					float y = level_scale_y * grid_block_size_y * i + grid_start_point_y + 30;

					allPlants.fumePlant[fume_count].position_set(x, y);
					allPlants.fumePlant[fume_count].draw_peashooter(window, i, sfx_volume);
				}


				else if (Game_grid[i][j] == 'W')
				{
					float x = level_scale_x * grid_block_size_x * j + grid_start_point_x;
					float y = level_scale_y * grid_block_size_y * i + grid_start_point_y + 30;

					allPlants.wallnuts[wall_count].position_set(x, y);
					allPlants.wallnuts[wall_count].draw_wall(window, i, sfx_volume);
				}

				else if (Game_grid[i][j] == 'N')
				{
					float x = level_scale_x * grid_block_size_x * j + grid_start_point_x;
					float y = level_scale_y * grid_block_size_y * i + grid_start_point_y + 30;

					allPlants.snowPlant[snow_count].position_set(x, y);
					allPlants.snowPlant[snow_count].draw_peashooter(window, i, sfx_volume);
				}


				else if (Game_grid[i][j] == 'T')
				{
					float x = level_scale_x * grid_block_size_x * j + grid_start_point_x;
					float y = level_scale_y * grid_block_size_y * i + grid_start_point_y + 30;

					allPlants.cats[cats_count].position_set(x, y);
					allPlants.cats[cats_count].draw_peashooter(window, i, sfx_volume);
				}



				else if (Game_grid[i][j] == 'S')
				{
					float x = level_scale_x * grid_block_size_x * j + grid_start_point_x;
					float y = level_scale_y * grid_block_size_y * i + grid_start_point_y + 30;

					allPlants.sunflowers[sunflower_count].position_set(x, y);
					allPlants.sunflowers[sunflower_count].draw_sun_Flower(window, i, sfx_volume, sun_count);
				}

				fume_count += 1;
				cats_count += 1;
				snow_count += 1;
				repeater_count += 1;
				sunflower_count += 1;
				peashooter_count += 1;
				wall_count += 1;
			}
		}
		int factor = 0;

		if (list_of_packs[0])
		{
			factor += 1;
			allPlants.pea_packet.Y = 120 + 120 * factor;
			allPlants.pea_packet.pea_packet_functionality(window, selected_identifier, sun_count, packet_sfx_help, packSFX, sfx_volume);
		}

		if (list_of_packs[1])
		{
			factor += 1;
			allPlants.sun_pack.Y = 120 + 120 * factor;
			allPlants.sun_pack.sun_packet_functionality(window, selected_identifier, sun_count, packet_sfx_help, packSFX, sfx_volume);
		}


		if (list_of_packs[2])
		{
			factor += 1;
			allPlants.pea2_packet.Y = 120 + 120 * factor;
			allPlants.pea2_packet.pea_packet_functionality(window, selected_identifier, sun_count, packet_sfx_help, packSFX, sfx_volume);
		}

		if (list_of_packs[3])
		{
			factor += 1;
			allPlants.cat_pack.Y = 120 + 120 * factor;
			allPlants.cat_pack.cab_packet_functionality(window, selected_identifier, sun_count, packet_sfx_help, packSFX, sfx_volume);
		}

		if (list_of_packs[4])
		{
			factor += 1;
			allPlants.wall_pack.Y = 120 + 120 * factor;
			allPlants.wall_pack.cab_packet_functionality(window, selected_identifier, sun_count, packet_sfx_help, packSFX, sfx_volume);
		}

		if (list_of_packs[5])
		{
			factor += 1;
			allPlants.snow_packet.Y = 120 + 120 * factor;
			allPlants.snow_packet.pea_packet_functionality(window, selected_identifier, sun_count, packet_sfx_help, packSFX, sfx_volume);
		}

		if (list_of_packs[6])
		{
			factor += 1;
			allPlants.fume_pack.Y = 120 + 120 * factor;
			allPlants.fume_pack.pea_packet_functionality(window, selected_identifier, sun_count, packet_sfx_help, packSFX, sfx_volume);
		}

		if (list_of_packs[7])
		{
			factor += 1;
			allPlants.blover_pack.Y = 120 + 120 * factor;
			allPlants.blover_pack.cab_packet_functionality(window, selected_identifier, sun_count, packet_sfx_help, packSFX, sfx_volume);
		}

		if (list_of_packs[8])
		{
			factor += 1;
			allPlants.cherry_pack.Y = 120 + 120 * factor;
			allPlants.cherry_pack.pea_packet_functionality(window, selected_identifier, sun_count, packet_sfx_help, packSFX, sfx_volume);
		}

		if (selected_identifier == 'P')sun_needed = 100;
		else if (selected_identifier == 'R')sun_needed = 200;
		else if (selected_identifier == 'S')sun_needed = 50;
		else if (selected_identifier == 'T')sun_needed = 225;
		else if (selected_identifier == 'W')sun_needed = 50;
		else if (selected_identifier == 'N')sun_needed = 175;
		else if (selected_identifier == 'F')sun_needed = 75;
		else if (selected_identifier == 'B')sun_needed = 150;
		else if (selected_identifier == 'V')sun_needed = 50;
	}

	void placement(RenderWindow& window, const int& grid_start_point_x, const int& grid_block_size_x, const float& level_scale_x, const int& grid_start_point_y, const int& grid_block_size_y, const float& level_scale_y, char** Game_grid, int& sfx_volume, PLANTS& allPlants)
	{
		if (lev_roster.LETS_GOOOO)
		{
			int count = 0;
			if (Mouse::isButtonPressed(Mouse::Left) && selected_identifier != 'Z')
			{
				for (int i = 0; i < 5; i += 1)
				{
					for (int j = 0; j < 9; j += 1)
					{

						if (
							(Game_grid[i][j] == 'P' && allPlants.testPlant[count].health <= 0) ||
							(Game_grid[i][j] == 'S' && allPlants.sunflowers[count].health <= 0) ||
							(Game_grid[i][j] == 'W' && allPlants.wallnuts[count].health <= 0) ||
							(Game_grid[i][j] == 'F' && allPlants.fumePlant[count].health <= 0) ||
							(Game_grid[i][j] == 'N' && allPlants.snowPlant[count].health <= 0) ||
							(Game_grid[i][j] == 'R' && allPlants.repeater[count].health <= 0) ||
							(Game_grid[i][j] == 'T' && allPlants.cats[count].health <= 0)
							)
							Game_grid[i][j] = 'Z';


						if (
							window.mapPixelToCoords(Mouse::getPosition(window)).x > grid_start_point_x + grid_block_size_x * level_scale_x * (j) && window.mapPixelToCoords(Mouse::getPosition(window)).x < grid_start_point_x + grid_block_size_x * level_scale_x * (j + 1) &&
							window.mapPixelToCoords(Mouse::getPosition(window)).y > 30 + grid_start_point_y + grid_block_size_y * level_scale_y * (i) && window.mapPixelToCoords(Mouse::getPosition(window)).y < 30 + grid_start_point_y + grid_block_size_y * level_scale_y * (i + 1) &&
							Game_grid[i][j] == 'Z' && sun_count >= sun_needed
							)
						{

							//////////////// plant particulars
							if (selected_identifier == 'P')
							{
								allPlants.testPlant[count].revive(5);
								allPlants.pea_packet.recharge_clock_pea.restart();
								allPlants.pea_packet.isSelected = false;
							}


							else if (selected_identifier == 'S')
							{
								allPlants.sunflowers[count].revive(5);
								allPlants.sun_pack.recharge_clock.restart();
								allPlants.sun_pack.isSelected = false;
							}

							else if (selected_identifier == 'B')
							{
								allPlants.cherry_pack.recharge_clock_pea.restart();
								allPlants.cherry_pack.isSelected = false;
							}

							else if (selected_identifier == 'V')
							{
								allPlants.blover_pack.recharge_clock_wall.restart();
								allPlants.blover_pack.isSelected = false;
							}


							else if (selected_identifier == 'W')
							{
								allPlants.wallnuts[count].revive(30);
								allPlants.wall_pack.recharge_clock_wall.restart();
								allPlants.wall_pack.isSelected = false;
							}


							else if (selected_identifier == 'R')
							{
								allPlants.repeater[count].revive(7);
								allPlants.pea2_packet.recharge_clock_pea.restart();
								allPlants.pea2_packet.isSelected = false;
							}

							else if (selected_identifier == 'T')
							{
								allPlants.cats[count].revive(4);
								allPlants.cat_pack.recharge_clock_cab.restart();
								allPlants.cat_pack.isSelected = false;
							}

							else if (selected_identifier == 'N')
							{
								allPlants.snowPlant[count].revive(4);
								allPlants.snow_packet.recharge_clock_pea.restart();
								allPlants.snow_packet.isSelected = false;
							}

							else if (selected_identifier == 'F')
							{
								allPlants.fumePlant[count].revive(4);
								allPlants.fume_pack.recharge_clock_pea.restart();
								allPlants.fume_pack.isSelected = false;
							}


							////////////////////

							sun_count -= sun_needed;
							Game_grid[i][j] = selected_identifier;
							selected_identifier = 'Z';

							placeSFX.setVolume(sfx_volume);

							placeSFX.play();
							packet_sfx_help = true;
						}
						count += 1;
					}
				}

			}

		}
	}

	~Day()
	{
		delete[] list_of_packs;
	}

};

class Night
{
	Texture DayTexture;
	Wave waves;
	hearts lev_hearts;

	Roster lev_roster;

	GameOver ded;

	Collision_detecting collision;
	Mower mows[5];

	//	PLANTS allPlants;

	int score = 0;
	int lastSunCount = 5000;
	bool clearBonusAwarded = false;

	BasicZombie zombies[6];
	int zombies_no = 6;

	FlyingZombie zombiesFly[6];

	FootballZombie zombiesF[6];

	static const int dancing_no = 2;
	LeadDancer dancingZombies[dancing_no];

	Sprite BG_sprite;
	Clock clock;
	Clock sun_clock;

	//in_game_currency
	int sun_count = 5000;
	Text sun_count_text;
	Texture text_box_texture;
	Sprite text_box_sprite;
	char selected_identifier = 'Z';

	Sun level_sun;

	Ghost_block gb;
	Shovel sh;

	//////////////////////////////////////////////////////////

	bool won = true;

	bool fast_exit = false;
	bool packet_sfx_help = true;
	int sun_needed = 0;

	bool cherry_help = true;
	bool blover_help = true;
	bool heartBool[2];

	const float level_scale_x = 1.85;
	const float level_scale_y = 1.7;
	Font general_font;

public:

	SoundBuffer placeBuff;
	Sound placeSFX;

	SoundBuffer packBuff;
	Sound packSFX;

	bool* list_of_packs;

	Night()
	{
		DayTexture.loadFromFile("assets/backgrounds/level2.png");

		heartBool[0] = true;
		heartBool[1] = true;

		list_of_packs = new bool[9] {0};

		BG_sprite.setTexture(DayTexture);
		BG_sprite.setPosition(0, 30);
		BG_sprite.setScale(level_scale_x, level_scale_y);

		/////////////////////////////////////////


		placeBuff.loadFromFile("assets/Sounds/planted.ogg");
		placeSFX.setBuffer(placeBuff);

		packBuff.loadFromFile("assets/Sounds/packet.ogg");
		packSFX.setBuffer(packBuff);

	}

	Clock& getClock()
	{
		return clock;
	}

	bool isStarted() const
	{
		return lev_roster.LETS_GOOOO;
	}

	bool isWon() const
	{
		return !won;
	}

	void updateScore(int& sessionScore)
	{
		if (sun_count > lastSunCount)
			sessionScore += (sun_count - lastSunCount);
		lastSunCount = sun_count;

		for (int i = 0; i < zombies_no; ++i)
		{
			if (zombies[i].health <= 0 && !zombies[i].scoreAwarded)
			{
				zombies[i].scoreAwarded = true;
				sessionScore += 100;
			}
			if (zombiesF[i].health <= 0 && !zombiesF[i].scoreAwarded)
			{
				zombiesF[i].scoreAwarded = true;
				sessionScore += 200;
			}
			if (zombiesFly[i].health <= 0 && !zombiesFly[i].scoreAwarded)
			{
				zombiesFly[i].scoreAwarded = true;
				sessionScore += 150;
			}
		}
		for (int d = 0; d < dancing_no; ++d)
		{
			if (dancingZombies[d].health <= 0 && !dancingZombies[d].scoreAwarded)
			{
				dancingZombies[d].scoreAwarded = true;
				sessionScore += 250;
			}
			for (int b = 0; b < 4; ++b)
			{
				if (dancingZombies[d].backupActive[b] && dancingZombies[d].backup_zombie[b].health <= 0 && !dancingZombies[d].backup_zombie[b].scoreAwarded)
				{
					dancingZombies[d].backup_zombie[b].scoreAwarded = true;
					sessionScore += 100;
				}
			}
		}

		if (!won && !clearBonusAwarded)
		{
			clearBonusAwarded = true;
			sessionScore += 750;
		}

		score = sessionScore;
	}

	void draw_level(RenderWindow& window, const int& grid_start_point_x, const int& grid_start_point_y, const int& grid_block_size_x, const int& grid_block_size_y, const float& level_scale_x, const float& level_scale_y, char** Game_grid, int& sfx_volume, PLANTS& allPlants, int& level_screens)
	{

		/////////////////////////////// background

		window.draw(BG_sprite);
		lev_hearts.draw(window, heartBool);

		if (!lev_roster.LETS_GOOOO)
		{
			sun_clock.restart();
			clock.restart();
			window.draw(BG_sprite);
			lev_roster.draw_Roster(window, list_of_packs, sfx_volume, packSFX, packet_sfx_help);
		}

		if (lev_roster.LETS_GOOOO)
		{

			sh.draw_shovel(window, Game_grid, selected_identifier, grid_block_size_x, grid_start_point_x, level_scale_x, grid_block_size_y, grid_start_point_y, level_scale_y, sfx_volume, allPlants);
			gb.draw_ghost_block(window, selected_identifier, grid_block_size_x, grid_start_point_x, level_scale_x, grid_block_size_y, grid_start_point_y, level_scale_y, 'Z');

			////////////////////////
			level_sun.write_sun(window, sun_count);

			////////////////////////////////////	zombie spawn and collision calling, time ascending


			if (clock.getElapsedTime().asSeconds() > 45)
				zombiesFly[0].draw_zombie_basic(window, 4, sfx_volume);


			if (clock.getElapsedTime().asSeconds() > 50)
				zombiesFly[1].draw_zombie_basic(window, 2, sfx_volume);


			if (clock.getElapsedTime().asSeconds() > 55)
				zombiesFly[2].draw_zombie_basic(window, 3, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 60)
				zombiesF[0].draw_zombie_basic(window, 0, sfx_volume);
			else zombiesF[0].main_clock.restart();


			if (clock.getElapsedTime().asSeconds() > 65)
				zombiesF[1].draw_zombie_basic(window, 1, sfx_volume);
			else zombiesF[1].main_clock.restart();


			if (clock.getElapsedTime().asSeconds() > 100)
				zombiesF[2].draw_zombie_basic(window, 3, sfx_volume);
			else zombiesF[2].main_clock.restart();

			if (clock.getElapsedTime().asSeconds() > 110)
				zombiesF[4].draw_zombie_basic(window, 0, sfx_volume);
			else zombiesF[4].main_clock.restart();


			if (clock.getElapsedTime().asSeconds() > 120)
				zombiesF[5].draw_zombie_basic(window, 2, sfx_volume);
			else zombiesF[5].main_clock.restart();


			if (clock.getElapsedTime().asSeconds() > 130)
				zombiesF[3].draw_zombie_basic(window, 1, sfx_volume);
			else zombiesF[3].main_clock.restart();



			if (clock.getElapsedTime().asSeconds() > 10)
				zombiesFly[3].draw_zombie_basic(window, 0, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 20)
				zombiesFly[4].draw_zombie_basic(window, 2, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 25)
				zombiesFly[5].draw_zombie_basic(window, 1, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 30)
				zombies[0].draw_zombie_basic(window, 4, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 35)
				zombies[1].draw_zombie_basic(window, 3, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 55)
				zombies[2].draw_zombie_basic(window, 0, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 75)
				zombies[3].draw_zombie_basic(window, 1, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 80)
				zombies[4].draw_zombie_basic(window, 2, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 90)
				zombies[5].draw_zombie_basic(window, 4, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 40)
				dancingZombies[0].draw_zombie(window, 1, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 85)
				dancingZombies[1].draw_zombie(window, 3, sfx_volume);

			///////////////// mowers

			mows[0].draw_mower(window, 0, sfx_volume);
			mows[1].draw_mower(window, 1, sfx_volume);
			mows[2].draw_mower(window, 2, sfx_volume);
			mows[3].draw_mower(window, 3, sfx_volume);
			mows[4].draw_mower(window, 4, sfx_volume);


			if (
				(zombiesF[5].health <= 0 && zombiesF[4].health <= 0 && zombiesF[3].health <= 0) &&
				(zombies[5].health <= 0 && zombies[4].health <= 0 && zombies[3].health <= 0) &&
				(zombiesFly[5].health <= 0 && zombiesFly[4].health <= 0 && zombiesFly[3].health <= 0) &&
				(dancingZombies[0].allEliminated() && dancingZombies[1].allEliminated())
				)
			{

				if (won)
				{
					won = false;
					clock.restart();
				}

				waves.win_func(sfx_volume);
				if (clock.getElapsedTime().asSeconds() >= 5)
				{
					level_screens = 3;
					ofstream output("savegame.dat");

					int count = 0;
					for (int i = 0; i < 5; i += 1)
					{
						for (int j = 0; j < 9; j += 1)
						{
							output << Game_grid[i][j];

							allPlants.cats[count].end_peaShooter();
							allPlants.fumePlant[count].end_peaShooter();
							allPlants.testPlant[count].end_peaShooter();
							allPlants.snowPlant[count].end_peaShooter();
							allPlants.repeater[count].end_peaShooter2();
							allPlants.sunflowers[count].end_sunflower();
							allPlants.wallnuts[count].end_wallnut();

							Game_grid[i][j] = 'Z';
							count += 1;
						}
					}
					output << to_string(3) << ' ' << score;
				}
			}

			if (!heartBool[0] && !heartBool[1])
			{
				int count = 0;
				for (int i = 0; i < 5; i += 1)
				{
					for (int j = 0; j < 9; j += 1)
					{
						allPlants.cats[count].end_peaShooter();
						allPlants.fumePlant[count].end_peaShooter();
						allPlants.testPlant[count].end_peaShooter();
						allPlants.snowPlant[count].end_peaShooter();
						allPlants.repeater[count].end_peaShooter2();
						allPlants.sunflowers[count].end_sunflower();
						allPlants.wallnuts[count].end_wallnut();

						Game_grid[i][j] = 'Z';
						count += 1;
					}
				}

				ded.Over_display(window, level_screens);
			}

			waves.zombie_waves(window, clock, sfx_volume);
		}

	}

	void level_collision_function(int& sfx_volume, PLANTS& allPlants)
	{
		for (int i = 0; i < 45; i += 1)
		{
			allPlants.testPlant[i].zombie_present = false;
			allPlants.snowPlant[i].zombie_present = false;
			allPlants.repeater[i].zombie_present = false;
			allPlants.fumePlant[i].zombie_present = false;
			allPlants.cats[i].zombie_present = false;
		}

		////////////////////////////////////zombie collision projectile	

		for (int i = 0; i < 45; i += 1)
		{
			for (int j = 0; j < zombies_no; j += 1)
			{
				collision.death_check(zombies[j], heartBool);
				collision.death_check(zombiesF[j], heartBool);
				collision.death_check(zombiesFly[j], heartBool);

				//every plant aginst every zombie

				if (allPlants.testPlant[i].row_number == zombies[j].row_number && zombies[j].health >= -1)
				{
					collision.collision_projectile_pea(allPlants.testPlant[i], zombies[j], sfx_volume);
				}

				if (allPlants.testPlant[i].row_number == zombiesF[j].row_number && zombiesF[j].health >= -1)
				{
					collision.collision_projectile_pea(allPlants.testPlant[i], zombiesF[j], sfx_volume);
				}

				/////////////////////////////////////////

				if (allPlants.cats[i].row_number == zombiesF[j].row_number && zombiesF[j].health >= -1)
				{
					collision.collision_projectile_cattail(allPlants.cats[i], zombiesF[j], sfx_volume);
				}

				if (allPlants.cats[i].row_number == zombies[j].row_number && zombies[j].health >= -1)
				{
					collision.collision_projectile_cattail(allPlants.cats[i], zombies[j], sfx_volume);
				}

				/////////////////////////////////////////

				if (allPlants.snowPlant[i].row_number == zombies[j].row_number && zombies[j].health >= -1)
				{
					collision.collision_projectile_snow(allPlants.snowPlant[i], zombies[j], sfx_volume);
				}

				if (allPlants.snowPlant[i].row_number == zombiesF[j].row_number && zombiesF[j].health >= -1)
				{
					collision.collision_projectile_snow(allPlants.snowPlant[i], zombiesF[j], sfx_volume);
				}


				/////////////////////////////////////////

				if (allPlants.repeater[i].row_number == zombies[j].row_number && zombies[j].health >= -1)
				{
					collision.collision_projectile_repeater(allPlants.repeater[i], zombies[j], sfx_volume);
				}

				if (allPlants.repeater[i].row_number == zombiesF[j].row_number && zombiesF[j].health >= -1)
				{
					collision.collision_projectile_repeater(allPlants.repeater[i], zombiesF[j], sfx_volume);
				}


				/////////////////////////////////////////

				if (allPlants.fumePlant[i].row_number == zombies[j].row_number && zombies[j].health >= -1)
				{
					collision.collision_projectile_fume(allPlants.fumePlant[i], zombies[j], sfx_volume);
				}

				if (allPlants.fumePlant[i].row_number == zombiesF[j].row_number && zombiesF[j].health >= -1)
				{
					collision.collision_projectile_fume(allPlants.fumePlant[i], zombiesF[j], sfx_volume);
				}


				/////////////////////////////////////////

				if (allPlants.lev_cherry.main_clock.getElapsedTime().asSeconds() > 0.7 && allPlants.lev_cherry.main_clock.getElapsedTime().asSeconds() < 1.7
					&& zombies[j].health >= -1)
				{
					collision.collision_cherry(allPlants.lev_cherry, zombies[j], sfx_volume);
				}

				if (allPlants.lev_cherry.main_clock.getElapsedTime().asSeconds() > 0.7 && allPlants.lev_cherry.main_clock.getElapsedTime().asSeconds() < 1.7
					&& zombiesF[j].health >= -1)
				{
					collision.collision_cherry(allPlants.lev_cherry, zombiesF[j], sfx_volume);
				}

				if (allPlants.lev_cherry.main_clock.getElapsedTime().asSeconds() > 0.7 && allPlants.lev_cherry.main_clock.getElapsedTime().asSeconds() < 1.7
					&& zombiesFly[j].health >= -1)
				{
					collision.collision_cherry(allPlants.lev_cherry, zombiesFly[j], sfx_volume);
				}

				/////////////////////////////////////////


				if (allPlants.lev_blover.main_clock.getElapsedTime().asSeconds() >= 0.6 && allPlants.lev_blover.main_clock.getElapsedTime().asSeconds() <= 1.7
					&& zombiesF[j].health >= -1)
				{
					collision.collision_blover(allPlants.lev_blover, zombiesF[j], sfx_volume);
				}

				if (allPlants.lev_blover.main_clock.getElapsedTime().asSeconds() >= 0.6 && allPlants.lev_blover.main_clock.getElapsedTime().asSeconds() <= 1.7
					&& zombiesFly[j].health >= -1)
				{
					collision.collision_blover(allPlants.lev_blover, zombiesFly[j], sfx_volume);
				}


			}

		}

		//////////////////////////////////// zombie collision plant

		for (int i = 0; i < 45; i += 1)
		{

			allPlants.testPlant[i].existence_check();
			allPlants.fumePlant[i].existence_check();
			allPlants.snowPlant[i].existence_check();
			allPlants.sunflowers[i].existence_check();
			allPlants.repeater[i].existence_check();
			allPlants.cats[i].existence_check();
			allPlants.wallnuts[i].existence_check();

			for (int j = 0; j < zombies_no; j += 1)

			{
				//check if contact is made
				if (
					allPlants.testPlant[i].row_number == zombies[j].row_number
					&& zombies[j].health > 0 && allPlants.testPlant[i].health >= 0
					&& (allPlants.testPlant[i].position_x + 40 >= zombies[j].position_x && allPlants.testPlant[i].position_x <= zombies[j].position_x)
					)
				{
					collision.collision_eating(allPlants.testPlant[i], zombies[j], sfx_volume);
				}

				else if (
					allPlants.testPlant[i].row_number == zombiesF[j].row_number
					&& zombiesF[j].health > 0 && allPlants.testPlant[i].health >= 0
					&& (allPlants.testPlant[i].position_x <= zombiesF[j].position_x && allPlants.testPlant[i].position_x + 35 > zombiesF[j].position_x)
					&& zombiesF[j].main_clock.getElapsedTime().asSeconds() > 1
					)
				{
					collision.collision_eating(allPlants.testPlant[i], zombiesF[j], sfx_volume);
				}


				//////////////////////////////////////


				else if (
					allPlants.sunflowers[i].row_number == zombiesF[j].row_number
					&& zombiesF[j].health > 0 && allPlants.sunflowers[i].health >= 0
					&& (allPlants.sunflowers[i].position_x <= zombiesF[j].position_x && allPlants.sunflowers[i].position_x + 35 > zombiesF[j].position_x)
					&& zombiesF[j].main_clock.getElapsedTime().asSeconds() > 1

					)
				{
					collision.collision_eating(allPlants.sunflowers[i], zombiesF[j], sfx_volume);
				}


				else if (
					allPlants.sunflowers[i].row_number == zombies[j].row_number
					&& zombies[j].health > 0 && allPlants.sunflowers[i].health >= 0
					&& (allPlants.sunflowers[i].position_x + 40 >= zombies[j].position_x && allPlants.sunflowers[i].position_x <= zombies[j].position_x)
					)
				{
					collision.collision_eating(allPlants.sunflowers[i], zombies[j], sfx_volume);
				}

				//////////////////////////////////////

				else if (
					allPlants.wallnuts[i].row_number == zombies[j].row_number
					&& zombies[j].health > 0 && allPlants.wallnuts[i].health >= 0
					&& (allPlants.wallnuts[i].position_x + 40 >= zombies[j].position_x && allPlants.wallnuts[i].position_x <= zombies[j].position_x)
					)
				{
					collision.collision_eating(allPlants.wallnuts[i], zombies[j], sfx_volume);
				}


				else if (
					allPlants.wallnuts[i].row_number == zombiesF[j].row_number
					&& zombiesF[j].health > 0 && allPlants.wallnuts[i].health >= 0
					&& (allPlants.wallnuts[i].position_x <= zombiesF[j].position_x && allPlants.wallnuts[i].position_x + 35 > zombiesF[j].position_x)
					&& zombiesF[j].main_clock.getElapsedTime().asSeconds() > 1

					)
				{
					collision.collision_eating(allPlants.wallnuts[i], zombiesF[j], sfx_volume);
				}


				//////////////////////////////////////

				else if (
					allPlants.repeater[i].row_number == zombies[j].row_number
					&& zombies[j].health > 0 && allPlants.repeater[i].health >= 0
					&& (allPlants.repeater[i].position_x + 40 >= zombies[j].position_x && allPlants.repeater[i].position_x <= zombies[j].position_x)
					)
				{
					collision.collision_eating(allPlants.repeater[i], zombies[j], sfx_volume);
				}

				else if (
					allPlants.repeater[i].row_number == zombiesF[j].row_number
					&& zombiesF[j].health > 0 && allPlants.repeater[i].health >= 0
					&& (allPlants.repeater[i].position_x <= zombiesF[j].position_x && allPlants.repeater[i].position_x + 35 > zombiesF[j].position_x)
					&& zombiesF[j].main_clock.getElapsedTime().asSeconds() > 1
					)
				{
					collision.collision_eating(allPlants.repeater[i], zombiesF[j], sfx_volume);
				}


				//////////////////////////////////////

				else if (
					allPlants.cats[i].row_number == zombies[j].row_number
					&& zombies[j].health > 0 && allPlants.cats[i].health >= 0
					&& (allPlants.cats[i].position_x + 40 >= zombies[j].position_x && allPlants.cats[i].position_x <= zombies[j].position_x)
					)
				{
					collision.collision_eating(allPlants.cats[i], zombies[j], sfx_volume);
				}


				else if (
					allPlants.cats[i].row_number == zombiesF[j].row_number
					&& zombiesF[j].health > 0 && allPlants.cats[i].health >= 0
					&& (allPlants.cats[i].position_x <= zombiesF[j].position_x && allPlants.cats[i].position_x + 35 > zombiesF[j].position_x)
					&& zombiesF[j].main_clock.getElapsedTime().asSeconds() > 1

					)
				{
					collision.collision_eating(allPlants.cats[i], zombiesF[j], sfx_volume);
				}


				//////////////////////////////////////

				else if (
					allPlants.snowPlant[i].row_number == zombies[j].row_number
					&& zombies[j].health > 0 && allPlants.snowPlant[i].health >= 0
					&& (allPlants.snowPlant[i].position_x + 40 >= zombies[j].position_x && allPlants.snowPlant[i].position_x <= zombies[j].position_x)
					)
				{
					collision.collision_eating(allPlants.snowPlant[i], zombies[j], sfx_volume);
				}

				else if (
					allPlants.snowPlant[i].row_number == zombiesF[j].row_number
					&& zombiesF[j].health > 0 && allPlants.snowPlant[i].health >= 0
					&& (allPlants.snowPlant[i].position_x <= zombiesF[j].position_x && allPlants.snowPlant[i].position_x + 35 > zombiesF[j].position_x)
					&& zombiesF[j].main_clock.getElapsedTime().asSeconds() > 1
					)
				{
					collision.collision_eating(allPlants.snowPlant[i], zombiesF[j], sfx_volume);
				}


				//////////////////////////////////////

				else if (
					allPlants.fumePlant[i].row_number == zombies[j].row_number
					&& zombies[j].health > 0 && allPlants.fumePlant[i].health >= 0
					&& (allPlants.fumePlant[i].position_x + 40 >= zombies[j].position_x && allPlants.fumePlant[i].position_x <= zombies[j].position_x)
					)
				{
					collision.collision_eating(allPlants.fumePlant[i], zombies[j], sfx_volume);
				}

				else if (
					allPlants.fumePlant[i].row_number == zombiesF[j].row_number
					&& zombiesF[j].health > 0 && allPlants.fumePlant[i].health >= 0
					&& (allPlants.fumePlant[i].position_x <= zombiesF[j].position_x && allPlants.fumePlant[i].position_x + 35 > zombiesF[j].position_x)
					&& zombiesF[j].main_clock.getElapsedTime().asSeconds() > 1

					)
				{
					collision.collision_eating(allPlants.fumePlant[i], zombiesF[j], sfx_volume);
				}



			}
		}

		////////////////////////////////// zombie and mower

		for (int i = 0; i < 5; i += 1)
		{
			for (int j = 0; j < zombies_no; j += 1)

			{
				if (mows[i].row_no == zombies[j].row_number && zombies[j].health > 0)
				{
					collision.collision_mower(mows[i], zombies[j]);
				}

				else if (mows[i].row_no == zombiesF[j].row_number && zombiesF[j].health > 0)
				{
					collision.collision_mower(mows[i], zombiesF[j]);
				}

				else if (mows[i].row_no == zombiesFly[j].row_number && zombiesFly[j].health > 0)
				{
					collision.collision_mower(mows[i], zombiesFly[j]);
				}

			}
		}

		// Dancing zombies & their backup dancers
		for (int d = 0; d < dancing_no; d += 1)
		{
			collideDancerUnit(dancingZombies[d], sfx_volume, allPlants);
			for (int b = 0; b < 4; b += 1)
			{
				if (dancingZombies[d].backupActive[b])
					collideDancerUnit(dancingZombies[d].backup_zombie[b], sfx_volume, allPlants);
			}
		}
	}

	template <class Z>
	void collideDancerUnit(Z& zombie, int& sfx_volume, PLANTS& allPlants)
	{
		collision.death_check(zombie, heartBool);
		for (int i = 0; i < 45; i += 1)
		{
			if (zombie.health >= -1)
			{
				if (allPlants.testPlant[i].row_number == zombie.row_number)
					collision.collision_projectile_pea(allPlants.testPlant[i], zombie, sfx_volume);
				if (allPlants.cats[i].row_number == zombie.row_number)
					collision.collision_projectile_cattail(allPlants.cats[i], zombie, sfx_volume);
				if (allPlants.snowPlant[i].row_number == zombie.row_number)
					collision.collision_projectile_snow(allPlants.snowPlant[i], zombie, sfx_volume);
				if (allPlants.repeater[i].row_number == zombie.row_number)
					collision.collision_projectile_repeater(allPlants.repeater[i], zombie, sfx_volume);
				if (allPlants.fumePlant[i].row_number == zombie.row_number)
					collision.collision_projectile_fume(allPlants.fumePlant[i], zombie, sfx_volume);
				if (allPlants.lev_cherry.main_clock.getElapsedTime().asSeconds() > 0.7 && allPlants.lev_cherry.main_clock.getElapsedTime().asSeconds() < 1.7)
					collision.collision_cherry(allPlants.lev_cherry, zombie, sfx_volume);
			}

			if (zombie.health > 0)
			{
				if (allPlants.testPlant[i].row_number == zombie.row_number && allPlants.testPlant[i].health >= 0 && allPlants.testPlant[i].position_x + 40 >= zombie.position_x && allPlants.testPlant[i].position_x <= zombie.position_x)
					collision.collision_eating(allPlants.testPlant[i], zombie, sfx_volume);
				else if (allPlants.sunflowers[i].row_number == zombie.row_number && allPlants.sunflowers[i].health >= 0 && allPlants.sunflowers[i].position_x + 40 >= zombie.position_x && allPlants.sunflowers[i].position_x <= zombie.position_x)
					collision.collision_eating(allPlants.sunflowers[i], zombie, sfx_volume);
				else if (allPlants.wallnuts[i].row_number == zombie.row_number && allPlants.wallnuts[i].health >= 0 && allPlants.wallnuts[i].position_x + 40 >= zombie.position_x && allPlants.wallnuts[i].position_x <= zombie.position_x)
					collision.collision_eating(allPlants.wallnuts[i], zombie, sfx_volume);
				else if (allPlants.repeater[i].row_number == zombie.row_number && allPlants.repeater[i].health >= 0 && allPlants.repeater[i].position_x + 40 >= zombie.position_x && allPlants.repeater[i].position_x <= zombie.position_x)
					collision.collision_eating(allPlants.repeater[i], zombie, sfx_volume);
				else if (allPlants.cats[i].row_number == zombie.row_number && allPlants.cats[i].health >= 0 && allPlants.cats[i].position_x + 40 >= zombie.position_x && allPlants.cats[i].position_x <= zombie.position_x)
					collision.collision_eating(allPlants.cats[i], zombie, sfx_volume);
				else if (allPlants.snowPlant[i].row_number == zombie.row_number && allPlants.snowPlant[i].health >= 0 && allPlants.snowPlant[i].position_x + 40 >= zombie.position_x && allPlants.snowPlant[i].position_x <= zombie.position_x)
					collision.collision_eating(allPlants.snowPlant[i], zombie, sfx_volume);
				else if (allPlants.fumePlant[i].row_number == zombie.row_number && allPlants.fumePlant[i].health >= 0 && allPlants.fumePlant[i].position_x + 40 >= zombie.position_x && allPlants.fumePlant[i].position_x <= zombie.position_x)
					collision.collision_eating(allPlants.fumePlant[i], zombie, sfx_volume);
			}
		}
		for (int i = 0; i < 5; i += 1)
		{
			if (mows[i].row_no == zombie.row_number && zombie.health > 0)
				collision.collision_mower(mows[i], zombie);
		}
	}

	void draw_plants(RenderWindow& window, const float& level_scale_x, const float& level_scale_y, const int& grid_block_size_x, const int& grid_block_size_y, const int& grid_start_point_x, const int& grid_start_point_y, char** Game_grid, int& sfx_volume, PLANTS& allPlants)
	{

		if (cherry_help)
		{
			allPlants.lev_cherry.main_clock.restart();
			allPlants.lev_cherry.exp = true;
		}

		if (blover_help)
		{
			allPlants.lev_blover.main_clock.restart();
			allPlants.lev_blover.exp = true;
		}

		if (Mouse::isButtonPressed(Mouse::Right))
		{
			selected_identifier = 'Z';
		}

		/////////////////////////////////////// seeting plants according to grid
		int snow_count = 0;
		int fume_count = 0;
		int cats_count = 0;
		int peashooter_count = 0;
		int sunflower_count = 0;
		int repeater_count = 0;
		int wall_count = 0;

		for (int i = 0; i < 5; i += 1)
		{
			for (int j = 0; j < 9; j += 1)
			{

				if (Game_grid[i][j] == 'P')
				{
					float x = level_scale_x * grid_block_size_x * j + grid_start_point_x;
					float y = level_scale_y * grid_block_size_y * i + grid_start_point_y + 30;

					allPlants.testPlant[peashooter_count].position_set(x, y);
					allPlants.testPlant[peashooter_count].draw_peashooter(window, i, sfx_volume);
				}

				else if (Game_grid[i][j] == 'B')
				{
					cherry_help = false;

					float x = level_scale_x * grid_block_size_x * j + grid_start_point_x;
					float y = level_scale_y * grid_block_size_y * i + grid_start_point_y + 30;

					allPlants.lev_cherry.position_set(x, y);
					allPlants.lev_cherry.draw_peashooter(window, i, sfx_volume);

					if (allPlants.lev_cherry.main_clock.getElapsedTime().asSeconds() > 1.7)
					{
						cherry_help = true;
						Game_grid[i][j] = 'Z';
						allPlants.lev_cherry.animation_cycles = 0;
					}
				}

				else if (Game_grid[i][j] == 'V')
				{
					blover_help = false;

					float x = level_scale_x * grid_block_size_x * j + grid_start_point_x;
					float y = level_scale_y * grid_block_size_y * i + grid_start_point_y + 30;

					allPlants.lev_blover.position_set(x, y);
					allPlants.lev_blover.draw_peashooter(window, i, sfx_volume);

					if (allPlants.lev_blover.main_clock.getElapsedTime().asSeconds() > 1.7)
					{
						blover_help = true;
						Game_grid[i][j] = 'Z';
						allPlants.lev_blover.animation_cycles = 0;
					}
				}


				else if (Game_grid[i][j] == 'R')
				{
					float x = level_scale_x * grid_block_size_x * j + grid_start_point_x;
					float y = level_scale_y * grid_block_size_y * i + grid_start_point_y + 30;

					allPlants.repeater[repeater_count].position_set(x, y);
					allPlants.repeater[repeater_count].draw_peashooter2(window, i, sfx_volume);
				}

				else if (Game_grid[i][j] == 'F')
				{
					float x = level_scale_x * grid_block_size_x * j + grid_start_point_x;
					float y = level_scale_y * grid_block_size_y * i + grid_start_point_y + 30;

					allPlants.fumePlant[fume_count].position_set(x, y);
					allPlants.fumePlant[fume_count].draw_peashooter(window, i, sfx_volume);
				}


				else if (Game_grid[i][j] == 'W')
				{
					float x = level_scale_x * grid_block_size_x * j + grid_start_point_x;
					float y = level_scale_y * grid_block_size_y * i + grid_start_point_y + 30;

					allPlants.wallnuts[wall_count].position_set(x, y);
					allPlants.wallnuts[wall_count].draw_wall(window, i, sfx_volume);
				}

				else if (Game_grid[i][j] == 'N')
				{
					float x = level_scale_x * grid_block_size_x * j + grid_start_point_x;
					float y = level_scale_y * grid_block_size_y * i + grid_start_point_y + 30;

					allPlants.snowPlant[snow_count].position_set(x, y);
					allPlants.snowPlant[snow_count].draw_peashooter(window, i, sfx_volume);
				}


				else if (Game_grid[i][j] == 'T')
				{
					float x = level_scale_x * grid_block_size_x * j + grid_start_point_x;
					float y = level_scale_y * grid_block_size_y * i + grid_start_point_y + 30;

					allPlants.cats[cats_count].position_set(x, y);
					allPlants.cats[cats_count].draw_peashooter(window, i, sfx_volume);
				}



				else if (Game_grid[i][j] == 'S')
				{
					float x = level_scale_x * grid_block_size_x * j + grid_start_point_x;
					float y = level_scale_y * grid_block_size_y * i + grid_start_point_y + 30;

					allPlants.sunflowers[sunflower_count].position_set(x, y);
					allPlants.sunflowers[sunflower_count].draw_sun_Flower(window, i, sfx_volume, sun_count);
				}

				fume_count += 1;
				cats_count += 1;
				snow_count += 1;
				repeater_count += 1;
				sunflower_count += 1;
				peashooter_count += 1;
				wall_count += 1;
			}
		}
		int factor = 0;

		if (list_of_packs[0])
		{
			factor += 1;
			allPlants.pea_packet.Y = 120 + 120 * factor;
			allPlants.pea_packet.pea_packet_functionality(window, selected_identifier, sun_count, packet_sfx_help, packSFX, sfx_volume);
		}

		if (list_of_packs[1])
		{
			factor += 1;
			allPlants.sun_pack.Y = 120 + 120 * factor;
			allPlants.sun_pack.sun_packet_functionality(window, selected_identifier, sun_count, packet_sfx_help, packSFX, sfx_volume);
		}


		if (list_of_packs[2])
		{
			factor += 1;
			allPlants.pea2_packet.Y = 120 + 120 * factor;
			allPlants.pea2_packet.pea_packet_functionality(window, selected_identifier, sun_count, packet_sfx_help, packSFX, sfx_volume);
		}

		if (list_of_packs[3])
		{
			factor += 1;
			allPlants.cat_pack.Y = 120 + 120 * factor;
			allPlants.cat_pack.cab_packet_functionality(window, selected_identifier, sun_count, packet_sfx_help, packSFX, sfx_volume);
		}

		if (list_of_packs[4])
		{
			factor += 1;
			allPlants.wall_pack.Y = 120 + 120 * factor;
			allPlants.wall_pack.cab_packet_functionality(window, selected_identifier, sun_count, packet_sfx_help, packSFX, sfx_volume);
		}

		if (list_of_packs[5])
		{
			factor += 1;
			allPlants.snow_packet.Y = 120 + 120 * factor;
			allPlants.snow_packet.pea_packet_functionality(window, selected_identifier, sun_count, packet_sfx_help, packSFX, sfx_volume);
		}

		if (list_of_packs[6])
		{
			factor += 1;
			allPlants.fume_pack.Y = 120 + 120 * factor;
			allPlants.fume_pack.pea_packet_functionality(window, selected_identifier, sun_count, packet_sfx_help, packSFX, sfx_volume);
		}

		if (list_of_packs[7])
		{
			factor += 1;
			allPlants.blover_pack.Y = 120 + 120 * factor;
			allPlants.blover_pack.cab_packet_functionality(window, selected_identifier, sun_count, packet_sfx_help, packSFX, sfx_volume);
		}

		if (list_of_packs[8])
		{
			factor += 1;
			allPlants.cherry_pack.Y = 120 + 120 * factor;
			allPlants.cherry_pack.pea_packet_functionality(window, selected_identifier, sun_count, packet_sfx_help, packSFX, sfx_volume);
		}

		if (selected_identifier == 'P')sun_needed = 100;
		else if (selected_identifier == 'R')sun_needed = 200;
		else if (selected_identifier == 'S')sun_needed = 50;
		else if (selected_identifier == 'T')sun_needed = 225;
		else if (selected_identifier == 'W')sun_needed = 50;
		else if (selected_identifier == 'N')sun_needed = 175;
		else if (selected_identifier == 'F')sun_needed = 75;
		else if (selected_identifier == 'B')sun_needed = 150;
		else if (selected_identifier == 'V')sun_needed = 50;
	}

	void placement(RenderWindow& window, const int& grid_start_point_x, const int& grid_block_size_x, const float& level_scale_x, const int& grid_start_point_y, const int& grid_block_size_y, const float& level_scale_y, char** Game_grid, int& sfx_volume, PLANTS& allPlants)
	{
		if (lev_roster.LETS_GOOOO)
		{
			int count = 0;
			if (Mouse::isButtonPressed(Mouse::Left) && selected_identifier != 'Z')
			{
				for (int i = 0; i < 5; i += 1)
				{
					for (int j = 0; j < 9; j += 1)
					{

						if (
							(Game_grid[i][j] == 'P' && allPlants.testPlant[count].health <= 0) ||
							(Game_grid[i][j] == 'S' && allPlants.sunflowers[count].health <= 0) ||
							(Game_grid[i][j] == 'W' && allPlants.wallnuts[count].health <= 0) ||
							(Game_grid[i][j] == 'F' && allPlants.fumePlant[count].health <= 0) ||
							(Game_grid[i][j] == 'N' && allPlants.snowPlant[count].health <= 0) ||
							(Game_grid[i][j] == 'R' && allPlants.repeater[count].health <= 0) ||
							(Game_grid[i][j] == 'T' && allPlants.cats[count].health <= 0)
							)
							Game_grid[i][j] = 'Z';


						if (
							window.mapPixelToCoords(Mouse::getPosition(window)).x > grid_start_point_x + grid_block_size_x * level_scale_x * (j) && window.mapPixelToCoords(Mouse::getPosition(window)).x < grid_start_point_x + grid_block_size_x * level_scale_x * (j + 1) &&
							window.mapPixelToCoords(Mouse::getPosition(window)).y > 30 + grid_start_point_y + grid_block_size_y * level_scale_y * (i) && window.mapPixelToCoords(Mouse::getPosition(window)).y < 30 + grid_start_point_y + grid_block_size_y * level_scale_y * (i + 1) &&
							Game_grid[i][j] == 'Z' && sun_count >= sun_needed
							)
						{

							//////////////// plant particulars
							if (selected_identifier == 'P')
							{
								allPlants.testPlant[count].revive(5);
								allPlants.pea_packet.recharge_clock_pea.restart();
								allPlants.pea_packet.isSelected = false;
							}


							else if (selected_identifier == 'S')
							{
								allPlants.sunflowers[count].revive(5);
								allPlants.sun_pack.recharge_clock.restart();
								allPlants.sun_pack.isSelected = false;
							}

							else if (selected_identifier == 'B')
							{
								allPlants.cherry_pack.recharge_clock_pea.restart();
								allPlants.cherry_pack.isSelected = false;
							}

							else if (selected_identifier == 'V')
							{
								allPlants.blover_pack.recharge_clock_wall.restart();
								allPlants.blover_pack.isSelected = false;
							}


							else if (selected_identifier == 'W')
							{
								allPlants.wallnuts[count].revive(30);
								allPlants.wall_pack.recharge_clock_wall.restart();
								allPlants.wall_pack.isSelected = false;
							}


							else if (selected_identifier == 'R')
							{
								allPlants.repeater[count].revive(7);
								allPlants.pea2_packet.recharge_clock_pea.restart();
								allPlants.pea2_packet.isSelected = false;
							}

							else if (selected_identifier == 'T')
							{
								allPlants.cats[count].revive(4);
								allPlants.cat_pack.recharge_clock_cab.restart();
								allPlants.cat_pack.isSelected = false;
							}

							else if (selected_identifier == 'N')
							{
								allPlants.snowPlant[count].revive(4);
								allPlants.snow_packet.recharge_clock_pea.restart();
								allPlants.snow_packet.isSelected = false;
							}

							else if (selected_identifier == 'F')
							{
								allPlants.fumePlant[count].revive(4);
								allPlants.fume_pack.recharge_clock_pea.restart();
								allPlants.fume_pack.isSelected = false;
							}


							////////////////////

							sun_count -= sun_needed;
							Game_grid[i][j] = selected_identifier;
							selected_identifier = 'Z';

							placeSFX.setVolume(sfx_volume);

							placeSFX.play();
							packet_sfx_help = true;
						}
						count += 1;
					}
				}

			}

		}
	}

	~Night()
	{
		delete[] list_of_packs;
	}

};

class Fog
{
	Texture DayTexture;
	Wave waves;
	hearts lev_hearts;

	GameOver ded;

	Roster lev_roster;

	Collision_detecting collision;
	Mower mows[5];

	//	PLANTS allPlants;

	int score = 0;
	int lastSunCount = 5000;
	bool clearBonusAwarded = false;

	BasicZombie zombies[6];
	int zombies_no = 6;

	FlyingZombie zombiesFly[6];

	FootballZombie zombiesF[6];

	static const int dancing_no = 2;
	LeadDancer dancingZombies[dancing_no];

	Sprite BG_sprite;
	Clock clock;
	Clock sun_clock;

	//in_game_currency
	int sun_count = 5000;
	Text sun_count_text;
	Texture text_box_texture;
	Sprite text_box_sprite;
	char selected_identifier = 'Z';

	Sun level_sun;

	Ghost_block gb;
	Shovel sh;

	//////////////////////////////////////////////////////////

	bool won = true;

	bool fast_exit = false;
	bool packet_sfx_help = true;
	int sun_needed = 0;

	bool cherry_help = true;
	bool blover_help = true;
	bool heartBool[2];

	const float level_scale_x = 1.85;
	const float level_scale_y = 1.7;
	Font general_font;

public:

	Sprite fog;
	Texture fogTexture;

	SoundBuffer placeBuff;
	Sound placeSFX;

	SoundBuffer packBuff;
	Sound packSFX;

	bool* list_of_packs;

	Fog()
	{
		DayTexture.loadFromFile("assets/backgrounds/level2.png");
		fogTexture.loadFromFile("assets/Accessories/fog.png");
		fog.setTexture(fogTexture);
		fog.setPosition(1050, 30);
		fog.setScale(1.3, 2.58);
		fog.setColor(Color(255, 255, 255, 200));

		heartBool[0] = true;
		heartBool[1] = true;

		list_of_packs = new bool[9] {0};

		BG_sprite.setTexture(DayTexture);
		BG_sprite.setPosition(0, 30);
		BG_sprite.setScale(level_scale_x, level_scale_y);

		//zombiesD[0].row_number = 1;
		//zombiesD[1].row_number = 2;
		//zombiesD[2].row_number = 0;
		//zombiesD[3].row_number = 3;
		//zombiesD[4].row_number = 2;
		//zombiesD[5].row_number = 4;

		/////////////////////////////////////////


		placeBuff.loadFromFile("assets/Sounds/planted.ogg");
		placeSFX.setBuffer(placeBuff);

		packBuff.loadFromFile("assets/Sounds/packet.ogg");
		packSFX.setBuffer(packBuff);

	}

	Clock& getClock()
	{
		return clock;
	}

	bool isStarted() const
	{
		return lev_roster.LETS_GOOOO;
	}

	bool isWon() const
	{
		return !won;
	}

	void updateScore(int& sessionScore)
	{
		if (sun_count > lastSunCount)
			sessionScore += (sun_count - lastSunCount);
		lastSunCount = sun_count;

		for (int i = 0; i < zombies_no; ++i)
		{
			if (zombies[i].health <= 0 && !zombies[i].scoreAwarded)
			{
				zombies[i].scoreAwarded = true;
				sessionScore += 100;
			}
			if (zombiesF[i].health <= 0 && !zombiesF[i].scoreAwarded)
			{
				zombiesF[i].scoreAwarded = true;
				sessionScore += 200;
			}
			if (zombiesFly[i].health <= 0 && !zombiesFly[i].scoreAwarded)
			{
				zombiesFly[i].scoreAwarded = true;
				sessionScore += 150;
			}
		}
		for (int d = 0; d < dancing_no; ++d)
		{
			if (dancingZombies[d].health <= 0 && !dancingZombies[d].scoreAwarded)
			{
				dancingZombies[d].scoreAwarded = true;
				sessionScore += 250;
			}
			for (int b = 0; b < 4; ++b)
			{
				if (dancingZombies[d].backupActive[b] && dancingZombies[d].backup_zombie[b].health <= 0 && !dancingZombies[d].backup_zombie[b].scoreAwarded)
				{
					dancingZombies[d].backup_zombie[b].scoreAwarded = true;
					sessionScore += 100;
				}
			}
		}

		if (!won && !clearBonusAwarded)
		{
			clearBonusAwarded = true;
			sessionScore += 1000;
		}

		score = sessionScore;
	}

	void draw_level(RenderWindow& window, const int& grid_start_point_x, const int& grid_start_point_y, const int& grid_block_size_x, const int& grid_block_size_y, const float& level_scale_x, const float& level_scale_y, char** Game_grid, int& sfx_volume, PLANTS& allPlants, int& level_screens)
	{

		/////////////////////////////// background

		window.draw(BG_sprite);

		lev_hearts.draw(window, heartBool);

		if (!lev_roster.LETS_GOOOO)
		{
			sun_clock.restart();
			clock.restart();
			window.draw(BG_sprite);
			lev_roster.draw_Roster(window, list_of_packs, sfx_volume, packSFX, packet_sfx_help);
		}

		if (lev_roster.LETS_GOOOO)
		{

			sh.draw_shovel(window, Game_grid, selected_identifier, grid_block_size_x, grid_start_point_x, level_scale_x, grid_block_size_y, grid_start_point_y, level_scale_y, sfx_volume, allPlants);
			gb.draw_ghost_block(window, selected_identifier, grid_block_size_x, grid_start_point_x, level_scale_x, grid_block_size_y, grid_start_point_y, level_scale_y, 'Z');

			////////////////////////
			level_sun.write_sun(window, sun_count);

			////////////////////////////////////	zombie spawn and collision calling, time ascending


			if (clock.getElapsedTime().asSeconds() > 45)
				zombiesFly[0].draw_zombie_basic(window, 4, sfx_volume);


			if (clock.getElapsedTime().asSeconds() > 50)
				zombiesFly[1].draw_zombie_basic(window, 2, sfx_volume);


			if (clock.getElapsedTime().asSeconds() > 55)
				zombiesFly[2].draw_zombie_basic(window, 3, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 60)
				zombiesF[0].draw_zombie_basic(window, 0, sfx_volume);
			else zombiesF[0].main_clock.restart();


			if (clock.getElapsedTime().asSeconds() > 65)
				zombiesF[1].draw_zombie_basic(window, 1, sfx_volume);
			else zombiesF[1].main_clock.restart();


			if (clock.getElapsedTime().asSeconds() > 100)
				zombiesF[2].draw_zombie_basic(window, 3, sfx_volume);
			else zombiesF[2].main_clock.restart();

			if (clock.getElapsedTime().asSeconds() > 110)
				zombiesF[4].draw_zombie_basic(window, 0, sfx_volume);
			else zombiesF[4].main_clock.restart();


			if (clock.getElapsedTime().asSeconds() > 120)
				zombiesF[5].draw_zombie_basic(window, 2, sfx_volume);
			else zombiesF[5].main_clock.restart();


			if (clock.getElapsedTime().asSeconds() > 130)
				zombiesF[3].draw_zombie_basic(window, 1, sfx_volume);
			else zombiesF[3].main_clock.restart();



			if (clock.getElapsedTime().asSeconds() > 10)
				zombiesFly[3].draw_zombie_basic(window, 0, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 20)
				zombiesFly[4].draw_zombie_basic(window, 2, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 25)
				zombiesFly[5].draw_zombie_basic(window, 1, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 30)
				zombies[0].draw_zombie_basic(window, 4, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 35)
				zombies[1].draw_zombie_basic(window, 3, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 55)
				zombies[2].draw_zombie_basic(window, 0, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 75)
				zombies[3].draw_zombie_basic(window, 1, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 80)
				zombies[4].draw_zombie_basic(window, 2, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 90)
				zombies[5].draw_zombie_basic(window, 4, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 40)
				dancingZombies[0].draw_zombie(window, 1, sfx_volume);

			if (clock.getElapsedTime().asSeconds() > 85)
				dancingZombies[1].draw_zombie(window, 3, sfx_volume);


			///////////////// mowers

			mows[0].draw_mower(window, 0, sfx_volume);
			mows[1].draw_mower(window, 1, sfx_volume);
			mows[2].draw_mower(window, 2, sfx_volume);
			mows[3].draw_mower(window, 3, sfx_volume);
			mows[4].draw_mower(window, 4, sfx_volume);


			if (
				(zombiesF[5].health <= 0 && zombiesF[4].health <= 0 && zombiesF[3].health <= 0) &&
				(zombies[5].health <= 0 && zombies[4].health <= 0 && zombies[3].health <= 0) &&
				(zombiesFly[5].health <= 0 && zombiesFly[4].health <= 0 && zombiesFly[3].health <= 0) &&
				(dancingZombies[0].allEliminated() && dancingZombies[1].allEliminated())
				)
			{
				if (won)
				{
					won = false;
					clock.restart();
				}

				waves.win_func(sfx_volume);
				if (clock.getElapsedTime().asSeconds() >= 5)
				{
					level_screens = 0;

					int count = 0;
					for (int i = 0; i < 5; i += 1)
					{
						for (int j = 0; j < 9; j += 1)
						{
							allPlants.cats[count].end_peaShooter();
							allPlants.fumePlant[count].end_peaShooter();
							allPlants.testPlant[count].end_peaShooter();
							allPlants.snowPlant[count].end_peaShooter();
							allPlants.repeater[count].end_peaShooter2();
							allPlants.sunflowers[count].end_sunflower();
							allPlants.wallnuts[count].end_wallnut();

							Game_grid[i][j] = 'Z';
							count += 1;
						}
					}
				}
			}

			if (!heartBool[0] && !heartBool[1])
			{
				int count = 0;
				for (int i = 0; i < 5; i += 1)
				{
					for (int j = 0; j < 9; j += 1)
					{
						allPlants.cats[count].end_peaShooter();
						allPlants.fumePlant[count].end_peaShooter();
						allPlants.testPlant[count].end_peaShooter();
						allPlants.snowPlant[count].end_peaShooter();
						allPlants.repeater[count].end_peaShooter2();
						allPlants.sunflowers[count].end_sunflower();
						allPlants.wallnuts[count].end_wallnut();

						Game_grid[i][j] = 'Z';
						count += 1;
					}
				}

				ded.Over_display(window, level_screens);
			}
		}

	}

	void level_collision_function(int& sfx_volume, PLANTS& allPlants)
	{
		for (int i = 0; i < 45; i += 1)
		{
			allPlants.testPlant[i].zombie_present = false;
			allPlants.snowPlant[i].zombie_present = false;
			allPlants.repeater[i].zombie_present = false;
			allPlants.fumePlant[i].zombie_present = false;
			allPlants.cats[i].zombie_present = false;
		}

		////////////////////////////////////zombie collision projectile	

		for (int i = 0; i < 45; i += 1)
		{
			for (int j = 0; j < zombies_no; j += 1)
			{
				collision.death_check(zombies[j], heartBool);
				collision.death_check(zombiesF[j], heartBool);
				collision.death_check(zombiesFly[j], heartBool);

				//every plant aginst every zombie

				if (allPlants.testPlant[i].row_number == zombies[j].row_number && zombies[j].health >= -1)
				{
					collision.collision_projectile_pea(allPlants.testPlant[i], zombies[j], sfx_volume);
				}

				if (allPlants.testPlant[i].row_number == zombiesF[j].row_number && zombiesF[j].health >= -1)
				{
					collision.collision_projectile_pea(allPlants.testPlant[i], zombiesF[j], sfx_volume);
				}

				/////////////////////////////////////////

				if (allPlants.cats[i].row_number == zombiesF[j].row_number && zombiesF[j].health >= -1)
				{
					collision.collision_projectile_cattail(allPlants.cats[i], zombiesF[j], sfx_volume);
				}

				if (allPlants.cats[i].row_number == zombies[j].row_number && zombies[j].health >= -1)
				{
					collision.collision_projectile_cattail(allPlants.cats[i], zombies[j], sfx_volume);
				}

				/////////////////////////////////////////

				if (allPlants.snowPlant[i].row_number == zombies[j].row_number && zombies[j].health >= -1)
				{
					collision.collision_projectile_snow(allPlants.snowPlant[i], zombies[j], sfx_volume);
				}

				if (allPlants.snowPlant[i].row_number == zombiesF[j].row_number && zombiesF[j].health >= -1)
				{
					collision.collision_projectile_snow(allPlants.snowPlant[i], zombiesF[j], sfx_volume);
				}


				/////////////////////////////////////////

				if (allPlants.repeater[i].row_number == zombies[j].row_number && zombies[j].health >= -1)
				{
					collision.collision_projectile_repeater(allPlants.repeater[i], zombies[j], sfx_volume);
				}

				if (allPlants.repeater[i].row_number == zombiesF[j].row_number && zombiesF[j].health >= -1)
				{
					collision.collision_projectile_repeater(allPlants.repeater[i], zombiesF[j], sfx_volume);
				}


				/////////////////////////////////////////

				if (allPlants.fumePlant[i].row_number == zombies[j].row_number && zombies[j].health >= -1)
				{
					collision.collision_projectile_fume(allPlants.fumePlant[i], zombies[j], sfx_volume);
				}

				if (allPlants.fumePlant[i].row_number == zombiesF[j].row_number && zombiesF[j].health >= -1)
				{
					collision.collision_projectile_fume(allPlants.fumePlant[i], zombiesF[j], sfx_volume);
				}


				/////////////////////////////////////////

				if (allPlants.lev_cherry.main_clock.getElapsedTime().asSeconds() > 0.7 && allPlants.lev_cherry.main_clock.getElapsedTime().asSeconds() < 1.7
					&& zombies[j].health >= -1)
				{
					collision.collision_cherry(allPlants.lev_cherry, zombies[j], sfx_volume);
				}

				if (allPlants.lev_cherry.main_clock.getElapsedTime().asSeconds() > 0.7 && allPlants.lev_cherry.main_clock.getElapsedTime().asSeconds() < 1.7
					&& zombiesF[j].health >= -1)
				{
					collision.collision_cherry(allPlants.lev_cherry, zombiesF[j], sfx_volume);
				}

				if (allPlants.lev_cherry.main_clock.getElapsedTime().asSeconds() > 0.7 && allPlants.lev_cherry.main_clock.getElapsedTime().asSeconds() < 1.7
					&& zombiesFly[j].health >= -1)
				{
					collision.collision_cherry(allPlants.lev_cherry, zombiesFly[j], sfx_volume);
				}

				/////////////////////////////////////////


				if (allPlants.lev_blover.main_clock.getElapsedTime().asSeconds() >= 0.6 && allPlants.lev_blover.main_clock.getElapsedTime().asSeconds() <= 1.7
					&& zombiesF[j].health >= -1)
				{
					collision.collision_blover(allPlants.lev_blover, zombiesF[j], sfx_volume);
				}

				if (allPlants.lev_blover.main_clock.getElapsedTime().asSeconds() >= 0.6 && allPlants.lev_blover.main_clock.getElapsedTime().asSeconds() <= 1.7
					&& zombiesFly[j].health >= -1)
				{
					collision.collision_blover(allPlants.lev_blover, zombiesFly[j], sfx_volume);
				}


			}

		}

		//////////////////////////////////// zombie collision plant

		for (int i = 0; i < 45; i += 1)
		{

			allPlants.testPlant[i].existence_check();
			allPlants.fumePlant[i].existence_check();
			allPlants.snowPlant[i].existence_check();
			allPlants.sunflowers[i].existence_check();
			allPlants.repeater[i].existence_check();
			allPlants.cats[i].existence_check();
			allPlants.wallnuts[i].existence_check();

			for (int j = 0; j < zombies_no; j += 1)

			{
				//check if contact is made
				if (
					allPlants.testPlant[i].row_number == zombies[j].row_number
					&& zombies[j].health > 0 && allPlants.testPlant[i].health >= 0
					&& (allPlants.testPlant[i].position_x + 40 >= zombies[j].position_x && allPlants.testPlant[i].position_x <= zombies[j].position_x)
					)
				{
					collision.collision_eating(allPlants.testPlant[i], zombies[j], sfx_volume);
				}

				else if (
					allPlants.testPlant[i].row_number == zombiesF[j].row_number
					&& zombiesF[j].health > 0 && allPlants.testPlant[i].health >= 0
					&& (allPlants.testPlant[i].position_x <= zombiesF[j].position_x && allPlants.testPlant[i].position_x + 35 > zombiesF[j].position_x)
					&& zombiesF[j].main_clock.getElapsedTime().asSeconds() > 1
					)
				{
					collision.collision_eating(allPlants.testPlant[i], zombiesF[j], sfx_volume);
				}


				//////////////////////////////////////


				else if (
					allPlants.sunflowers[i].row_number == zombiesF[j].row_number
					&& zombiesF[j].health > 0 && allPlants.sunflowers[i].health >= 0
					&& (allPlants.sunflowers[i].position_x <= zombiesF[j].position_x && allPlants.sunflowers[i].position_x + 35 > zombiesF[j].position_x)
					&& zombiesF[j].main_clock.getElapsedTime().asSeconds() > 1

					)
				{
					collision.collision_eating(allPlants.sunflowers[i], zombiesF[j], sfx_volume);
				}


				else if (
					allPlants.sunflowers[i].row_number == zombies[j].row_number
					&& zombies[j].health > 0 && allPlants.sunflowers[i].health >= 0
					&& (allPlants.sunflowers[i].position_x + 40 >= zombies[j].position_x && allPlants.sunflowers[i].position_x <= zombies[j].position_x)
					)
				{
					collision.collision_eating(allPlants.sunflowers[i], zombies[j], sfx_volume);
				}

				//////////////////////////////////////

				else if (
					allPlants.wallnuts[i].row_number == zombies[j].row_number
					&& zombies[j].health > 0 && allPlants.wallnuts[i].health >= 0
					&& (allPlants.wallnuts[i].position_x + 40 >= zombies[j].position_x && allPlants.wallnuts[i].position_x <= zombies[j].position_x)
					)
				{
					collision.collision_eating(allPlants.wallnuts[i], zombies[j], sfx_volume);
				}


				else if (
					allPlants.wallnuts[i].row_number == zombiesF[j].row_number
					&& zombiesF[j].health > 0 && allPlants.wallnuts[i].health >= 0
					&& (allPlants.wallnuts[i].position_x <= zombiesF[j].position_x && allPlants.wallnuts[i].position_x + 35 > zombiesF[j].position_x)
					&& zombiesF[j].main_clock.getElapsedTime().asSeconds() > 1

					)
				{
					collision.collision_eating(allPlants.wallnuts[i], zombiesF[j], sfx_volume);
				}


				//////////////////////////////////////

				else if (
					allPlants.repeater[i].row_number == zombies[j].row_number
					&& zombies[j].health > 0 && allPlants.repeater[i].health >= 0
					&& (allPlants.repeater[i].position_x + 40 >= zombies[j].position_x && allPlants.repeater[i].position_x <= zombies[j].position_x)
					)
				{
					collision.collision_eating(allPlants.repeater[i], zombies[j], sfx_volume);
				}

				else if (
					allPlants.repeater[i].row_number == zombiesF[j].row_number
					&& zombiesF[j].health > 0 && allPlants.repeater[i].health >= 0
					&& (allPlants.repeater[i].position_x <= zombiesF[j].position_x && allPlants.repeater[i].position_x + 35 > zombiesF[j].position_x)
					&& zombiesF[j].main_clock.getElapsedTime().asSeconds() > 1
					)
				{
					collision.collision_eating(allPlants.repeater[i], zombiesF[j], sfx_volume);
				}


				//////////////////////////////////////

				else if (
					allPlants.cats[i].row_number == zombies[j].row_number
					&& zombies[j].health > 0 && allPlants.cats[i].health >= 0
					&& (allPlants.cats[i].position_x + 40 >= zombies[j].position_x && allPlants.cats[i].position_x <= zombies[j].position_x)
					)
				{
					collision.collision_eating(allPlants.cats[i], zombies[j], sfx_volume);
				}


				else if (
					allPlants.cats[i].row_number == zombiesF[j].row_number
					&& zombiesF[j].health > 0 && allPlants.cats[i].health >= 0
					&& (allPlants.cats[i].position_x <= zombiesF[j].position_x && allPlants.cats[i].position_x + 35 > zombiesF[j].position_x)
					&& zombiesF[j].main_clock.getElapsedTime().asSeconds() > 1

					)
				{
					collision.collision_eating(allPlants.cats[i], zombiesF[j], sfx_volume);
				}


				//////////////////////////////////////

				else if (
					allPlants.snowPlant[i].row_number == zombies[j].row_number
					&& zombies[j].health > 0 && allPlants.snowPlant[i].health >= 0
					&& (allPlants.snowPlant[i].position_x + 40 >= zombies[j].position_x && allPlants.snowPlant[i].position_x <= zombies[j].position_x)
					)
				{
					collision.collision_eating(allPlants.snowPlant[i], zombies[j], sfx_volume);
				}

				else if (
					allPlants.snowPlant[i].row_number == zombiesF[j].row_number
					&& zombiesF[j].health > 0 && allPlants.snowPlant[i].health >= 0
					&& (allPlants.snowPlant[i].position_x <= zombiesF[j].position_x && allPlants.snowPlant[i].position_x + 35 > zombiesF[j].position_x)
					&& zombiesF[j].main_clock.getElapsedTime().asSeconds() > 1
					)
				{
					collision.collision_eating(allPlants.snowPlant[i], zombiesF[j], sfx_volume);
				}


				//////////////////////////////////////

				else if (
					allPlants.fumePlant[i].row_number == zombies[j].row_number
					&& zombies[j].health > 0 && allPlants.fumePlant[i].health >= 0
					&& (allPlants.fumePlant[i].position_x + 40 >= zombies[j].position_x && allPlants.fumePlant[i].position_x <= zombies[j].position_x)
					)
				{
					collision.collision_eating(allPlants.fumePlant[i], zombies[j], sfx_volume);
				}

				else if (
					allPlants.fumePlant[i].row_number == zombiesF[j].row_number
					&& zombiesF[j].health > 0 && allPlants.fumePlant[i].health >= 0
					&& (allPlants.fumePlant[i].position_x <= zombiesF[j].position_x && allPlants.fumePlant[i].position_x + 35 > zombiesF[j].position_x)
					&& zombiesF[j].main_clock.getElapsedTime().asSeconds() > 1

					)
				{
					collision.collision_eating(allPlants.fumePlant[i], zombiesF[j], sfx_volume);
				}



			}
		}

		////////////////////////////////// zombie and mower

		for (int i = 0; i < 5; i += 1)
		{
			for (int j = 0; j < zombies_no; j += 1)

			{
				if (mows[i].row_no == zombies[j].row_number && zombies[j].health > 0)
				{
					collision.collision_mower(mows[i], zombies[j]);
				}

				else if (mows[i].row_no == zombiesF[j].row_number && zombiesF[j].health > 0)
				{
					collision.collision_mower(mows[i], zombiesF[j]);
				}

				else if (mows[i].row_no == zombiesFly[j].row_number && zombiesFly[j].health > 0)
				{
					collision.collision_mower(mows[i], zombiesFly[j]);
				}

			}
		}

		// Dancing zombies & their backup dancers
		for (int d = 0; d < dancing_no; d += 1)
		{
			collideDancerUnit(dancingZombies[d], sfx_volume, allPlants);
			for (int b = 0; b < 4; b += 1)
			{
				if (dancingZombies[d].backupActive[b])
					collideDancerUnit(dancingZombies[d].backup_zombie[b], sfx_volume, allPlants);
			}
		}
	}

	template <class Z>
	void collideDancerUnit(Z& zombie, int& sfx_volume, PLANTS& allPlants)
	{
		collision.death_check(zombie, heartBool);
		for (int i = 0; i < 45; i += 1)
		{
			if (zombie.health >= -1)
			{
				if (allPlants.testPlant[i].row_number == zombie.row_number)
					collision.collision_projectile_pea(allPlants.testPlant[i], zombie, sfx_volume);
				if (allPlants.cats[i].row_number == zombie.row_number)
					collision.collision_projectile_cattail(allPlants.cats[i], zombie, sfx_volume);
				if (allPlants.snowPlant[i].row_number == zombie.row_number)
					collision.collision_projectile_snow(allPlants.snowPlant[i], zombie, sfx_volume);
				if (allPlants.repeater[i].row_number == zombie.row_number)
					collision.collision_projectile_repeater(allPlants.repeater[i], zombie, sfx_volume);
				if (allPlants.fumePlant[i].row_number == zombie.row_number)
					collision.collision_projectile_fume(allPlants.fumePlant[i], zombie, sfx_volume);
				if (allPlants.lev_cherry.main_clock.getElapsedTime().asSeconds() > 0.7 && allPlants.lev_cherry.main_clock.getElapsedTime().asSeconds() < 1.7)
					collision.collision_cherry(allPlants.lev_cherry, zombie, sfx_volume);
			}

			if (zombie.health > 0)
			{
				if (allPlants.testPlant[i].row_number == zombie.row_number && allPlants.testPlant[i].health >= 0 && allPlants.testPlant[i].position_x + 40 >= zombie.position_x && allPlants.testPlant[i].position_x <= zombie.position_x)
					collision.collision_eating(allPlants.testPlant[i], zombie, sfx_volume);
				else if (allPlants.sunflowers[i].row_number == zombie.row_number && allPlants.sunflowers[i].health >= 0 && allPlants.sunflowers[i].position_x + 40 >= zombie.position_x && allPlants.sunflowers[i].position_x <= zombie.position_x)
					collision.collision_eating(allPlants.sunflowers[i], zombie, sfx_volume);
				else if (allPlants.wallnuts[i].row_number == zombie.row_number && allPlants.wallnuts[i].health >= 0 && allPlants.wallnuts[i].position_x + 40 >= zombie.position_x && allPlants.wallnuts[i].position_x <= zombie.position_x)
					collision.collision_eating(allPlants.wallnuts[i], zombie, sfx_volume);
				else if (allPlants.repeater[i].row_number == zombie.row_number && allPlants.repeater[i].health >= 0 && allPlants.repeater[i].position_x + 40 >= zombie.position_x && allPlants.repeater[i].position_x <= zombie.position_x)
					collision.collision_eating(allPlants.repeater[i], zombie, sfx_volume);
				else if (allPlants.cats[i].row_number == zombie.row_number && allPlants.cats[i].health >= 0 && allPlants.cats[i].position_x + 40 >= zombie.position_x && allPlants.cats[i].position_x <= zombie.position_x)
					collision.collision_eating(allPlants.cats[i], zombie, sfx_volume);
				else if (allPlants.snowPlant[i].row_number == zombie.row_number && allPlants.snowPlant[i].health >= 0 && allPlants.snowPlant[i].position_x + 40 >= zombie.position_x && allPlants.snowPlant[i].position_x <= zombie.position_x)
					collision.collision_eating(allPlants.snowPlant[i], zombie, sfx_volume);
				else if (allPlants.fumePlant[i].row_number == zombie.row_number && allPlants.fumePlant[i].health >= 0 && allPlants.fumePlant[i].position_x + 40 >= zombie.position_x && allPlants.fumePlant[i].position_x <= zombie.position_x)
					collision.collision_eating(allPlants.fumePlant[i], zombie, sfx_volume);
			}
		}
		for (int i = 0; i < 5; i += 1)
		{
			if (mows[i].row_no == zombie.row_number && zombie.health > 0)
				collision.collision_mower(mows[i], zombie);
		}
	}

	void draw_plants(RenderWindow& window, const float& level_scale_x, const float& level_scale_y, const int& grid_block_size_x, const int& grid_block_size_y, const int& grid_start_point_x, const int& grid_start_point_y, char** Game_grid, int& sfx_volume, PLANTS& allPlants)
	{

		if (cherry_help)
		{
			allPlants.lev_cherry.main_clock.restart();
			allPlants.lev_cherry.exp = true;
		}

		if (blover_help)
		{
			allPlants.lev_blover.main_clock.restart();
			allPlants.lev_blover.exp = true;
		}

		if (Mouse::isButtonPressed(Mouse::Right))
		{
			selected_identifier = 'Z';
		}

		/////////////////////////////////////// seeting plants according to grid
		int snow_count = 0;
		int fume_count = 0;
		int cats_count = 0;
		int peashooter_count = 0;
		int sunflower_count = 0;
		int repeater_count = 0;
		int wall_count = 0;

		for (int i = 0; i < 5; i += 1)
		{
			for (int j = 0; j < 9; j += 1)
			{

				if (Game_grid[i][j] == 'P')
				{
					float x = level_scale_x * grid_block_size_x * j + grid_start_point_x;
					float y = level_scale_y * grid_block_size_y * i + grid_start_point_y + 30;

					allPlants.testPlant[peashooter_count].position_set(x, y);
					allPlants.testPlant[peashooter_count].draw_peashooter(window, i, sfx_volume);
				}

				else if (Game_grid[i][j] == 'B')
				{
					cherry_help = false;

					float x = level_scale_x * grid_block_size_x * j + grid_start_point_x;
					float y = level_scale_y * grid_block_size_y * i + grid_start_point_y + 30;

					allPlants.lev_cherry.position_set(x, y);
					allPlants.lev_cherry.draw_peashooter(window, i, sfx_volume);

					if (allPlants.lev_cherry.main_clock.getElapsedTime().asSeconds() > 1.7)
					{
						cherry_help = true;
						Game_grid[i][j] = 'Z';
						allPlants.lev_cherry.animation_cycles = 0;
					}
				}

				else if (Game_grid[i][j] == 'V')
				{
					blover_help = false;

					float x = level_scale_x * grid_block_size_x * j + grid_start_point_x;
					float y = level_scale_y * grid_block_size_y * i + grid_start_point_y + 30;

					allPlants.lev_blover.position_set(x, y);
					allPlants.lev_blover.draw_peashooter(window, i, sfx_volume);

					if (allPlants.lev_blover.main_clock.getElapsedTime().asSeconds() > 1.7)
					{
						blover_help = true;
						Game_grid[i][j] = 'Z';
						allPlants.lev_blover.animation_cycles = 0;
					}
				}


				else if (Game_grid[i][j] == 'R')
				{
					float x = level_scale_x * grid_block_size_x * j + grid_start_point_x;
					float y = level_scale_y * grid_block_size_y * i + grid_start_point_y + 30;

					allPlants.repeater[repeater_count].position_set(x, y);
					allPlants.repeater[repeater_count].draw_peashooter2(window, i, sfx_volume);
				}

				else if (Game_grid[i][j] == 'F')
				{
					float x = level_scale_x * grid_block_size_x * j + grid_start_point_x;
					float y = level_scale_y * grid_block_size_y * i + grid_start_point_y + 30;

					allPlants.fumePlant[fume_count].position_set(x, y);
					allPlants.fumePlant[fume_count].draw_peashooter(window, i, sfx_volume);
				}


				else if (Game_grid[i][j] == 'W')
				{
					float x = level_scale_x * grid_block_size_x * j + grid_start_point_x;
					float y = level_scale_y * grid_block_size_y * i + grid_start_point_y + 30;

					allPlants.wallnuts[wall_count].position_set(x, y);
					allPlants.wallnuts[wall_count].draw_wall(window, i, sfx_volume);
				}

				else if (Game_grid[i][j] == 'N')
				{
					float x = level_scale_x * grid_block_size_x * j + grid_start_point_x;
					float y = level_scale_y * grid_block_size_y * i + grid_start_point_y + 30;

					allPlants.snowPlant[snow_count].position_set(x, y);
					allPlants.snowPlant[snow_count].draw_peashooter(window, i, sfx_volume);
				}


				else if (Game_grid[i][j] == 'T')
				{
					float x = level_scale_x * grid_block_size_x * j + grid_start_point_x;
					float y = level_scale_y * grid_block_size_y * i + grid_start_point_y + 30;

					allPlants.cats[cats_count].position_set(x, y);
					allPlants.cats[cats_count].draw_peashooter(window, i, sfx_volume);
				}



				else if (Game_grid[i][j] == 'S')
				{
					float x = level_scale_x * grid_block_size_x * j + grid_start_point_x;
					float y = level_scale_y * grid_block_size_y * i + grid_start_point_y + 30;

					allPlants.sunflowers[sunflower_count].position_set(x, y);
					allPlants.sunflowers[sunflower_count].draw_sun_Flower(window, i, sfx_volume, sun_count);
				}

				fume_count += 1;
				cats_count += 1;
				snow_count += 1;
				repeater_count += 1;
				sunflower_count += 1;
				peashooter_count += 1;
				wall_count += 1;
			}
		}
		int factor = 0;

		if (list_of_packs[0])
		{
			factor += 1;
			allPlants.pea_packet.Y = 120 + 120 * factor;
			allPlants.pea_packet.pea_packet_functionality(window, selected_identifier, sun_count, packet_sfx_help, packSFX, sfx_volume);
		}

		if (list_of_packs[1])
		{
			factor += 1;
			allPlants.sun_pack.Y = 120 + 120 * factor;
			allPlants.sun_pack.sun_packet_functionality(window, selected_identifier, sun_count, packet_sfx_help, packSFX, sfx_volume);
		}


		if (list_of_packs[2])
		{
			factor += 1;
			allPlants.pea2_packet.Y = 120 + 120 * factor;
			allPlants.pea2_packet.pea_packet_functionality(window, selected_identifier, sun_count, packet_sfx_help, packSFX, sfx_volume);
		}

		if (list_of_packs[3])
		{
			factor += 1;
			allPlants.cat_pack.Y = 120 + 120 * factor;
			allPlants.cat_pack.cab_packet_functionality(window, selected_identifier, sun_count, packet_sfx_help, packSFX, sfx_volume);
		}

		if (list_of_packs[4])
		{
			factor += 1;
			allPlants.wall_pack.Y = 120 + 120 * factor;
			allPlants.wall_pack.cab_packet_functionality(window, selected_identifier, sun_count, packet_sfx_help, packSFX, sfx_volume);
		}

		if (list_of_packs[5])
		{
			factor += 1;
			allPlants.snow_packet.Y = 120 + 120 * factor;
			allPlants.snow_packet.pea_packet_functionality(window, selected_identifier, sun_count, packet_sfx_help, packSFX, sfx_volume);
		}

		if (list_of_packs[6])
		{
			factor += 1;
			allPlants.fume_pack.Y = 120 + 120 * factor;
			allPlants.fume_pack.pea_packet_functionality(window, selected_identifier, sun_count, packet_sfx_help, packSFX, sfx_volume);
		}

		if (list_of_packs[7])
		{
			factor += 1;
			allPlants.blover_pack.Y = 120 + 120 * factor;
			allPlants.blover_pack.cab_packet_functionality(window, selected_identifier, sun_count, packet_sfx_help, packSFX, sfx_volume);
		}

		if (list_of_packs[8])
		{
			factor += 1;
			allPlants.cherry_pack.Y = 120 + 120 * factor;
			allPlants.cherry_pack.pea_packet_functionality(window, selected_identifier, sun_count, packet_sfx_help, packSFX, sfx_volume);
		}

		if (selected_identifier == 'P')sun_needed = 100;
		else if (selected_identifier == 'R')sun_needed = 200;
		else if (selected_identifier == 'S')sun_needed = 50;
		else if (selected_identifier == 'T')sun_needed = 225;
		else if (selected_identifier == 'W')sun_needed = 50;
		else if (selected_identifier == 'N')sun_needed = 175;
		else if (selected_identifier == 'F')sun_needed = 75;
		else if (selected_identifier == 'B')sun_needed = 150;
		else if (selected_identifier == 'V')sun_needed = 50;
	}

	void placement(RenderWindow& window, const int& grid_start_point_x, const int& grid_block_size_x, const float& level_scale_x, const int& grid_start_point_y, const int& grid_block_size_y, const float& level_scale_y, char** Game_grid, int& sfx_volume, PLANTS& allPlants)
	{

		if (lev_roster.LETS_GOOOO)
		{
			window.draw(fog);
			waves.zombie_waves(window, clock, sfx_volume);

			int count = 0;
			if (Mouse::isButtonPressed(Mouse::Left) && selected_identifier != 'Z')
			{
				for (int i = 0; i < 5; i += 1)
				{
					for (int j = 0; j < 9; j += 1)
					{

						if (
							(Game_grid[i][j] == 'P' && allPlants.testPlant[count].health <= 0) ||
							(Game_grid[i][j] == 'S' && allPlants.sunflowers[count].health <= 0) ||
							(Game_grid[i][j] == 'W' && allPlants.wallnuts[count].health <= 0) ||
							(Game_grid[i][j] == 'F' && allPlants.fumePlant[count].health <= 0) ||
							(Game_grid[i][j] == 'N' && allPlants.snowPlant[count].health <= 0) ||
							(Game_grid[i][j] == 'R' && allPlants.repeater[count].health <= 0) ||
							(Game_grid[i][j] == 'T' && allPlants.cats[count].health <= 0)
							)
							Game_grid[i][j] = 'Z';


						if (
							window.mapPixelToCoords(Mouse::getPosition(window)).x > grid_start_point_x + grid_block_size_x * level_scale_x * (j) && window.mapPixelToCoords(Mouse::getPosition(window)).x < grid_start_point_x + grid_block_size_x * level_scale_x * (j + 1) &&
							window.mapPixelToCoords(Mouse::getPosition(window)).y > 30 + grid_start_point_y + grid_block_size_y * level_scale_y * (i) && window.mapPixelToCoords(Mouse::getPosition(window)).y < 30 + grid_start_point_y + grid_block_size_y * level_scale_y * (i + 1) &&
							Game_grid[i][j] == 'Z' && sun_count >= sun_needed
							)
						{

							//////////////// plant particulars
							if (selected_identifier == 'P')
							{
								allPlants.testPlant[count].revive(5);
								allPlants.pea_packet.recharge_clock_pea.restart();
								allPlants.pea_packet.isSelected = false;
							}


							else if (selected_identifier == 'S')
							{
								allPlants.sunflowers[count].revive(5);
								allPlants.sun_pack.recharge_clock.restart();
								allPlants.sun_pack.isSelected = false;
							}

							else if (selected_identifier == 'B')
							{
								allPlants.cherry_pack.recharge_clock_pea.restart();
								allPlants.cherry_pack.isSelected = false;
							}

							else if (selected_identifier == 'V')
							{
								allPlants.blover_pack.recharge_clock_wall.restart();
								allPlants.blover_pack.isSelected = false;
							}


							else if (selected_identifier == 'W')
							{
								allPlants.wallnuts[count].revive(30);
								allPlants.wall_pack.recharge_clock_wall.restart();
								allPlants.wall_pack.isSelected = false;
							}


							else if (selected_identifier == 'R')
							{
								allPlants.repeater[count].revive(7);
								allPlants.pea2_packet.recharge_clock_pea.restart();
								allPlants.pea2_packet.isSelected = false;
							}

							else if (selected_identifier == 'T')
							{
								allPlants.cats[count].revive(4);
								allPlants.cat_pack.recharge_clock_cab.restart();
								allPlants.cat_pack.isSelected = false;
							}

							else if (selected_identifier == 'N')
							{
								allPlants.snowPlant[count].revive(4);
								allPlants.snow_packet.recharge_clock_pea.restart();
								allPlants.snow_packet.isSelected = false;
							}

							else if (selected_identifier == 'F')
							{
								allPlants.fumePlant[count].revive(4);
								allPlants.fume_pack.recharge_clock_pea.restart();
								allPlants.fume_pack.isSelected = false;
							}


							////////////////////

							sun_count -= sun_needed;
							Game_grid[i][j] = selected_identifier;
							selected_identifier = 'Z';

							placeSFX.setVolume(sfx_volume);

							placeSFX.play();
							packet_sfx_help = true;
						}
						count += 1;
					}
				}

			}

		}
	}

	~Fog()
	{
		delete[] list_of_packs;
	}

};

