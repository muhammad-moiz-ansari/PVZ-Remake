#pragma once
using namespace sf;



class Sun
{
	Clock sun_animation_clock;

	Sprite sunSprite[2];
	Texture sunTexture;
	float x = 0;
	float y = -50;
	int animation_cycles = 0;
	float end = 0;
	SoundBuffer sunBuff;
	Sound sunSFX;

	Text sun_count_text;
	Texture text_box_texture;
	Sprite text_box_sprite;

	Font font_main;

public:

	Sun()
	{
		sunTexture.loadFromFile("assets/Accessories/sun.png");
		sunSprite[0].setTextureRect(IntRect(0, 0, 26, 26));
		sunSprite[1].setTextureRect(IntRect(26, 0, 26, 26));
		sunSprite[0].setTexture(sunTexture);
		sunSprite[1].setTexture(sunTexture);
		sunSprite[0].setScale(3, 3);
		sunSprite[1].setScale(3, 3);

		sunBuff.loadFromFile("assets/Sounds/sun.ogg");
		sunSFX.setBuffer(sunBuff);

		font_main.loadFromFile("assets/Fonts/font_main.otf");


		sun_count_text.setFont(font_main);
		sun_count_text.setFillColor(Color::White);
		sun_count_text.setOutlineColor(Color::Black);
		sun_count_text.setOutlineThickness(5);
		sun_count_text.setCharacterSize(50);
		sun_count_text.setPosition(100, 100);

		text_box_texture.loadFromFile("assets/Accessories/text_box.png");
		text_box_sprite.setTexture(text_box_texture);
		text_box_sprite.setPosition(80, 70);
		text_box_sprite.setScale(0.3, 0.5);

	}

	void setSun(float x_, int limit)
	{
		end = limit;
		x = x_;

		sunSprite[0].setPosition(x_, y);
		sunSprite[1].setPosition(x_, y);
	}

	void setSun_collect(float x_, float y_)
	{
		y = y_;
		x = x_;

		sunSprite[0].setPosition(x_, y);
		sunSprite[1].setPosition(x_, y);
	}

	void draw_sun(RenderWindow& window, int end_)
	{
		if (sun_animation_clock.getElapsedTime().asMilliseconds() > 600)
		{
			sun_animation_clock.restart();
			animation_cycles += 1;
		}

		if (y < end_)
			y += 2.0f;

		if (animation_cycles > 1)
			animation_cycles = 0;


		sunSprite[animation_cycles].setPosition(x, y);
		window.draw(sunSprite[animation_cycles]);

	}

	void sun_drop_and_collect(RenderWindow& window, int& sun_count, int& sfx_volume, Clock& sun_clock)
	{

		if (
			Mouse::getPosition(window).x > x && Mouse::getPosition(window).x < x + 70 &&
			Mouse::getPosition(window).y > y && Mouse::getPosition(window).y < y + 70 &&
			Mouse::isButtonPressed(Mouse::Left)
			)
		{
			//maybe random "stuff" here as well
			sun_clock.restart();
			int x_drop = 500 + rand() % 1300;
			setSun_collect(x_drop, -50);
			sun_count += 25;

			sunSFX.setVolume(sfx_volume);
			sunSFX.play();
		}


		///////////////////////


		if (sun_clock.getElapsedTime().asSeconds() > 10)
		{
			draw_sun(window, 500);
		}


		if (sun_clock.getElapsedTime().asSeconds() > 18)
		{
			sun_clock.restart();
			int x_drop = 500 + rand() % 1300;
			setSun_collect(x_drop, -30);
		}

		write_sun(window, sun_count);

	}

	void write_sun(RenderWindow& window, int& sun_count)
	{
		std::string sun_string;
		sun_string = "SUN : " + std::to_string(sun_count);


		sun_count_text.setString(sun_string);

		window.draw(text_box_sprite);
		window.draw(sun_count_text);
	}

};

class Roster
{
	Texture RosterTex;
	Sprite RosterSprite;

	Pea_shooter_seedPacket p1;
	Pea2_shooter_seedPacket p2;
	wall_seedPacket p3;
	sun_flower_seed_packet p4;
	snow_shooter_seedPacket p5;
	fume_shooter_seedPacket p6;
	cattail_seedPacket p7;
	cherry_seedPacket p8;
	blover_seedPacket p9;

