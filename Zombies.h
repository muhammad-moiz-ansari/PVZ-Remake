#pragma once
using namespace sf;



//////////////////////////
//					    //
//     Basic Zombie     //
//					    //
//////////////////////////

class BasicZombie
{
public:
	//10 shots for 20 health
	int health = 10;

	bool cherry_burn = false;
	bool scoreAwarded = false;

	Texture walkTex;
	Texture walkTex_2;
	Texture eatTex;
	Texture eatTex_2;
	Texture noHeadTex;
	Texture headTex;

	Sprite head;
	Sprite arm;


	int walk_sprites = 7;
	int walk_rows = 1;
	int walk_cols = 7;
	int walk_height = 54;
	int walk_width_1 = 350;
	int walk_width_2 = 315;
	int eat_sprites = 7;
	int eat_rows = 1;
	int eat_cols = 7;
	int eat_height = 51;
	int eat_width = 315;
	int nohead_sprites = 9;

	int noHead_cycles = 0;
	int walk_animation_cycles = 0;
	int eat_animation_cycles = 0;

	Clock walk_animation_clock;
	Clock eat_animation_clock;

	float zombie_scale = 4;
	float walk_speed = 0.4f;

	int grid_block_size_y = 98;
	float position_x = 2020;
	float position_y = 0;
	float zombie_to_level_scale = 1.7;
	int grid_start_point_y = 150;


	Clock drop_clock;
	float row_number = -1;

	SharedSoundBuffer hitBuff;
	SharedSound hitSFX;

	SharedSoundBuffer deadBuff;
	SharedSound deadSFX;

	SharedSoundBuffer voiceBuff[4];
	SharedSound voiceSFX[4];

	SharedSoundBuffer eatBuff;
	SharedSound eatSFX;
	bool sfx_help = true;
	bool isEating = false;
	Clock eatSFX_clock;
	int voice_regulator = 0;
	int head_x = 100;
	int head_y = 100;

public:

	Sprite* walk;
	Sprite* eat;
	//for no arm
	Sprite* walk_2;
	Sprite* eat_2;
	Sprite* noHead;
	bool nearest = false;

	Sprite burnSprites[2];
	Texture burnTexture;

	BasicZombie()
	{

		/////////////////////////
		walkTex.loadFromFile("assets/Zombies/basic_walk.png");

		walk = new Sprite[walk_sprites];


		int y_factor = walk_height / walk_rows;
		int x_factor = walk_width_1 / walk_cols;


		for (int i = 0; i < walk_rows; i += 1)
		{
			for (int j = 0; j < walk_cols; j += 1)
			{

				walk[j].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				walk[j].setTexture(walkTex);
				walk[j].setScale(zombie_scale, zombie_scale);

			}
		}

		//////////////////////////////////////////////

		walkTex_2.loadFromFile("assets/Zombies/basic_walk2.png");

		walk_2 = new Sprite[walk_sprites];


		y_factor = walk_height / walk_rows;
		x_factor = walk_width_2 / walk_cols;


		for (int i = 0; i < walk_rows; i += 1)
		{
			for (int j = 0; j < walk_cols; j += 1)
			{

				walk_2[j].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				walk_2[j].setTexture(walkTex_2);
				walk_2[j].setScale(zombie_scale, zombie_scale);

			}
		}


		headTex.loadFromFile("assets/Zombies/basic_head.png");
		head.setTexture(headTex);
		head.setScale(zombie_scale, zombie_scale);

		//////////////////////////////////////////////////////////////

		eatTex.loadFromFile("assets/Zombies/eat.png");

		eat = new Sprite[walk_sprites];


		y_factor = eat_height / walk_rows;
		x_factor = eat_width / walk_cols;


		for (int i = 0; i < walk_rows; i += 1)
		{
			for (int j = 0; j < walk_cols; j += 1)
			{

				eat[j].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				eat[j].setTexture(eatTex);
				eat[j].setScale(zombie_scale, zombie_scale);

			}
		}

		//////////////////////////////////////////////////////////////

		eatTex_2.loadFromFile("assets/Zombies/eat2.png");

		eat_2 = new Sprite[walk_sprites];


		y_factor = eat_height / walk_rows;
		x_factor = eat_width / walk_cols;


		for (int i = 0; i < walk_rows; i += 1)
		{
			for (int j = 0; j < walk_cols; j += 1)
			{

				eat_2[j].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				eat_2[j].setTexture(eatTex_2);
				eat_2[j].setScale(zombie_scale, zombie_scale);

			}
		}

		//////////////////////////////////////////////////////////////

		noHeadTex.loadFromFile("assets/Zombies/headless.png");

		noHead = new Sprite[9];


		y_factor = 35 / 1;
		x_factor = 460 / 9;


		for (int i = 0; i < 1; i += 1)
		{
			for (int j = 0; j < 9; j += 1)
			{

				noHead[j].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				noHead[j].setTexture(noHeadTex);
				noHead[j].setScale(zombie_scale, zombie_scale);

			}
		}

		burnTexture.loadFromFile("assets/Zombies/burn.png");
		burnSprites[0].setTextureRect(IntRect(0, 0, 29, 49));
		burnSprites[1].setTextureRect(IntRect(29, 0, 29, 49));
		burnSprites[0].setTexture(burnTexture);
		burnSprites[1].setTexture(burnTexture);

		burnSprites[0].setScale(zombie_scale, zombie_scale);
		burnSprites[1].setScale(zombie_scale, zombie_scale);


		///////////////////////////////////////////////////////////////

		hitBuff.loadFromFile("assets/Sounds/peaHit.ogg");
		hitSFX.setBuffer(hitBuff);

		deadBuff.loadFromFile("assets/Sounds/death.ogg");
		deadSFX.setBuffer(deadBuff);

		eatBuff.loadFromFile("assets/Sounds/eat.ogg");
		eatSFX.setBuffer(eatBuff);

		voiceBuff[0].loadFromFile("assets/Sounds/voice1.ogg");
		voiceSFX[0].setBuffer(voiceBuff[0]);

		voiceBuff[1].loadFromFile("assets/Sounds/voice2.ogg");
		voiceSFX[1].setBuffer(voiceBuff[1]);

		voiceBuff[2].loadFromFile("assets/Sounds/voice3.ogg");
		voiceSFX[2].setBuffer(voiceBuff[2]);

		voiceBuff[3].loadFromFile("assets/Sounds/voice4.ogg");
		voiceSFX[3].setBuffer(voiceBuff[3]);

	}

