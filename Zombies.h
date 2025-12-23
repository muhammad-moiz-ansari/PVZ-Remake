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
	int eat_height = 51;
	int eat_width = 315;

	int noHead_cycles = 0;
	int walk_animation_cycles = 0;
	int eat_animation_cycles = 0;

	Clock walk_animation_clock;
	Clock eat_animation_clock;

	float zombie_scale = 4;
	float walk_speed = 0.1;

	int grid_block_size_y = 98;
	float position_x = 2020;
	float position_y = 0;
	float zombie_to_level_scale = 1.7;
	int grid_start_point_y = 150;


	Clock drop_clock;
	float row_number = -1;

	SoundBuffer hitBuff;
	Sound hitSFX;

	SoundBuffer deadBuff;
	Sound deadSFX;

	SoundBuffer voiceBuff[4];
	Sound voiceSFX[4];

	SoundBuffer eatBuff;
	Sound eatSFX;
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
		walkTex.loadFromFile("Data/Zombies/basic_walk.png");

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

		walkTex_2.loadFromFile("Data/Zombies/basic_walk2.png");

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


		headTex.loadFromFile("Data/Zombies/basic_head.png");
		head.setTexture(headTex);
		head.setScale(zombie_scale, zombie_scale);

		//////////////////////////////////////////////////////////////

		eatTex.loadFromFile("Data/Zombies/eat.png");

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

		eatTex_2.loadFromFile("Data/Zombies/eat2.png");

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

		noHeadTex.loadFromFile("Data/Zombies/headless.png");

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

		burnTexture.loadFromFile("Data/Zombies/burn.png");
		burnSprites[0].setTextureRect(IntRect(0, 0, 29, 49));
		burnSprites[1].setTextureRect(IntRect(29, 0, 29, 49));
		burnSprites[0].setTexture(burnTexture);
		burnSprites[1].setTexture(burnTexture);

		burnSprites[0].setScale(zombie_scale, zombie_scale);
		burnSprites[1].setScale(zombie_scale, zombie_scale);


		///////////////////////////////////////////////////////////////

		hitBuff.loadFromFile("Data/Sounds/peaHit.ogg");
		hitSFX.setBuffer(hitBuff);

		deadBuff.loadFromFile("Data/Sounds/death.ogg");
		deadSFX.setBuffer(deadBuff);

		eatBuff.loadFromFile("Data/Sounds/eat.ogg");
		eatSFX.setBuffer(eatBuff);

		voiceBuff[0].loadFromFile("Data/Sounds/voice1.ogg");
		voiceSFX[0].setBuffer(voiceBuff[0]);

		voiceBuff[1].loadFromFile("Data/Sounds/voice2.ogg");
		voiceSFX[1].setBuffer(voiceBuff[1]);

		voiceBuff[2].loadFromFile("Data/Sounds/voice3.ogg");
		voiceSFX[2].setBuffer(voiceBuff[2]);

		voiceBuff[3].loadFromFile("Data/Sounds/voice4.ogg");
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


			if (noHead_cycles >= 9)
				noHead_cycles = 8;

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


	~BasicZombie()
	{
		delete walk;
		delete walk_2;
	}
};

class FootballZombie
{
public:
	//10 shots for 20 health
	int health = 30;

	bool cherry_burn = false;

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
	float walk_speed = 0.4;

	int grid_block_size_y = 98;
	float position_x = 2020;
	float position_y = 0;
	float zombie_to_level_scale = 1.7;
	int grid_start_point_y = 150;


	Clock drop_clock;
	float row_number = -1;

	SoundBuffer hitBuff;
	Sound hitSFX;

	SoundBuffer deadBuff;
	Sound deadSFX;

	SoundBuffer voiceBuff[4];
	Sound voiceSFX[4];

	SoundBuffer eatBuff;
	Sound eatSFX;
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

		walkTex.loadFromFile("Data/Zombies/walkF.png");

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