	int posX = 700;
	int posY = 200;

	//bool array will be passed
	// a total of 9 plants
	Sprite button;
	Texture buttonTexture;

public:
	int packet_count_check = 1;
	bool LETS_GOOOO = false;


	Roster()
	{
		RosterTex.loadFromFile("assets/Accessories/box.png");
		RosterSprite.setTexture(RosterTex);
		RosterSprite.setScale(1.3, 1.3);
		RosterSprite.setPosition(posX, posY);

		buttonTexture.loadFromFile("assets/Accessories/GO.png");
		button.setTexture(buttonTexture);
		button.setScale(3, 3);
		button.setPosition(1400, 900);

	}

	void draw_Roster(RenderWindow& window, bool* list_of_packs, int& sfx_volume, Sound& packSFX, bool& pack_sfx_help)
	{
		window.draw(RosterSprite);
		window.draw(button);

		if (Mouse::isButtonPressed(Mouse::Left)
			&& Mouse::getPosition().x > 1400 && Mouse::getPosition().x < 1600
			&& Mouse::getPosition().y > 900 && Mouse::getPosition().y < 1000
			&& packet_count_check == 6)
		{
			LETS_GOOOO = true;
		}

		int x = posX + 110;
		int y = posY + 250;
		p1.roster_exclusive(window, packet_count_check, x, y, list_of_packs, sfx_volume, packSFX, pack_sfx_help);

		x = posX + 310;
		y = posY + 250;
		p2.roster_exclusive(window, packet_count_check, x, y, list_of_packs, sfx_volume, packSFX, pack_sfx_help);

		x = posX + 510;
		y = posY + 250;
		p3.roster_exclusive(window, packet_count_check, x, y, list_of_packs, sfx_volume, packSFX, pack_sfx_help);

		x = posX + 110;
		y = posY + 400;
		p4.roster_exclusive(window, packet_count_check, x, y, list_of_packs, sfx_volume, packSFX, pack_sfx_help);

		x = posX + 310;
		y = posY + 400;
		p5.roster_exclusive(window, packet_count_check, x, y, list_of_packs, sfx_volume, packSFX, pack_sfx_help);

		x = posX + 510;
		y = posY + 400;
		p6.roster_exclusive(window, packet_count_check, x, y, list_of_packs, sfx_volume, packSFX, pack_sfx_help);

		x = posX + 110;
		y = posY + 550;
		p7.roster_exclusive(window, packet_count_check, x, y, list_of_packs, sfx_volume, packSFX, pack_sfx_help);

		x = posX + 310;
		y = posY + 550;
		p8.roster_exclusive(window, packet_count_check, x, y, list_of_packs, sfx_volume, packSFX, pack_sfx_help);

		x = posX + 510;
		y = posY + 550;
		p9.roster_exclusive(window, packet_count_check, x, y, list_of_packs, sfx_volume, packSFX, pack_sfx_help);

		pack_sfx_help = true;
	}




};

class Ghost_block
{
	Texture Ghost_texture;
	const float scale_x = 1.6;
	const float scale_y = 1.5;

public:
	Sprite block;

	Ghost_block()
	{
		Ghost_texture.loadFromFile("assets/backgrounds/ghost_block.png");
		block.setTexture(Ghost_texture);
		block.setScale(scale_x, scale_y);
	}

	//Functions:
	void gb_set_Tex(Texture& T)
	{
		block.setTexture(T);
		block.setScale(scale_x, scale_y);
	}

	void draw_ghost_block(RenderWindow& window, char& selected_identifier, const int& grid_block_size_x, const int& grid_start_point_x, const float& level_scale_x, const int& grid_block_size_y, const int& grid_start_point_y, const float& level_scale_y, char imported)
	{

		if (selected_identifier != imported)
		{
			for (int i = 0; i < 5; i += 1)
			{
				for (int j = 0; j < 9; j += 1)
				{

					if (Mouse::getPosition(window).x > grid_start_point_x + grid_block_size_x * level_scale_x * (j) && Mouse::getPosition(window).x < grid_start_point_x + grid_block_size_x * level_scale_x * (j + 1) &&
						Mouse::getPosition(window).y > 30 + grid_start_point_y + grid_block_size_y * level_scale_y * (i) && Mouse::getPosition(window).y < 30 + grid_start_point_y + grid_block_size_y * level_scale_y * (i + 1)
						)

					{
						int ghost_x = grid_start_point_x + grid_block_size_x * level_scale_x * (j);
						int ghost_y = 30 + grid_start_point_y + grid_block_size_y * level_scale_y * (i);

						block.setColor(Color(255, 255, 255, 190));
						block.setPosition(ghost_x, ghost_y);
						window.draw(block);

					}

				}
			}
		}
	}
};