	void groans(int& sfx_volume)
	{
		int voice_random_multiple = rand() % 5 + 1;


		if (eatSFX_clock.getElapsedTime().asSeconds() > 4 * voice_random_multiple)

		{
			eatSFX_clock.restart();
			voiceSFX[voice_regulator].setVolume(sfx_volume);
			voiceSFX[voice_regulator].play();
			voice_regulator += 1;

			if (voice_regulator > 3)
				voice_regulator = 0;
		}

	}

	void draw_zombie_basic(RenderWindow& window, float grid_position_y, int& sfx_volume)
	{

		row_number = grid_position_y;

		if (position_x >= 2100)
			health = -2;

		if (health > 0)
		{
			if (!isEating)
			{
				//				std::cout << "Not eating\n";
								//voices function
				groans(sfx_volume);

				position_y = grid_start_point_y + grid_block_size_y * grid_position_y * zombie_to_level_scale;

				if (walk_animation_clock.getElapsedTime().asMilliseconds() > 300)
				{
					walk_animation_clock.restart();
					walk_animation_cycles += 1;
				}


				if (walk_animation_cycles >= walk_sprites)
					walk_animation_cycles = 0;

				position_x -= walk_speed;

				if (health >= 5)
				{
					walk[walk_animation_cycles].setPosition(position_x, position_y - 20);
					window.draw(walk[walk_animation_cycles]);
				}

				else if (health < 5)
				{
					walk_2[walk_animation_cycles].setPosition(position_x, position_y - 20);
					window.draw(walk_2[walk_animation_cycles]);
				}
				drop_clock.restart();
				head_x = position_x;
				head_y = position_y;

			}

			else if (isEating)
			{

				if (eatSFX_clock.getElapsedTime().asSeconds() > 0.9)
				{
					eatSFX.setVolume(sfx_volume);
					eatSFX.play();
					eatSFX_clock.restart();
				}



				if (eat_animation_clock.getElapsedTime().asMilliseconds() > 100)
				{
					eat_animation_clock.restart();
					eat_animation_cycles += 1;
				}


				if (eat_animation_cycles >= walk_sprites)
					eat_animation_cycles = 0;

				if (health >= 5)
				{
					eat[eat_animation_cycles].setPosition(position_x, position_y - 20);
					window.draw(eat[eat_animation_cycles]);
				}

				else
				{
					eat_2[eat_animation_cycles].setPosition(position_x, position_y - 20);
					window.draw(eat_2[eat_animation_cycles]);
				}

				drop_clock.restart();
				head_x = position_x;
				head_y = position_y;

			}
		}
		else if (health <= 0 && cherry_burn)
		{
			burn(window);
		}

		else if (health <= 0)
		{
			head_drop_animation(window);
		}

	}

	void head_drop_animation(RenderWindow& window)
	{


		if (drop_clock.getElapsedTime().asSeconds() < 5)
		{
			if (drop_clock.getElapsedTime().asSeconds() < 0.5)
			{
				head_x += 0.4;
				head_y += 0.4;
				head.setPosition(head_x, head_y - 20);

			}

			////////////////


			if (eat_animation_clock.getElapsedTime().asMilliseconds() > 150)
			{
				eat_animation_clock.restart();
				noHead_cycles += 1;
			}


			if (noHead_cycles >= nohead_sprites)
				noHead_cycles = nohead_sprites - 1;

			////////////////


			noHead[noHead_cycles].setPosition(position_x - 20, position_y + 25);
			window.draw(noHead[noHead_cycles]);

			window.draw(head);
		}

	}

	void burn(RenderWindow& window)
	{

		if (drop_clock.getElapsedTime().asSeconds() < 3)
		{
			if (eat_animation_clock.getElapsedTime().asSeconds() > 1.5)
			{
				eat_animation_clock.restart();
				noHead_cycles += 1;
			}


			if (noHead_cycles >= 2)
				noHead_cycles = 1;

			////////////////


			burnSprites[noHead_cycles].setPosition(position_x, position_y - 20);
			window.draw(burnSprites[noHead_cycles]);

		}
	}


	static void rebuildSpriteSheet(Sprite*& arr, int count, const Texture& tex, int height, int rows, int width, int cols, float scale)
	{
		delete[] arr;
		arr = new Sprite[count];
		int y_factor = height / rows;
		int x_factor = width / cols;
		int idx = 0;
		for (int i = 0; i < rows && idx < count; i += 1)
		{
			for (int j = 0; j < cols && idx < count; j += 1)
			{
				arr[idx].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				arr[idx].setTexture(tex);
				arr[idx].setScale(scale, scale);
				idx += 1;
			}
		}
	}