		walkTex_2.loadFromFile("Data/Zombies/walk2F.png");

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


		headTex.loadFromFile("Data/Zombies/basic_head.png");
		head.setTexture(headTex);
		head.setScale(-1 * zombie_scale, zombie_scale);

		jumpTex.loadFromFile("Data/Zombies/jumpF.png");
		jump.setTexture(jumpTex);
		jump.setScale(zombie_scale, zombie_scale);


		//////////////////////////////////////////////////////////////

		eatTex.loadFromFile("Data/Zombies/eatF.png");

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

		eatTex_2.loadFromFile("Data/Zombies/eat2F.png");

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

		noHeadTex.loadFromFile("Data/Zombies/headlessF.png");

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


		burnTexture.loadFromFile("Data/Zombies/burn.png");
		burnSprites[0].setTextureRect(IntRect(0, 0, 29, 49));
		burnSprites[1].setTextureRect(IntRect(29, 0, 29, 49));
		burnSprites[0].setTexture(burnTexture);
		burnSprites[1].setTexture(burnTexture);

		burnSprites[0].setScale(zombie_scale, zombie_scale);
		burnSprites[1].setScale(zombie_scale, zombie_scale);


		///////////////////////////////////////////////////////////////

		hitBuff.loadFromFile("Data/Sounds/peaHit.ogg");
		hitSFX.setBuffer(hitBuff);

		deadBuff.loadFromFile("Data/Sounds/death.ogg");
		deadSFX.setBuffer(deadBuff);

		eatBuff.loadFromFile("Data/Sounds/eat.ogg");
		eatSFX.setBuffer(eatBuff);

		voiceBuff[0].loadFromFile("Data/Sounds/voice1.ogg");
		voiceSFX[0].setBuffer(voiceBuff[0]);

		voiceBuff[1].loadFromFile("Data/Sounds/voice2.ogg");
		voiceSFX[1].setBuffer(voiceBuff[1]);

		voiceBuff[2].loadFromFile("Data/Sounds/voice3.ogg");
		voiceSFX[2].setBuffer(voiceBuff[2]);

		voiceBuff[3].loadFromFile("Data/Sounds/voice4.ogg");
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
		delete walk;
		delete walk_2;
	}
};

class FlyingZombie
{
public:
	//10 shots for 20 health
	int health = 20;

	bool cherry_burn = false;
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
	float walk_speed = 0.1;

	int grid_block_size_y = 98;
	float position_x = 2020;
	float position_y = 0;
	float zombie_to_level_scale = 1.7;
	int grid_start_point_y = 150;


	Clock drop_clock;
	float row_number = -1;

	SoundBuffer hitBuff;
	Sound hitSFX;

	SoundBuffer deadBuff;
	Sound deadSFX;

	SoundBuffer voiceBuff[4];
	Sound voiceSFX[4];

	SoundBuffer eatBuff;
	Sound eatSFX;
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
		walkTex.loadFromFile("Data/Zombies/fly.png");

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


		burnTexture.loadFromFile("Data/Zombies/burn.png");
		burnSprites[0].setTextureRect(IntRect(0, 0, 29, 49));
		burnSprites[1].setTextureRect(IntRect(29, 0, 29, 49));
		burnSprites[0].setTexture(burnTexture);
		burnSprites[1].setTexture(burnTexture);

		burnSprites[0].setScale(zombie_scale, zombie_scale);
		burnSprites[1].setScale(zombie_scale, zombie_scale);


		///////////////////////////////////////////////////////////////

		hitBuff.loadFromFile("Data/Sounds/peaHit.ogg");
		hitSFX.setBuffer(hitBuff);

		deadBuff.loadFromFile("Data/Sounds/death.ogg");
		deadSFX.setBuffer(deadBuff);

		eatBuff.loadFromFile("Data/Sounds/eat.ogg");
		eatSFX.setBuffer(eatBuff);

		voiceBuff[0].loadFromFile("Data/Sounds/voice1.ogg");
		voiceSFX[0].setBuffer(voiceBuff[0]);