class Shovel
{
	Sprite shovelSprite;
	Texture shovelTexture;
	Ghost_block gb;
	Texture T_gb;
	bool selected = false;

	SoundBuffer shBuff;
	Sound shSFX;
	bool sfx_help = true;

public:

	Shovel()
	{
		//load new texture
		T_gb.loadFromFile("assets/backgrounds/shovel_block.png");
		gb.gb_set_Tex(T_gb);
		shovelTexture.loadFromFile("assets/Accessories/shovel.png");
		shovelSprite.setTexture(shovelTexture);
		shovelSprite.setScale(0.15, 0.15);
		shovelSprite.setPosition(300, 900);

		shBuff.loadFromFile("assets/Sounds/shovel.ogg");
		shSFX.setBuffer(shBuff);


	}

	void draw_shovel(RenderWindow& window, char** Game_grid, char& selected_identifier, const int& grid_block_size_x, const int& grid_start_point_x, const float& level_scale_x, const int& grid_block_size_y, const int& grid_start_point_y, const float& level_scale_y, int& sfx_volume, PLANTS& allPlants)
	{

		if (
			Mouse::getPosition(window).x > 300 && Mouse::getPosition(window).x < 450 &&
			Mouse::getPosition(window).y > 900 && Mouse::getPosition(window).y < 1050 &&
			Mouse::isButtonPressed(Mouse::Left) && sfx_help
			)
		{
			shSFX.setVolume(sfx_volume);
			shSFX.play();
			sfx_help = false;
			selected = true;
		}

		if (selected)
		{
			bool exit = false;
			gb.draw_ghost_block(window, selected_identifier, grid_block_size_x, grid_start_point_x, level_scale_x, grid_block_size_y, grid_start_point_y, level_scale_y, '6');

			for (int i = 0; i < 5; i += 1)
			{
				for (int j = 0; j < 9; j += 1)
				{

					if (
						Mouse::getPosition(window).x > grid_start_point_x + grid_block_size_x * level_scale_x * (j) && Mouse::getPosition(window).x < grid_start_point_x + grid_block_size_x * level_scale_x * (j + 1) &&
						Mouse::getPosition(window).y > 30 + grid_start_point_y + grid_block_size_y * level_scale_y * (i) && Mouse::getPosition(window).y < 30 + grid_start_point_y + grid_block_size_y * level_scale_y * (i + 1) &&
						Mouse::isButtonPressed(Mouse::Left)
						)
					{
						shSFX.setVolume(sfx_volume);
						shSFX.play();
						sfx_help = true;
						selected = false;


						for (int n = 0; n < 45; n += 1)
						{

							if (
								(allPlants.testPlant[n].position_x == grid_start_point_x + grid_block_size_x * level_scale_x * (j)) &&
								(allPlants.testPlant[n].position_y == 30 + grid_start_point_y + grid_block_size_y * level_scale_y * (i))
								&& Game_grid[i][j] == 'P'
								)
							{
								Game_grid[i][j] = 'Z';
								allPlants.testPlant[n].end_peaShooter();
								exit = true;
								break;
							}


							else if (
								(allPlants.repeater[n].position_x == grid_start_point_x + grid_block_size_x * level_scale_x * (j)) &&
								(allPlants.repeater[n].position_y == 30 + grid_start_point_y + grid_block_size_y * level_scale_y * (i))
								&& Game_grid[i][j] == 'R'
								)
							{
								Game_grid[i][j] = 'Z';
								allPlants.repeater[n].end_peaShooter2();
								exit = true;
								break;
							}



							else if (
								(allPlants.sunflowers[n].position_x == grid_start_point_x + grid_block_size_x * level_scale_x * (j)) &&
								(allPlants.sunflowers[n].position_y == 30 + grid_start_point_y + grid_block_size_y * level_scale_y * (i))
								&& Game_grid[i][j] == 'S'
								)
							{
								Game_grid[i][j] = 'Z';
								allPlants.sunflowers[n].end_sunflower();
								exit = true;
								break;
							}

							else if (
								(allPlants.cats[n].position_x == grid_start_point_x + grid_block_size_x * level_scale_x * (j)) &&
								(allPlants.cats[n].position_y == 30 + grid_start_point_y + grid_block_size_y * level_scale_y * (i))
								&& Game_grid[i][j] == 'T'
								)
							{
								Game_grid[i][j] = 'Z';
								allPlants.cats[n].end_peaShooter();
								exit = true;
								break;
							}


							else if (
								(allPlants.wallnuts[n].position_x == grid_start_point_x + grid_block_size_x * level_scale_x * (j)) &&
								(allPlants.wallnuts[n].position_y == 30 + grid_start_point_y + grid_block_size_y * level_scale_y * (i))
								&& Game_grid[i][j] == 'W'
								)
							{
								Game_grid[i][j] = 'Z';
								allPlants.wallnuts[n].end_wallnut();
								exit = true;
								break;
							}

							else if (
								(allPlants.snowPlant[n].position_x == grid_start_point_x + grid_block_size_x * level_scale_x * (j)) &&
								(allPlants.snowPlant[n].position_y == 30 + grid_start_point_y + grid_block_size_y * level_scale_y * (i))
								&& Game_grid[i][j] == 'N'
								)
							{
								Game_grid[i][j] = 'Z';
								allPlants.snowPlant[n].end_peaShooter();
								exit = true;
								break;
							}

							else if (
								(allPlants.fumePlant[n].position_x == grid_start_point_x + grid_block_size_x * level_scale_x * (j)) &&
								(allPlants.fumePlant[n].position_y == 30 + grid_start_point_y + grid_block_size_y * level_scale_y * (i))
								&& Game_grid[i][j] == 'F'
								)
							{
								Game_grid[i][j] = 'Z';
								allPlants.fumePlant[n].end_peaShooter();
								exit = true;
								break;
							}



						}
					}

				}if (exit)break;
			}

		}


		window.draw(shovelSprite);
	}
};