	virtual ~BasicZombie()
	{
		delete[] walk;
		delete[] walk_2;
		delete[] eat;
		delete[] eat_2;
		delete[] noHead;
	}
};

class FootballZombie
{
public:
	//10 shots for 20 health
	int health = 30;

	bool cherry_burn = false;
	bool scoreAwarded = false;

	Texture walkTex;
	Texture walkTex_2;
	Texture eatTex;
	Texture eatTex_2;
	Texture noHeadTex;
	Texture headTex;

	Sprite head;
	Sprite arm;


	int walk_sprites = 8;
	int eat_sprites = 6;

	int noHead_cycles = 0;
	int walk_animation_cycles = 0;
	int eat_animation_cycles = 0;

	Clock walk_animation_clock;
	Clock eat_animation_clock;

	float zombie_scale = 3.3;
	float walk_speed = 1.5f;

	int grid_block_size_y = 98;
	float position_x = 2020;
	float position_y = 0;
	float zombie_to_level_scale = 1.7;
	int grid_start_point_y = 150;


	Clock drop_clock;
	float row_number = -1;

	SharedSoundBuffer hitBuff;
	SharedSound hitSFX;

	SharedSoundBuffer deadBuff;
	SharedSound deadSFX;

	SharedSoundBuffer voiceBuff[4];
	SharedSound voiceSFX[4];

	SharedSoundBuffer eatBuff;
	SharedSound eatSFX;
	bool sfx_help = true;
	bool isEating = false;
	Clock eatSFX_clock;
	int voice_regulator = 0;
	int head_x = 100;
	int head_y = 100;
	Texture jumpTex;

	Clock main_clock;

public:

	Sprite* walk;
	Sprite* eat;
	//for no arm
	Sprite* walk_2;
	Sprite* eat_2;
	Sprite* noHead;
	Sprite jump;

	bool inAir = true;
	bool nearest = false;

	Sprite burnSprites[2];
	Texture burnTexture;

	FootballZombie()
	{

		/////////////////////////

		walkTex.loadFromFile("assets/Zombies/walkF.png");

		walk = new Sprite[walk_sprites];


		int y_factor = 57 / 1;
		int x_factor = 512 / 8;


		for (int i = 0; i < 1; i += 1)
		{
			for (int j = 0; j < 8; j += 1)
			{

				walk[j].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				walk[j].setTexture(walkTex);
				walk[j].setScale(zombie_scale, zombie_scale);

			}
		}

		//////////////////////////////////////////////

		walkTex_2.loadFromFile("assets/Zombies/walk2F.png");

		walk_2 = new Sprite[walk_sprites];


		y_factor = 55 / 1;
		x_factor = 499 / 8;


		for (int i = 0; i < 1; i += 1)
		{
			for (int j = 0; j < 8; j += 1)
			{

				walk_2[j].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				walk_2[j].setTexture(walkTex_2);
				walk_2[j].setScale(zombie_scale, zombie_scale);

			}
		}


		headTex.loadFromFile("assets/Zombies/basic_head.png");
		head.setTexture(headTex);
		head.setScale(-1 * zombie_scale, zombie_scale);

		jumpTex.loadFromFile("assets/Zombies/jumpF.png");
		jump.setTexture(jumpTex);
		jump.setScale(zombie_scale, zombie_scale);


		//////////////////////////////////////////////////////////////

		eatTex.loadFromFile("assets/Zombies/eatF.png");

		eat = new Sprite[eat_sprites];


		y_factor = 56 / 1;
		x_factor = 380 / 6;


		for (int i = 0; i < 1; i += 1)
		{
			for (int j = 0; j < 6; j += 1)
			{

				eat[j].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				eat[j].setTexture(eatTex);
				eat[j].setScale(zombie_scale, zombie_scale);

			}
		}

		//////////////////////////////////////////////////////////////

		eatTex_2.loadFromFile("assets/Zombies/eat2F.png");

		eat_2 = new Sprite[eat_sprites];


		y_factor = 55 / 1;
		x_factor = 370 / 6;


		for (int i = 0; i < 1; i += 1)
		{
			for (int j = 0; j < 6; j += 1)
			{

				eat_2[j].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				eat_2[j].setTexture(eatTex_2);
				eat_2[j].setScale(zombie_scale, zombie_scale);

			}
		}

		//////////////////////////////////////////////////////////////

		noHeadTex.loadFromFile("assets/Zombies/headlessF.png");

		noHead = new Sprite[7];


		y_factor = 46 / 1;
		x_factor = 483 / 7;


		for (int i = 0; i < 1; i += 1)
		{
			for (int j = 0; j < 7; j += 1)
			{

				noHead[j].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				noHead[j].setTexture(noHeadTex);
				noHead[j].setScale(zombie_scale, zombie_scale);

			}
		}


		burnTexture.loadFromFile("assets/Zombies/burn.png");
		burnSprites[0].setTextureRect(IntRect(0, 0, 29, 49));
		burnSprites[1].setTextureRect(IntRect(29, 0, 29, 49));
		burnSprites[0].setTexture(burnTexture);
		burnSprites[1].setTexture(burnTexture);

		burnSprites[0].setScale(zombie_scale, zombie_scale);
		burnSprites[1].setScale(zombie_scale, zombie_scale);


		///////////////////////////////////////////////////////////////

		hitBuff.loadFromFile("assets/Sounds/peaHit.ogg");
		hitSFX.setBuffer(hitBuff);

		deadBuff.loadFromFile("assets/Sounds/death.ogg");
		deadSFX.setBuffer(deadBuff);

		eatBuff.loadFromFile("assets/Sounds/eat.ogg");
		eatSFX.setBuffer(eatBuff);

		voiceBuff[0].loadFromFile("assets/Sounds/voice1.ogg");
		voiceSFX[0].setBuffer(voiceBuff[0]);

		voiceBuff[1].loadFromFile("assets/Sounds/voice2.ogg");
		voiceSFX[1].setBuffer(voiceBuff[1]);

		voiceBuff[2].loadFromFile("assets/Sounds/voice3.ogg");
		voiceSFX[2].setBuffer(voiceBuff[2]);

		voiceBuff[3].loadFromFile("assets/Sounds/voice4.ogg");
		voiceSFX[3].setBuffer(voiceBuff[3]);

	}