		voiceBuff[1].loadFromFile("Data/Sounds/voice2.ogg");
		voiceSFX[1].setBuffer(voiceBuff[1]);

		voiceBuff[2].loadFromFile("Data/Sounds/voice3.ogg");
		voiceSFX[2].setBuffer(voiceBuff[2]);

		voiceBuff[3].loadFromFile("Data/Sounds/voice4.ogg");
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
		delete walk;
	}
};

//class DancingZombie
//{
//public:
//	//10 shots for 20 health
//	int health = 40;
//	bool cherry_burn = false;
//
//	Texture* walkTex;
//	Texture* eatTex;
//	Texture* noHeadTex;
//	Texture* headTex;
//
//	Sprite head;
//	Sprite arm;
//
//
//	int walk_sprites = 6;
//	int walk_rows = 2;
//	int walk_cols = 6;
//	int eat_sprites = 10;
//	int eat_rows = 2;
//	int eat_cols = 10;
//
//
//	int noHead_cycles = 0;
//	int walk_animation_cycles = 0;
//	int eat_animation_cycles = 0;
//
//	Clock walk_animation_clock;
//	Clock eat_animation_clock;
//
//	float zombie_scale = 4;
//	float walk_speed = 0.1;
//
//	int grid_block_size_y = 98;
//	float position_x = 2020;
//	float position_y = 0;
//	float zombie_to_level_scale = 1.7;
//	int grid_start_point_y = 150;
//
//
//	Clock drop_clock;
//
//	SoundBuffer hitBuff;
//	Sound hitSFX;
//
//	SoundBuffer deadBuff;
//	Sound deadSFX;
//
//	SoundBuffer voiceBuff[4];
//	Sound voiceSFX[4];
//
//	SoundBuffer eatBuff;
//	Sound eatSFX;
//	bool sfx_help = true;
//	bool isEating = false;
//	Clock eatSFX_clock;
//	int voice_regulator = 0;
//	int head_x = 100;
//	int head_y = 100;
//
//	Clock row_change;
//
//public:
//
//	float row_number = -1;
//
//	Sprite* walk;
//	Sprite* eat;
//	//for no arm
//	Sprite* walk_2;
//	Sprite* eat_2;
//	Sprite* noHead;
//	bool nearest = false;
//
//	bool up = true;
//	Sprite burnSprites[2];
//	Texture burnTexture;
//
//	DancingZombie()
//	{
//
//		/////////////////////////
//		walkTex->loadFromFile("Data/Zombies/dance_walk.png");
//
//		walk = new Sprite[walk_sprites];
//
//
//		int y_factor = 85;
//		int x_factor = 57;
//
//
//		for (int i = 0; i < 1; i += 1)
//		{
//			for (int j = 0; j < walk_cols; j += 1)
//			{
//
//				walk[j].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
//				walk[j].setTexture(*walkTex);
//				walk[j].setScale(zombie_scale, zombie_scale);
//
//			}
//		}
//
//		//////////////////////////////////////////////
//
//		walk_2 = new Sprite[walk_sprites];
//
//		for (int i = 1; i < 2; i += 1)
//		{
//			for (int j = 0; j < walk_cols; j += 1)
//			{
//
//				walk_2[j + 6].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
//				walk_2[j + 6].setTexture(*walkTex);
//				walk_2[j + 6].setScale(zombie_scale, zombie_scale);
//
//			}
//		}
//
//
//		headTex->loadFromFile("Data/Zombies/dance_head.png");
//		head.setTexture(*headTex);
//		head.setScale(zombie_scale, zombie_scale);
//
//		//////////////////////////////////////////////////////////////
//
//		eatTex->loadFromFile("Data/Zombies/dance_eat.png");
//
//		eat = new Sprite[eat_sprites];
//
//
//		y_factor = 53;
//		x_factor = 80;
//
//
//		for (int i = 0; i < 1; i += 1)
//		{
//			for (int j = 0; j < eat_cols; j += 1)
//			{
//
//				eat[j].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
//				eat[j].setTexture(*eatTex);
//				eat[j].setScale(zombie_scale, zombie_scale);
//
//			}
//		}
//
//		//////////////////////////////////////////////////////////////
//
//
//		eat_2 = new Sprite[eat_sprites];
//
//		for (int i = 1; i < 2; i += 1)
//		{
//			for (int j = 0; j < eat_cols; j += 1)
//			{
//
//				eat_2[j + 10].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
//				eat_2[j + 10].setTexture(*eatTex);
//				eat_2[j + 10].setScale(zombie_scale, zombie_scale);
//
//			}
//		}
//
//		//////////////////////////////////////////////////////////////
//
//		noHeadTex->loadFromFile("Data/Zombies/dance_dead.png");
//
//		noHead = new Sprite[5];
//
//
//		y_factor = 70;
//		x_factor = 82;
//
//
//		for (int i = 0; i < 1; i += 1)
//		{
//			for (int j = 0; j < 5; j += 1)
//			{
//
//				noHead[j].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
//				noHead[j].setTexture(*noHeadTex);
//				noHead[j].setScale(zombie_scale, zombie_scale);
//
//			}
//		}
//
//		burnTexture.loadFromFile("Data/Zombies/burn.png");
//		burnSprites[0].setTextureRect(IntRect(0, 0, 29, 49));
//		burnSprites[1].setTextureRect(IntRect(29, 0, 29, 49));
//		burnSprites[0].setTexture(burnTexture);
//		burnSprites[1].setTexture(burnTexture);
//
//		burnSprites[0].setScale(zombie_scale, zombie_scale);
//		burnSprites[1].setScale(zombie_scale, zombie_scale);
//
//
//		///////////////////////////////////////////////////////////////
//
//		hitBuff.loadFromFile("Data/Sounds/peaHit.ogg");
//		hitSFX.setBuffer(hitBuff);
//
//		deadBuff.loadFromFile("Data/Sounds/death.ogg");
//		deadSFX.setBuffer(deadBuff);
//
//		eatBuff.loadFromFile("Data/Sounds/eat.ogg");
//		eatSFX.setBuffer(eatBuff);
//
//		voiceBuff[0].loadFromFile("Data/Sounds/voice1.ogg");
//		voiceSFX[0].setBuffer(voiceBuff[0]);
//
//		voiceBuff[1].loadFromFile("Data/Sounds/voice2.ogg");
//		voiceSFX[1].setBuffer(voiceBuff[1]);
//
//		voiceBuff[2].loadFromFile("Data/Sounds/voice3.ogg");
//		voiceSFX[2].setBuffer(voiceBuff[2]);
//
//		voiceBuff[3].loadFromFile("Data/Sounds/voice4.ogg");
//		voiceSFX[3].setBuffer(voiceBuff[3]);
//
//	}
//
//	void groans(int& sfx_volume)
//	{
//		int voice_random_multiple = rand() % 5 + 1;
//
//
//		if (eatSFX_clock.getElapsedTime().asSeconds() > 4 * voice_random_multiple)
//
//		{
//			eatSFX_clock.restart();
//			voiceSFX[voice_regulator].setVolume(sfx_volume);
//			voiceSFX[voice_regulator].play();
//			voice_regulator += 1;
//
//			if (voice_regulator > 3)
//				voice_regulator = 0;
//		}
//
//	}
//
//	void draw_zombie_basic(RenderWindow& window, int& sfx_volume)
//	{
//
//		if(row_change.getElapsedTime().asSeconds() >= 3)
//		{
//			row_change.restart();
//			int yipee = rand() % 5;
//		
//			if (row_number > yipee)up = true;
//			else up = false;
//
//			row_number = yipee;
//		}
//
//		if (position_x >= 2100)
//			health = -2;
//
//		if (health > 0)
//		{
//
//			if (!isEating)
//			{
//				//				std::cout << "Not eating\n";
//								//voices function
//				groans(sfx_volume);
//
//				position_y = grid_start_point_y + grid_block_size_y * row_number * zombie_to_level_scale;
//
//				if (walk_animation_clock.getElapsedTime().asMilliseconds() > 300)
//				{
//					walk_animation_clock.restart();
//					walk_animation_cycles += 1;
//				}
//
//
//				if (walk_animation_cycles >= walk_sprites)
//					walk_animation_cycles = 0;
//
//				position_x -= walk_speed;
//
//				if (health >= 5)
//				{
//					walk[walk_animation_cycles].setPosition(position_x, position_y - 20);
//					window.draw(walk[walk_animation_cycles]);
//				}
//
//				else if (health < 5)
//				{
//					walk_2[walk_animation_cycles].setPosition(position_x, position_y - 20);
//					window.draw(walk_2[walk_animation_cycles]);
//				}
//				drop_clock.restart();
//				head_x = position_x;
//				head_y = position_y;
//
//			}
//
//			else if (isEating)
//			{
//
//				if (eatSFX_clock.getElapsedTime().asSeconds() > 0.9)
//				{
//					eatSFX.setVolume(sfx_volume);
//					eatSFX.play();
//					eatSFX_clock.restart();
//				}
//
//
//
//				if (eat_animation_clock.getElapsedTime().asMilliseconds() > 100)
//				{
//					eat_animation_clock.restart();
//					eat_animation_cycles += 1;
//				}
//
//
//				if (eat_animation_cycles >= walk_sprites)
//					eat_animation_cycles = 0;
//
//				if (health >= 5)
//				{
//					eat[eat_animation_cycles].setPosition(position_x, position_y - 20);
//					window.draw(eat[eat_animation_cycles]);
//				}
//
//				else
//				{
//					eat_2[eat_animation_cycles].setPosition(position_x, position_y - 20);
//					window.draw(eat_2[eat_animation_cycles]);
//				}
//
//				drop_clock.restart();
//				head_x = position_x;
//				head_y = position_y;
//
//			}
//		}
//		else if (health <= 0 && cherry_burn)
//		{
//			burn(window);
//		}
//
//		else if (health <= 0)
//		{
//			head_drop_animation(window);
//		}
//
//	}
//
//	void head_drop_animation(RenderWindow& window)
//	{
//
//
//		if (drop_clock.getElapsedTime().asSeconds() < 5)
//		{
//			if (drop_clock.getElapsedTime().asSeconds() < 0.5)
//			{
//				head_x += 0.4;
//				head_y += 0.4;
//				head.setPosition(head_x, head_y - 20);
//
//			}
//
//			////////////////
//
//
//			if (eat_animation_clock.getElapsedTime().asMilliseconds() > 150)
//			{
//				eat_animation_clock.restart();
//				noHead_cycles += 1;
//			}
//
//
//			if (noHead_cycles >= 9)
//				noHead_cycles = 8;
//
//			////////////////
//
//
//			noHead[noHead_cycles].setPosition(position_x - 20, position_y + 25);
//			window.draw(noHead[noHead_cycles]);
//
//			window.draw(head);
//		}
//
//	}
//
//	void burn(RenderWindow& window)
//	{
//
//		if (drop_clock.getElapsedTime().asSeconds() < 3)
//		{
//			if (eat_animation_clock.getElapsedTime().asSeconds() > 1.5)
//			{
//				eat_animation_clock.restart();
//				noHead_cycles += 1;
//			}
//
//
//			if (noHead_cycles >= 2)
//				noHead_cycles = 1;
//
//			////////////////
//
//
//			burnSprites[noHead_cycles].setPosition(position_x, position_y - 20);
//			window.draw(burnSprites[noHead_cycles]);
//
//		}
//	}
//
//
//	~DancingZombie()
//	{
//		delete walk;
//		delete walk_2;
//	}
//};