class Mower
{
	Clock mower_clock;
	Sprite* mow;
	Texture mow_tex;
	int no_of_sprites = 17;
	int cycles = 0;
	SoundBuffer mowBuff;
	Sound mowSFX;
	bool sfx_help = true;
public:

	int row_no = -1;
	int position_x = 380;
	bool isActivate = false;

	Mower()
	{
		mow_tex.loadFromFile("assets/Accessories/mow.png");
		mow = new Sprite[no_of_sprites];


		float x_factor = 350 / 5;
		float y_factor = 228 / 4;

		int n = 0;

		for (int i = 0; i < 4; i += 1)
		{
			for (int j = 0; j < 5; j += 1)
			{
				if (n == no_of_sprites)
					break;

				mow[n].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				mow[n].setTexture(mow_tex);
				mow[n].setScale(1.5, 1.5);
				n += 1;
			}
			if (n == no_of_sprites)
				break;
		}

		mowBuff.loadFromFile("assets/Sounds/mow.ogg");
		mowSFX.setBuffer(mowBuff);

	}


	void draw_mower(RenderWindow& window, int row, int& sfx_volume)
	{

		if (isActivate && position_x <= 1900)
		{
			if (sfx_help)
			{
				mowSFX.setVolume(sfx_volume);
				mowSFX.play();
				sfx_help = false;
			}


			position_x += 7.5f;
		}
		if (position_x > 1900)
		{
			isActivate = false;
			position_x = -200;
		}


		row_no = row;
		if (mower_clock.getElapsedTime().asMilliseconds() > 100)
		{
			mower_clock.restart();
			cycles += 1;
		}


		if (cycles >= no_of_sprites)
			cycles = 0;


		mow[cycles].setPosition(position_x, row * 160 + 230);

		if (isActivate)
			window.draw(mow[cycles]);

		else
		{
			mow[0].setPosition(position_x, row * 160 + 230);
			window.draw(mow[0]);
		}

	}
};