	void groans(int& sfx_volume)
	{
		int voice_random_multiple = rand() % 5 + 1;


		if (eatSFX_clock.getElapsedTime().asSeconds() > 4 * voice_random_multiple)
		{
			eatSFX_clock.restart();
			voiceSFX[voice_regulator].setVolume(sfx_volume);
			voiceSFX[voice_regulator].play();
			voice_regulator += 1;

			if (voice_regulator > 3)
				voice_regulator = 0;
		}

	}

	void draw_zombie_basic(RenderWindow& window, float grid_position_y, int& sfx_volume)
	{

		row_number = grid_position_y;

		if (position_x >= 2100)
			health = -2;


		if (health > 0)
		{

			inAir = false;
			if (main_clock.getElapsedTime().asSeconds() <= 1)
			{

				inAir = true;
				if (main_clock.getElapsedTime().asMilliseconds() <= 100)
				{
					position_y = grid_start_point_y + grid_block_size_y * grid_position_y * zombie_to_level_scale;
				}
				if (main_clock.getElapsedTime().asSeconds() <= 0.45)
				{
					position_y -= 0.3;
				}

				position_x -= 1.8;

				if (main_clock.getElapsedTime().asSeconds() > 0.45)
				{
					position_y += 0.4;
				}

				jump.setPosition(position_x - 100, position_y - 40);
				window.draw(jump);
			}




			else if (!isEating)
			{
				//				std::cout << "Not eating\n";
								//voices function
				groans(sfx_volume);
				position_y = grid_start_point_y + grid_block_size_y * grid_position_y * zombie_to_level_scale;


				if (walk_animation_clock.getElapsedTime().asMilliseconds() > 150)
				{
					walk_animation_clock.restart();
					walk_animation_cycles += 1;
				}


				if (walk_animation_cycles >= walk_sprites)
					walk_animation_cycles = 0;

				position_x -= walk_speed;

				if (health >= 15)
				{
					walk[walk_animation_cycles].setPosition(position_x - 10, position_y - 20);
					window.draw(walk[walk_animation_cycles]);
				}

				else if (health < 15)
				{
					walk_2[walk_animation_cycles].setPosition(position_x - 10, position_y - 20);
					window.draw(walk_2[walk_animation_cycles]);
				}
				drop_clock.restart();
				head_x = position_x;
				head_y = position_y;

			}

			else if (isEating)
			{

				if (eatSFX_clock.getElapsedTime().asSeconds() > 0.9)
				{
					eatSFX.setVolume(sfx_volume);
					eatSFX.play();
					eatSFX_clock.restart();
				}



				if (eat_animation_clock.getElapsedTime().asMilliseconds() > 150)
				{
					eat_animation_clock.restart();
					eat_animation_cycles += 1;
				}


				if (eat_animation_cycles >= eat_sprites)
					eat_animation_cycles = 0;

				if (health >= 5)
				{
					eat[eat_animation_cycles].setPosition(position_x - 10, position_y - 20);
					window.draw(eat[eat_animation_cycles]);
				}

				else
				{
					eat_2[eat_animation_cycles].setPosition(position_x - 10, position_y - 20);
					window.draw(eat_2[eat_animation_cycles]);
				}

				drop_clock.restart();
				head_x = position_x;
				head_y = position_y;

			}
		}
		else if (health <= 0 && cherry_burn)
		{
			burn(window);
		}

		else if (health <= 0)
		{
			head_drop_animation(window);
		}

	}


	void burn(RenderWindow& window)
	{

		if (drop_clock.getElapsedTime().asSeconds() < 3)
		{
			if (eat_animation_clock.getElapsedTime().asSeconds() > 1.5)
			{
				eat_animation_clock.restart();
				noHead_cycles += 1;
			}


			if (noHead_cycles >= 2)
				noHead_cycles = 1;

			////////////////


			burnSprites[noHead_cycles].setPosition(position_x, position_y - 20);
			window.draw(burnSprites[noHead_cycles]);

		}
	}

	void head_drop_animation(RenderWindow& window)
	{


		if (drop_clock.getElapsedTime().asSeconds() < 5)
		{
			if (drop_clock.getElapsedTime().asSeconds() < 0.5)
			{
				head_x -= 0.4;
				head_y -= 0.4;
				head.setPosition(head_x, head_y - 20);

			}

			////////////////


			if (eat_animation_clock.getElapsedTime().asMilliseconds() > 150)
			{
				eat_animation_clock.restart();
				noHead_cycles += 1;
			}


			if (noHead_cycles >= 7)
				noHead_cycles = 6;

			////////////////


			noHead[noHead_cycles].setPosition(position_x - 20, position_y + 25);
			window.draw(noHead[noHead_cycles]);

			window.draw(head);
		}

	}

	~FootballZombie()
	{
		delete[] walk;
		delete[] walk_2;
		delete[] eat;
		delete[] eat_2;
		delete[] noHead;
	}
};

class FlyingZombie
{
public:
	//10 shots for 20 health
	int health = 20;

	bool cherry_burn = false;
	bool scoreAwarded = false;
	bool inAir = true;

	Texture walkTex;



	int walk_sprites = 10;
	int walk_rows = 1;
	int walk_cols = 10;
	int walk_height = 57;
	int walk_width = 345;

	int noHead_cycles = 0;
	int walk_animation_cycles = 0;

	Clock walk_animation_clock;
	Clock eat_animation_clock;

	float zombie_scale = 4;
	float walk_speed = 0.4f;

	int grid_block_size_y = 98;
	float position_x = 2020;
	float position_y = 0;
	float zombie_to_level_scale = 1.7;
	int grid_start_point_y = 150;


	Clock drop_clock;
	float row_number = -1;

	SharedSoundBuffer hitBuff;
	SharedSound hitSFX;

	SharedSoundBuffer deadBuff;
	SharedSound deadSFX;

	SharedSoundBuffer voiceBuff[4];
	SharedSound voiceSFX[4];

	SharedSoundBuffer eatBuff;
	SharedSound eatSFX;
	bool sfx_help = true;

	Clock eatSFX_clock;
	int voice_regulator = 0;

public:

	Sprite* walk;

	Sprite burnSprites[2];
	Texture burnTexture;

	FlyingZombie()
	{

		/////////////////////////
		walkTex.loadFromFile("assets/Zombies/fly.png");

		walk = new Sprite[walk_sprites];


		int y_factor = walk_height / walk_rows;
		int x_factor = walk_width / walk_cols;


		for (int i = 0; i < walk_rows; i += 1)
		{
			for (int j = 0; j < walk_cols; j += 1)
			{

				walk[j].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				walk[j].setTexture(walkTex);
				walk[j].setScale(zombie_scale, zombie_scale);

			}
		}


		burnTexture.loadFromFile("assets/Zombies/burn.png");
		burnSprites[0].setTextureRect(IntRect(0, 0, 29, 49));
		burnSprites[1].setTextureRect(IntRect(29, 0, 29, 49));
		burnSprites[0].setTexture(burnTexture);
		burnSprites[1].setTexture(burnTexture);

		burnSprites[0].setScale(zombie_scale, zombie_scale);
		burnSprites[1].setScale(zombie_scale, zombie_scale);


		///////////////////////////////////////////////////////////////

		hitBuff.loadFromFile("assets/Sounds/peaHit.ogg");
		hitSFX.setBuffer(hitBuff);

		deadBuff.loadFromFile("assets/Sounds/death.ogg");
		deadSFX.setBuffer(deadBuff);

		eatBuff.loadFromFile("assets/Sounds/eat.ogg");
		eatSFX.setBuffer(eatBuff);

		voiceBuff[0].loadFromFile("assets/Sounds/voice1.ogg");
		voiceSFX[0].setBuffer(voiceBuff[0]);

		voiceBuff[1].loadFromFile("assets/Sounds/voice2.ogg");
		voiceSFX[1].setBuffer(voiceBuff[1]);

		voiceBuff[2].loadFromFile("assets/Sounds/voice3.ogg");
		voiceSFX[2].setBuffer(voiceBuff[2]);

		voiceBuff[3].loadFromFile("assets/Sounds/voice4.ogg");
		voiceSFX[3].setBuffer(voiceBuff[3]);

	}

	void groans(int& sfx_volume)
	{
		int voice_random_multiple = rand() % 5 + 1;


		if (eatSFX_clock.getElapsedTime().asSeconds() > 4 * voice_random_multiple)

		{
			eatSFX_clock.restart();
			voiceSFX[voice_regulator].setVolume(sfx_volume);
			voiceSFX[voice_regulator].play();
			voice_regulator += 1;

			if (voice_regulator > 3)
				voice_regulator = 0;
		}

	}

	void draw_zombie_basic(RenderWindow& window, float grid_position_y, int& sfx_volume)
	{

		row_number = grid_position_y;

		if (position_x > 2020)
			health = -2;

		if (health > 0)
		{
			//				std::cout << "Not eating\n";
							//voices function
			groans(sfx_volume);

			position_y = grid_start_point_y + grid_block_size_y * grid_position_y * zombie_to_level_scale;

			if (walk_animation_clock.getElapsedTime().asMilliseconds() > 300)
			{
				walk_animation_clock.restart();
				walk_animation_cycles += 1;
			}


			if (walk_animation_cycles >= walk_sprites)
				walk_animation_cycles = 0;

			position_x -= walk_speed;

			walk[walk_animation_cycles].setPosition(position_x, position_y - 50);
			window.draw(walk[walk_animation_cycles]);
			drop_clock.restart();
		}
		if (health <= 0 && cherry_burn)
		{
			burn(window);
		}


	}



	void burn(RenderWindow& window)
	{

		if (drop_clock.getElapsedTime().asSeconds() < 3)
		{
			if (eat_animation_clock.getElapsedTime().asSeconds() > 1.5)
			{
				eat_animation_clock.restart();
				noHead_cycles += 1;
			}


			if (noHead_cycles >= 2)
				noHead_cycles = 1;

			////////////////


			burnSprites[noHead_cycles].setPosition(position_x, position_y - 20);
			window.draw(burnSprites[noHead_cycles]);

		}
	}