class Wave
{
	Sprite w1;
	Sprite w2;
	Sprite w3;

	Texture w1T;
	Texture w2T;
	Texture w3T;

	bool winBool = true;

	Sound approach;
	SoundBuffer approachBuff;

	Sound win;
	SoundBuffer winBuff;


public:
	Wave()
	{
		w1T.loadFromFile("assets/Accessories/w1.png");
		w2T.loadFromFile("assets/Accessories/w2.png");
		w3T.loadFromFile("assets/Accessories/w3.png");

		w1.setTexture(w1T);
		w2.setTexture(w2T);
		w3.setTexture(w3T);

		w1.setScale(6, 6);
		w2.setScale(6, 6);
		w3.setScale(6, 6);

		w1.setPosition(680, 400);
		w2.setPosition(680, 400);
		w3.setPosition(680, 400);

		approachBuff.loadFromFile("assets/Sounds/OoOoOo.ogg");
		approach.setBuffer(approachBuff);

		winBuff.loadFromFile("assets/Sounds/win.ogg");
		win.setBuffer(winBuff);

	}


	void zombie_waves(RenderWindow& window, Clock& main_clock, int& sfxVolume)
	{

		if (main_clock.getElapsedTime().asSeconds() > 8 && main_clock.getElapsedTime().asSeconds() < 12)
			window.draw(w1);

		else if (main_clock.getElapsedTime().asSeconds() > 40 && main_clock.getElapsedTime().asSeconds() < 44)
			window.draw(w2);

		else if (main_clock.getElapsedTime().asSeconds() > 70 && main_clock.getElapsedTime().asSeconds() < 74)
			window.draw(w3);

		if (
			(main_clock.getElapsedTime().asSeconds() >= 8 && main_clock.getElapsedTime().asSeconds() < 8.2) ||
			(main_clock.getElapsedTime().asSeconds() >= 40 && main_clock.getElapsedTime().asSeconds() < 40.2) ||
			(main_clock.getElapsedTime().asSeconds() >= 70 && main_clock.getElapsedTime().asSeconds() < 70.2)
			)
		{
			approach.setVolume(sfxVolume);
			approach.play();
		}

	}

	void win_func(int& sfxVolume)
	{
		if (winBool)
		{
			winBool = false;
			win.setVolume(sfxVolume);
			win.play();
		}

	}



};

class hearts
{
	Sprite heart[2];
	Texture heartTex;

public:
	hearts()
	{
		heartTex.loadFromFile("assets/Accessories/heart.png");
		heart[0].setTexture(heartTex);
		heart[1].setTexture(heartTex);
		heart[0].setScale(0.6, 0.6);
		heart[1].setScale(0.6, 0.6);
		heart[0].setPosition(950, 50);
		heart[1].setPosition(1000, 50);
	}

	void draw(RenderWindow& window, bool* heartBool)
	{
		if (heartBool[0])
			window.draw(heart[0]);

		if (heartBool[1])
			window.draw(heart[1]);

	}


};

class GameOver
{

	Texture over;
	Sprite overSprite[2];
	Clock over_clock;
	Clock animate;
	int cycle = 0;
	bool started = false;

public:

	GameOver()
	{
		over.loadFromFile("assets/Accessories/game_over.png");
		overSprite[0].setTexture(over);
		overSprite[1].setTexture(over);
		overSprite[0].setTextureRect(IntRect(0, 0, 190, 91));
		overSprite[1].setTextureRect(IntRect(195, 0, 190, 91));
		overSprite[0].setScale(3.5f, 3.5f);
		overSprite[1].setScale(3.5f, 3.5f);
	}

	void Over_display(RenderWindow& window, int& level_screen)
	{
		if (!started)
		{
			started = true;
			over_clock.restart();
			animate.restart();
			cycle = 0;
		}

		if (over_clock.getElapsedTime().asSeconds() >= 4.0f)
		{
			level_screen = 0;
			started = false;
			return;
		}

		if (animate.getElapsedTime().asMilliseconds() >= 400)
		{
			animate.restart();
			cycle = (cycle + 1) % 2;
		}

		overSprite[cycle].setPosition(627.5f, 380.75f);
		window.draw(overSprite[cycle]);
	}

};