	~FlyingZombie()
	{
		delete[] walk;
	}
};

///////////////////////////
//                       //
//     Backup Dancer     //
//                       //
///////////////////////////

class BackupDancer : public BasicZombie
{
public:
	bool walking = true;
	bool dancing = false;
	bool spawning = true;
	bool positioning = true;

	Texture spawnTex;
	Sprite* spawn = nullptr;
	int spawn_sprites = 10;
	int spawn_cycles = 0;
	Clock spawn_animation_clock;

	Texture idleTex;
	Texture idleTex_2;
	Sprite* idle = nullptr;
	Sprite* idle_2 = nullptr;
	int idle_sprites = 6;
	int idle_cycles = 0;
	Clock idle_animation_clock;

	BackupDancer()
	{
		health = 10;
		zombie_scale = 2.93f;
		walk_speed = 0.32f;

		walk_sprites = 4;
		walk_rows = 1;
		walk_cols = 4;
		walk_height = 65;
		walk_width_1 = 204;
		walk_width_2 = 204;

		eat_sprites = 10;
		eat_rows = 1;
		eat_cols = 10;
		eat_height = 59;
		eat_width = 594;

		nohead_sprites = 14;

		walkTex.loadFromFile("assets/Zombies/backup_dancer_walk.png");
		walkTex_2.loadFromFile("assets/Zombies/backup_dancer_walk2.png");
		headTex.loadFromFile("assets/Zombies/backup_dancer_head.png");
		eatTex.loadFromFile("assets/Zombies/backup_dancer_eat.png");
		eatTex_2.loadFromFile("assets/Zombies/backup_dancer_eat2.png");
		noHeadTex.loadFromFile("assets/Zombies/backup_dancer_headless.png");
		spawnTex.loadFromFile("assets/Zombies/backup_dancer_spawn.png");
		idleTex.loadFromFile("assets/Zombies/backup_dancer_idle.png");
		idleTex_2.loadFromFile("assets/Zombies/backup_dancer_idle2.png");

		rebuildSpriteSheet(walk, walk_sprites, walkTex, walk_height, walk_rows, walk_width_1, walk_cols, zombie_scale);
		rebuildSpriteSheet(walk_2, walk_sprites, walkTex_2, walk_height, walk_rows, walk_width_2, walk_cols, zombie_scale);
		head.setTexture(headTex, true);
		head.setScale(zombie_scale, zombie_scale);
		rebuildSpriteSheet(eat, eat_sprites, eatTex, eat_height, eat_rows, eat_width, eat_cols, zombie_scale);
		rebuildSpriteSheet(eat_2, eat_sprites, eatTex_2, eat_height, eat_rows, eat_width, eat_cols, zombie_scale);
		rebuildSpriteSheet(noHead, nohead_sprites, noHeadTex, 57, 1, 1004, nohead_sprites, zombie_scale);
		rebuildSpriteSheet(spawn, spawn_sprites, spawnTex, 62, 1, 530, spawn_sprites, zombie_scale);
		rebuildSpriteSheet(idle, idle_sprites, idleTex, 63, 1, 341, idle_sprites, zombie_scale);
		rebuildSpriteSheet(idle_2, idle_sprites, idleTex_2, 63, 1, 341, idle_sprites, zombie_scale);
	}

	void draw_zombie(RenderWindow& window, float grid_position_y, int zombie_no, float pos_x, float pos_y, int& sfx_volume, int dancer_health)
	{
		const float adjust_x = 182.0f;
		const float adjust_y = 166.6f;

		if (positioning)
		{
			if (zombie_no == 1)
			{
				row_number = (grid_position_y > 0) ? (grid_position_y - 1) : 0;
				position_x = pos_x;
			}
			else if (zombie_no == 2)
			{
				row_number = grid_position_y;
				position_x = pos_x - adjust_x;
			}
			else if (zombie_no == 3)
			{
				row_number = (grid_position_y < 4) ? (grid_position_y + 1) : 4;
				position_x = pos_x;
			}
			else if (zombie_no == 4)
			{
				row_number = grid_position_y;
				position_x = pos_x + adjust_x;
			}

			position_y = grid_start_point_y + grid_block_size_y * row_number * zombie_to_level_scale;
			positioning = false;
		}

		if (spawning)
		{
			if (spawn_animation_clock.getElapsedTime().asMilliseconds() > 100)
			{
				spawn_animation_clock.restart();
				spawn_cycles += 1;
			}
			if (spawn_cycles >= spawn_sprites)
			{
				spawning = false;
				spawn_cycles = 0;
			}
			else
			{
				spawn[spawn_cycles].setPosition(position_x, position_y - 20);
				window.draw(spawn[spawn_cycles]);
			}
			return;
		}

		if (health > 0)
		{
			if (dancer_health > 0)
			{
				if (zombie_no == 1)
				{
					position_y = pos_y - adjust_y;
					position_x = pos_x;
				}
				else if (zombie_no == 2)
				{
					position_y = pos_y;
					position_x = pos_x - adjust_x;
				}
				else if (zombie_no == 3)
				{
					position_y = pos_y + adjust_y;
					position_x = pos_x;
				}
				else if (zombie_no == 4)
				{
					position_y = pos_y;
					position_x = pos_x + adjust_x;
				}
			}

			if (!isEating)
			{
				groans(sfx_volume);

				if (dancer_health <= 0)
				{
					position_y = grid_start_point_y + grid_block_size_y * row_number * zombie_to_level_scale;
					walking = true;
					dancing = false;
				}

				if (walking)
				{
					if (walk_animation_clock.getElapsedTime().asMilliseconds() > 270)
					{
						walk_animation_clock.restart();
						walk_animation_cycles += 1;
					}
					if (walk_animation_cycles >= walk_sprites)
						walk_animation_cycles = 0;

					if (dancer_health <= 0)
						position_x -= walk_speed;

					if (health >= 5)
					{
						walk[walk_animation_cycles].setPosition(position_x, position_y - 20);
						window.draw(walk[walk_animation_cycles]);
					}
					else
					{
						walk_2[walk_animation_cycles].setPosition(position_x, position_y - 20);
						window.draw(walk_2[walk_animation_cycles]);
					}
				}
				else if (dancing)
				{
					if (idle_animation_clock.getElapsedTime().asMilliseconds() > 200)
					{
						idle_animation_clock.restart();
						idle_cycles += 1;
					}
					if (idle_cycles >= idle_sprites)
						idle_cycles = 0;

					if (health >= 5)
					{
						idle[idle_cycles].setPosition(position_x, position_y - 20);
						window.draw(idle[idle_cycles]);
					}
					else
					{
						idle_2[idle_cycles].setPosition(position_x, position_y - 20);
						window.draw(idle_2[idle_cycles]);
					}
				}
				else
				{
					walking = true;
				}

				drop_clock.restart();
				head_x = static_cast<int>(position_x);
				head_y = static_cast<int>(position_y);
			}
			else
			{
				if (eat_animation_clock.getElapsedTime().asMilliseconds() > 100)
				{
					eat_animation_clock.restart();
					eat_animation_cycles += 1;
				}
				if (eat_animation_cycles >= eat_sprites)
					eat_animation_cycles = 0;

				if (health >= 5)
				{
					eat[eat_animation_cycles].setPosition(position_x, position_y - 20);
					window.draw(eat[eat_animation_cycles]);
				}
				else
				{
					eat_2[eat_animation_cycles].setPosition(position_x, position_y - 20);
					window.draw(eat_2[eat_animation_cycles]);
				}

				drop_clock.restart();
				head_x = static_cast<int>(position_x);
				head_y = static_cast<int>(position_y);
			}
		}
		else if (cherry_burn)
		{
			burn(window);
			isEating = false;
		}
		else
		{
			head_drop_animation(window);
			isEating = false;
		}
	}

	~BackupDancer() override
	{
		delete[] spawn;
		delete[] idle;
		delete[] idle_2;
	}
};

/////////////////////////////////////////////
//                                         //
//     Lead Dancer (Dancing Zombie)        //
//                                         //
/////////////////////////////////////////////

class LeadDancer : public BasicZombie
{
public:
	bool walking1 = true;
	bool walking2 = true;
	bool dancing1 = false;
	bool dancing2 = false;
	bool resetIdle = true;
	bool resetWalk = true;

	bool backupActive[4] = { false, false, false, false };
	bool spawned = false;
	BackupDancer backup_zombie[4];
	Clock spawn_clock;

	Texture idleTex;
	Texture idleTex_2;
	Sprite* idle = nullptr;
	Sprite* idle_2 = nullptr;
	int idle_sprites = 6;
	int idle_cycles = 0;
	Clock idle_animation_clock;

	LeadDancer()
	{
		health = 20;
		zombie_scale = 2.8f;
		walk_speed = 0.32f;

		walk_sprites = 6;
		walk_rows = 1;
		walk_cols = 6;
		walk_height = 75;
		walk_width_1 = 351;
		walk_width_2 = 351;

		eat_sprites = 10;
		eat_rows = 1;
		eat_cols = 10;
		eat_height = 71;
		eat_width = 541;

		nohead_sprites = 14;

		walkTex.loadFromFile("assets/Zombies/dancing_walk.png");
		walkTex_2.loadFromFile("assets/Zombies/dancing_walk2.png");
		headTex.loadFromFile("assets/Zombies/dancing_head.png");
		eatTex.loadFromFile("assets/Zombies/dancing_eat.png");
		eatTex_2.loadFromFile("assets/Zombies/dancing_eat2.png");
		noHeadTex.loadFromFile("assets/Zombies/dancing_headless.png");
		idleTex.loadFromFile("assets/Zombies/dancing_idle.png");
		idleTex_2.loadFromFile("assets/Zombies/dancing_idle2.png");

		rebuildSpriteSheet(walk, walk_sprites, walkTex, walk_height, walk_rows, walk_width_1, walk_cols, zombie_scale);
		rebuildSpriteSheet(walk_2, walk_sprites, walkTex_2, walk_height, walk_rows, walk_width_2, walk_cols, zombie_scale);
		head.setTexture(headTex, true);
		head.setScale(zombie_scale, zombie_scale);
		rebuildSpriteSheet(eat, eat_sprites, eatTex, eat_height, eat_rows, eat_width, eat_cols, zombie_scale);
		rebuildSpriteSheet(eat_2, eat_sprites, eatTex_2, eat_height, eat_rows, eat_width, eat_cols, zombie_scale);
		rebuildSpriteSheet(noHead, nohead_sprites, noHeadTex, 53, 1, 1115, nohead_sprites, zombie_scale);
		rebuildSpriteSheet(idle, idle_sprites, idleTex, 74, 1, 331, idle_sprites, zombie_scale);
		rebuildSpriteSheet(idle_2, idle_sprites, idleTex_2, 74, 1, 331, idle_sprites, zombie_scale);
	}

	void draw_zombie(RenderWindow& window, float grid_position_y, int& sfx_volume)
	{
		if (!spawned)
		{
			spawn_clock.restart();
			spawned = true;
		}

		row_number = grid_position_y;
		const int y_adjust = 33;

		if (health > 0)
		{
			if (!isEating)
			{
				groans(sfx_volume);
				position_y = grid_start_point_y + grid_block_size_y * grid_position_y * zombie_to_level_scale - y_adjust;

				if (walking1 && walking2)
				{
					if (walk_animation_clock.getElapsedTime().asMilliseconds() > 270)
					{
						walk_animation_clock.restart();
						if (resetIdle)
						{
							for (int b = 0; b < 4; b += 1)
								backup_zombie[b].walk_animation_clock.restart();
							resetIdle = false;
						}
						walk_animation_cycles += 1;
					}

					if (walk_animation_cycles >= walk_sprites)
					{
						walk_animation_cycles = 0;
						if (!dancing1) dancing1 = true;
						else dancing2 = true;

						if (dancing1 && dancing2)
						{
							walking1 = false;
							walking2 = false;
							resetWalk = true;
							for (int b = 0; b < 4; b += 1)
							{
								backup_zombie[b].walking = false;
								backup_zombie[b].dancing = true;
							}
						}
					}
					else
					{
						bool anyBackupEating = false;
						for (int b = 0; b < 4; b += 1)
						{
							if (backupActive[b] && backup_zombie[b].health > 0 && backup_zombie[b].isEating)
								anyBackupEating = true;
						}
						if (!anyBackupEating)
							position_x -= walk_speed;

						if (health >= 10)
						{
							walk[walk_animation_cycles].setPosition(position_x, position_y - 20);
							window.draw(walk[walk_animation_cycles]);
						}
						else
						{
							walk_2[walk_animation_cycles].setPosition(position_x, position_y - 20);
							window.draw(walk_2[walk_animation_cycles]);
						}
					}
				}
				else if (dancing1 && dancing2)
				{
					if (idle_animation_clock.getElapsedTime().asMilliseconds() > 200)
					{
						idle_animation_clock.restart();
						if (resetWalk)
						{
							for (int b = 0; b < 4; b += 1)
								backup_zombie[b].idle_animation_clock.restart();
							resetWalk = false;
						}
						idle_cycles += 1;
					}

					if (idle_cycles >= idle_sprites)
					{
						idle_cycles = 0;
						if (!walking1) walking1 = true;
						else walking2 = true;

						if (walking1 && walking2)
						{
							dancing1 = false;
							dancing2 = false;
							resetIdle = true;
							for (int b = 0; b < 4; b += 1)
							{
								backup_zombie[b].dancing = false;
								backup_zombie[b].walking = true;
							}
						}
					}
					else
					{
						if (health >= 10)
						{
							idle[idle_cycles].setPosition(position_x, position_y - 20);
							window.draw(idle[idle_cycles]);
						}
						else
						{
							idle_2[idle_cycles].setPosition(position_x, position_y - 20);
							window.draw(idle_2[idle_cycles]);
						}
					}
				}
				else
				{
					walking1 = true;
					walking2 = true;
				}

				drop_clock.restart();
				head_x = static_cast<int>(position_x);
				head_y = static_cast<int>(position_y);
			}
			else
			{
				if (eat_animation_clock.getElapsedTime().asMilliseconds() > 100)
				{
					eat_animation_clock.restart();
					eat_animation_cycles += 1;
				}
				if (eat_animation_cycles >= eat_sprites)
					eat_animation_cycles = 0;

				if (health >= 10)
				{
					eat[eat_animation_cycles].setPosition(position_x, position_y - 20);
					window.draw(eat[eat_animation_cycles]);
				}
				else
				{
					eat_2[eat_animation_cycles].setPosition(position_x, position_y - 20);
					window.draw(eat_2[eat_animation_cycles]);
				}

				drop_clock.restart();
				head_x = static_cast<int>(position_x);
				head_y = static_cast<int>(position_y);
			}

			// Summon 4 backup dancers once on the lawn
			if (spawn_clock.getElapsedTime().asSeconds() > 10 && position_x < 1800)
			{
				spawn_clock.restart();
				for (int b = 0; b < 4; b += 1)
				{
					if (!backupActive[b] && backup_zombie[b].health > 0)
					{
						backupActive[b] = true;
						backup_zombie[b].positioning = true;
						backup_zombie[b].spawning = true;
						backup_zombie[b].spawn_cycles = 0;
					}
				}
			}
		}
		else if (cherry_burn)
		{
			burn(window);
			isEating = false;
		}
		else
		{
			head_drop_animation(window);
			isEating = false;
		}

		for (int b = 0; b < 4; b += 1)
		{
			if (backupActive[b])
				backup_zombie[b].draw_zombie(window, row_number, b + 1, position_x, position_y, sfx_volume, health);
		}
	}

	bool allEliminated() const
	{
		if (health > 0) return false;
		for (int b = 0; b < 4; b += 1)
		{
			if (backupActive[b] && backup_zombie[b].health > 0)
				return false;
		}
		return true;
	}

	~LeadDancer() override
	{
		delete[] idle;
		delete[] idle_2;
	}
};

using DancingZombie = LeadDancer;
