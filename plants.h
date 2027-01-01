#pragma once
#include <cmath>

using namespace sf;

class Recharge_animation
{
	Texture rechargeTex;
	Sprite* rechargeSprites;
	int total = 41;
	int rows = 9;
	int cols = 5;
	int height = 729;
	int width = 412;
	Clock animation;
	int cycles = 0;

public:
	Recharge_animation()
	{
		int n = 0;
		rechargeTex.loadFromFile("assets/Accessories/recharge.png");
		rechargeSprites = new Sprite[total];

		int y_factor = height / rows;
		int x_factor = width / cols;

		for (int i = 0; i < rows; i += 1)
		{
			for (int j = 0; j < cols; j += 1)
			{
				if (n == total)
					break;

				rechargeSprites[n].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				rechargeSprites[n].setTexture(rechargeTex);
				rechargeSprites[n].setScale(1.5, 1.5);
				n += 1;
			}

			if (n == total)
				break;
		}
	}

	void draw_recharge_flower(RenderWindow& window, int x, int y)
	{
		if (animation.getElapsedTime().asMilliseconds() > 20)
		{
			animation.restart();
			cycles += 1;
		}

		if (cycles >= total)
			cycles = 0;

		rechargeSprites[cycles].setPosition(x, y);
		window.draw(rechargeSprites[cycles]);
	}
};

class Pea_shooter_seedPacket
{
	Sprite* pea_packet;
	Texture packetTexture;
	char identifier = 'P';
	bool check_pack_click = true;

public:

	int suns = 100;
	Recharge_animation charge;
	bool isSelected = false;
	int X = 100;
	int Y = 250;
	Clock recharge_clock_pea;

	Pea_shooter_seedPacket()
	{
		pea_packet = new Sprite[3];

		packetTexture.loadFromFile("assets/Plants/PeaPacket.png");
		pea_packet[1].setTextureRect(IntRect(0, 0, 25, 22));
		pea_packet[0].setTextureRect(IntRect(25, 0, 25, 22));
		pea_packet[2].setTextureRect(IntRect(0, 0, 25, 22));
		pea_packet[1].setTexture(packetTexture);
		pea_packet[0].setTexture(packetTexture);
		pea_packet[2].setTexture(packetTexture);
		pea_packet[2].setColor(Color(255, 400, 255, 255));
		pea_packet[1].setPosition(X, Y);
		pea_packet[0].setPosition(X, Y);
		pea_packet[2].setPosition(X, Y);
		pea_packet[1].setScale(5, 5);
		pea_packet[0].setScale(5, 5);
		pea_packet[2].setScale(5, 5);

	}

	//Functions:
	void pea_packet_functionality(RenderWindow& window, char& selected_identifier, int& sun_count, bool& packet_sfx_help, Sound& packSFX, int& sfx_volume)
	{

		if (
			window.mapPixelToCoords(Mouse::getPosition(window)).x > X && window.mapPixelToCoords(Mouse::getPosition(window)).x < X + 150 &&
			window.mapPixelToCoords(Mouse::getPosition(window)).y > Y && window.mapPixelToCoords(Mouse::getPosition(window)).y < Y + 110 &&
			Mouse::isButtonPressed(Mouse::Left) && sun_count >= 100 && recharge_clock_pea.getElapsedTime().asSeconds() > 5
			)
		{
			isSelected = true;
			selected_identifier = identifier;


			if (packet_sfx_help)
			{
				packet_sfx_help = false;
				packSFX.setVolume(sfx_volume);
				packSFX.play();
			}
		}


		if (sun_count >= 100 && recharge_clock_pea.getElapsedTime().asSeconds() > 5)
			draw_PeaPacket(window, true);

		else
			draw_PeaPacket(window, false);


		if (recharge_clock_pea.getElapsedTime().asSeconds() <= 5)
			charge.draw_recharge_flower(window, X, Y);

	}

	void draw_PeaPacket(RenderWindow& window, bool isAvailable)
	{
		pea_packet[1].setPosition(X, Y);
		pea_packet[0].setPosition(X, Y);
		pea_packet[2].setPosition(X, Y);


		if (isAvailable && !isSelected)
			window.draw(pea_packet[1]);

		else if (isAvailable && isSelected)
			window.draw(pea_packet[2]);

		else
			window.draw(pea_packet[0]);

		// 5 seconds

	}

	void roster_exclusive(RenderWindow& window, int& count, int& posX, int& posY, bool* packs_final, int& sfx_volume, Sound& packSFX, bool& packet_sfx_help)
	{
		X = posX;
		Y = posY;
		//isSelected will be used

		draw_PeaPacket(window, true);


		if (window.mapPixelToCoords(Mouse::getPosition(window)).x > X && window.mapPixelToCoords(Mouse::getPosition(window)).x < X + 150 &&
			window.mapPixelToCoords(Mouse::getPosition(window)).y > Y && window.mapPixelToCoords(Mouse::getPosition(window)).y < Y + 110 &&
			Mouse::isButtonPressed(Mouse::Left) && count <= 5 && check_pack_click
			)
		{
			if (packet_sfx_help)
			{
				packet_sfx_help = false;
				packSFX.setVolume(sfx_volume);
				packSFX.play();
			}


			check_pack_click = false;
			count += 1;
			isSelected = true;
			packs_final[0] = true;
		}

		else if (window.mapPixelToCoords(Mouse::getPosition(window)).x > X && window.mapPixelToCoords(Mouse::getPosition(window)).x < X + 150 &&
			window.mapPixelToCoords(Mouse::getPosition(window)).y > Y && window.mapPixelToCoords(Mouse::getPosition(window)).y < Y + 110 &&
			Mouse::isButtonPressed(Mouse::Right) && !check_pack_click
			)
		{
			packet_sfx_help = true;
			check_pack_click = true;
			count -= 1;
			isSelected = false;
			packs_final[0] = false;
		}
	}

};

class sun_flower_seed_packet
{
	Sprite* sun_packet;
	Texture packetTexture;
	char identifier = 'S';

	bool check_pack_click = true;
public:

	int suns = 50;
	Recharge_animation charge;
	bool isSelected = false;
	int X = 96;
	int Y = 360;
	Clock recharge_clock;

	sun_flower_seed_packet()
	{
		sun_packet = new Sprite[3];

		packetTexture.loadFromFile("assets/Plants/sunflower_packet.png");
		sun_packet[1].setTextureRect(IntRect(0, 0, 25.5, 24));
		sun_packet[0].setTextureRect(IntRect(26, 0, 25.5, 24));
		sun_packet[2].setTextureRect(IntRect(0, 0, 25.5, 24));
		sun_packet[1].setTexture(packetTexture);
		sun_packet[0].setTexture(packetTexture);
		sun_packet[2].setTexture(packetTexture);
		sun_packet[2].setColor(Color(255, 400, 255, 255));
		sun_packet[1].setPosition(X, Y);
		sun_packet[0].setPosition(X, Y);
		sun_packet[2].setPosition(X, Y);
		sun_packet[1].setScale(5, 5);
		sun_packet[0].setScale(5, 5);
		sun_packet[2].setScale(5, 5);
	}

	void sun_packet_functionality(RenderWindow& window, char& selected_identifier, int& sun_count, bool& packet_sfx_help, Sound& packSFX, int& sfx_volume)
	{

		if (
			window.mapPixelToCoords(Mouse::getPosition(window)).x > X && window.mapPixelToCoords(Mouse::getPosition(window)).x < X + 150 &&
			window.mapPixelToCoords(Mouse::getPosition(window)).y > Y && window.mapPixelToCoords(Mouse::getPosition(window)).y < Y + 110 &&
			Mouse::isButtonPressed(Mouse::Left) && sun_count >= 50 && recharge_clock.getElapsedTime().asSeconds() > 3
			)
		{
			isSelected = true;
			selected_identifier = identifier;


			if (packet_sfx_help)
			{
				packet_sfx_help = false;
				packSFX.setVolume(sfx_volume);
				packSFX.play();
			}
		}


		if (sun_count >= 50 && recharge_clock.getElapsedTime().asSeconds() >= 3)
			draw_SunPacket(window, true);

		else
			draw_SunPacket(window, false);

		if (recharge_clock.getElapsedTime().asSeconds() <= 3)
			charge.draw_recharge_flower(window, X, Y);

	}

	void draw_SunPacket(RenderWindow& window, bool isAvailable)
	{

		sun_packet[1].setPosition(X, Y);
		sun_packet[0].setPosition(X, Y);
		sun_packet[2].setPosition(X, Y);


		if (isAvailable && !isSelected)
			window.draw(sun_packet[1]);

		else if (isAvailable && isSelected)
			window.draw(sun_packet[2]);

		else
			window.draw(sun_packet[0]);

		// 5 seconds


	}

	void roster_exclusive(RenderWindow& window, int& count, int& posX, int& posY, bool* packs_final, int& sfx_volume, Sound& packSFX, bool& packet_sfx_help)
	{
		X = posX;
		Y = posY;
		//isSelected will be used

		draw_SunPacket(window, true);


		if (window.mapPixelToCoords(Mouse::getPosition(window)).x > X && window.mapPixelToCoords(Mouse::getPosition(window)).x < X + 150 &&
			window.mapPixelToCoords(Mouse::getPosition(window)).y > Y && window.mapPixelToCoords(Mouse::getPosition(window)).y < Y + 110 &&
			Mouse::isButtonPressed(Mouse::Left) && count <= 5 && check_pack_click
			)
		{
			if (packet_sfx_help)
			{
				packet_sfx_help = false;
				packSFX.setVolume(sfx_volume);
				packSFX.play();
			}


			check_pack_click = false;
			count += 1;
			isSelected = true;
			packs_final[1] = true;
		}

		else if (window.mapPixelToCoords(Mouse::getPosition(window)).x > X && window.mapPixelToCoords(Mouse::getPosition(window)).x < X + 150 &&
			window.mapPixelToCoords(Mouse::getPosition(window)).y > Y && window.mapPixelToCoords(Mouse::getPosition(window)).y < Y + 110 &&
			Mouse::isButtonPressed(Mouse::Right) && !check_pack_click
			)
		{
			packet_sfx_help = true;
			check_pack_click = true;
			count -= 1;
			isSelected = false;
			packs_final[1] = false;
		}
	}

};

class Pea2_shooter_seedPacket
{
	Sprite* pea_packet;
	Texture packetTexture;
	char identifier = 'R';
	bool check_pack_click = true;

public:

	int suns = 200;
	Recharge_animation charge;
	bool isSelected = false;
	int X = 100;
	int Y = 480;
	Clock recharge_clock_pea;

	Pea2_shooter_seedPacket()
	{
		pea_packet = new Sprite[3];

		packetTexture.loadFromFile("assets/Plants/pack2.png");
		pea_packet[1].setTextureRect(IntRect(0, 0, 26, 22));
		pea_packet[0].setTextureRect(IntRect(27, 0, 26, 22));
		pea_packet[2].setTextureRect(IntRect(0, 0, 26, 22));
		pea_packet[1].setTexture(packetTexture);
		pea_packet[0].setTexture(packetTexture);
		pea_packet[2].setTexture(packetTexture);
		pea_packet[2].setColor(Color(255, 400, 255, 255));
		pea_packet[1].setPosition(X, Y);
		pea_packet[0].setPosition(X, Y);
		pea_packet[2].setPosition(X, Y);
		pea_packet[1].setScale(5, 5);
		pea_packet[0].setScale(5, 5);
		pea_packet[2].setScale(5, 5);

	}


	//Functions:
	void pea_packet_functionality(RenderWindow& window, char& selected_identifier, int& sun_count, bool& packet_sfx_help, Sound& packSFX, int& sfx_volume)
	{

		if (
			window.mapPixelToCoords(Mouse::getPosition(window)).x > X && window.mapPixelToCoords(Mouse::getPosition(window)).x < X + 150 &&
			window.mapPixelToCoords(Mouse::getPosition(window)).y > Y && window.mapPixelToCoords(Mouse::getPosition(window)).y < Y + 110 &&
			Mouse::isButtonPressed(Mouse::Left) && sun_count >= 200 && recharge_clock_pea.getElapsedTime().asSeconds() > 7
			)
		{
			isSelected = true;
			selected_identifier = identifier;


			if (packet_sfx_help)
			{
				packet_sfx_help = false;
				packSFX.setVolume(sfx_volume);
				packSFX.play();
			}
		}


		if (sun_count >= 200 && recharge_clock_pea.getElapsedTime().asSeconds() > 7)
			draw_PeaPacket(window, true);

		else
			draw_PeaPacket(window, false);
		if (recharge_clock_pea.getElapsedTime().asSeconds() <= 7)
			charge.draw_recharge_flower(window, X, Y);

	}

	void draw_PeaPacket(RenderWindow& window, bool isAvailable)
	{

		pea_packet[1].setPosition(X, Y);
		pea_packet[0].setPosition(X, Y);
		pea_packet[2].setPosition(X, Y);

		if (isAvailable && !isSelected)
			window.draw(pea_packet[1]);

		else if (isAvailable && isSelected)
			window.draw(pea_packet[2]);

		else
			window.draw(pea_packet[0]);

		// 5 seconds


	}

	void roster_exclusive(RenderWindow& window, int& count, int& posX, int& posY, bool* packs_final, int& sfx_volume, Sound& packSFX, bool& packet_sfx_help)
	{
		X = posX;
		Y = posY;
		//isSelected will be used

		draw_PeaPacket(window, true);


		if (window.mapPixelToCoords(Mouse::getPosition(window)).x > X && window.mapPixelToCoords(Mouse::getPosition(window)).x < X + 150 &&
			window.mapPixelToCoords(Mouse::getPosition(window)).y > Y && window.mapPixelToCoords(Mouse::getPosition(window)).y < Y + 110 &&
			Mouse::isButtonPressed(Mouse::Left) && count <= 5 && check_pack_click
			)
		{
			if (packet_sfx_help)
			{
				packet_sfx_help = false;
				packSFX.setVolume(sfx_volume);
				packSFX.play();
			}


			check_pack_click = false;
			count += 1;
			isSelected = true;
			packs_final[2] = true;
		}

		else if (window.mapPixelToCoords(Mouse::getPosition(window)).x > X && window.mapPixelToCoords(Mouse::getPosition(window)).x < X + 150 &&
			window.mapPixelToCoords(Mouse::getPosition(window)).y > Y && window.mapPixelToCoords(Mouse::getPosition(window)).y < Y + 110 &&
			Mouse::isButtonPressed(Mouse::Right) && !check_pack_click
			)
		{
			packet_sfx_help = true;
			check_pack_click = true;
			count -= 1;
			isSelected = false;
			packs_final[2] = false;
		}
	}
};

class cattail_seedPacket
{
	Sprite* cabbage_packet;
	Texture packetTexture;
	char identifier = 'T';
	bool check_pack_click = true;

public:

	int suns = 100;
	Recharge_animation charge;
	bool isSelected = false;
	int X = 100;
	int Y = 590;
	Clock recharge_clock_cab;

	cattail_seedPacket()
	{
		cabbage_packet = new Sprite[3];

		packetTexture.loadFromFile("assets/Plants/cat_pack.png");
		cabbage_packet[1].setTextureRect(IntRect(0, 0, 25, 22));
		cabbage_packet[0].setTextureRect(IntRect(25, 0, 25, 22));
		cabbage_packet[2].setTextureRect(IntRect(0, 0, 25, 22));
		cabbage_packet[1].setTexture(packetTexture);
		cabbage_packet[0].setTexture(packetTexture);
		cabbage_packet[2].setTexture(packetTexture);
		cabbage_packet[2].setColor(Color(255, 400, 255, 255));
		cabbage_packet[1].setPosition(X, Y);
		cabbage_packet[0].setPosition(X, Y);
		cabbage_packet[2].setPosition(X, Y);
		cabbage_packet[1].setScale(5, 5);
		cabbage_packet[0].setScale(5, 5);
		cabbage_packet[2].setScale(5, 5);

	}

	void cab_packet_functionality(RenderWindow& window, char& selected_identifier, int& sun_count, bool& packet_sfx_help, Sound& packSFX, int& sfx_volume)
	{

		if (
			window.mapPixelToCoords(Mouse::getPosition(window)).x > X && window.mapPixelToCoords(Mouse::getPosition(window)).x < X + 150 &&
			window.mapPixelToCoords(Mouse::getPosition(window)).y > Y && window.mapPixelToCoords(Mouse::getPosition(window)).y < Y + 110 &&
			Mouse::isButtonPressed(Mouse::Left) && sun_count >= 225 && recharge_clock_cab.getElapsedTime().asSeconds() > 15
			)
		{
			isSelected = true;
			selected_identifier = identifier;


			if (packet_sfx_help)
			{
				packet_sfx_help = false;
				packSFX.setVolume(sfx_volume);
				packSFX.play();
			}
		}


		if (sun_count >= 225 && recharge_clock_cab.getElapsedTime().asSeconds() > 15)
			draw_PeaPacket(window, true);

		else
			draw_PeaPacket(window, false);

		if (recharge_clock_cab.getElapsedTime().asSeconds() <= 15)
			charge.draw_recharge_flower(window, X, Y);

	}

	void draw_PeaPacket(RenderWindow& window, bool isAvailable)
	{
		cabbage_packet[1].setPosition(X, Y);
		cabbage_packet[0].setPosition(X, Y);
		cabbage_packet[2].setPosition(X, Y);


		if (isAvailable && !isSelected)
			window.draw(cabbage_packet[1]);

		else if (isAvailable && isSelected)
			window.draw(cabbage_packet[2]);

		else
			window.draw(cabbage_packet[0]);

		// 5 seconds


	}

	void roster_exclusive(RenderWindow& window, int& count, int& posX, int& posY, bool* packs_final, int& sfx_volume, Sound& packSFX, bool& packet_sfx_help)
	{
		X = posX;
		Y = posY;
		//isSelected will be used

		draw_PeaPacket(window, true);


		if (window.mapPixelToCoords(Mouse::getPosition(window)).x > X && window.mapPixelToCoords(Mouse::getPosition(window)).x < X + 150 &&
			window.mapPixelToCoords(Mouse::getPosition(window)).y > Y && window.mapPixelToCoords(Mouse::getPosition(window)).y < Y + 110 &&
			Mouse::isButtonPressed(Mouse::Left) && count <= 5 && check_pack_click
			)
		{
			if (packet_sfx_help)
			{
				packet_sfx_help = false;
				packSFX.setVolume(sfx_volume);
				packSFX.play();
			}


			check_pack_click = false;
			count += 1;
			isSelected = true;
			packs_final[3] = true;
		}

		else if (window.mapPixelToCoords(Mouse::getPosition(window)).x > X && window.mapPixelToCoords(Mouse::getPosition(window)).x < X + 150 &&
			window.mapPixelToCoords(Mouse::getPosition(window)).y > Y && window.mapPixelToCoords(Mouse::getPosition(window)).y < Y + 110 &&
			Mouse::isButtonPressed(Mouse::Right) && !check_pack_click
			)
		{
			packet_sfx_help = true;
			check_pack_click = true;
			count -= 1;
			isSelected = false;
			packs_final[3] = false;
		}
	}
};

class wall_seedPacket
{
	Sprite* wall_packet;
	Texture packetTexture;
	char identifier = 'W';

	bool check_pack_click = true;
public:

	int suns = 100;
	Recharge_animation charge;
	bool isSelected = false;
	int X = 100;
	int Y = 700;
	Clock recharge_clock_wall;

	wall_seedPacket()
	{
		wall_packet = new Sprite[3];

		packetTexture.loadFromFile("assets/Plants/wall_pack.png");
		wall_packet[1].setTextureRect(IntRect(0, 0, 25, 23));
		wall_packet[0].setTextureRect(IntRect(25, 0, 25, 23));
		wall_packet[2].setTextureRect(IntRect(0, 0, 25, 23));
		wall_packet[1].setTexture(packetTexture);
		wall_packet[0].setTexture(packetTexture);
		wall_packet[2].setTexture(packetTexture);
		wall_packet[2].setColor(Color(255, 400, 255, 255));
		wall_packet[1].setPosition(X, Y);
		wall_packet[0].setPosition(X, Y);
		wall_packet[2].setPosition(X, Y);
		wall_packet[1].setScale(5, 5);
		wall_packet[0].setScale(5, 5);
		wall_packet[2].setScale(5, 5);

	}


	//Functions:
	void cab_packet_functionality(RenderWindow& window, char& selected_identifier, int& sun_count, bool& packet_sfx_help, Sound& packSFX, int& sfx_volume)
	{

		if (
			window.mapPixelToCoords(Mouse::getPosition(window)).x > X && window.mapPixelToCoords(Mouse::getPosition(window)).x < X + 150 &&
			window.mapPixelToCoords(Mouse::getPosition(window)).y > Y && window.mapPixelToCoords(Mouse::getPosition(window)).y < Y + 110 &&
			Mouse::isButtonPressed(Mouse::Left) && sun_count >= 50 && recharge_clock_wall.getElapsedTime().asSeconds() > 10
			)
		{
			isSelected = true;
			selected_identifier = identifier;


			if (packet_sfx_help)
			{
				packet_sfx_help = false;
				packSFX.setVolume(sfx_volume);
				packSFX.play();
			}
		}


		if (sun_count >= 50 && recharge_clock_wall.getElapsedTime().asSeconds() > 10)
			draw_PeaPacket(window, true);

		else
			draw_PeaPacket(window, false);

		if (recharge_clock_wall.getElapsedTime().asSeconds() <= 10)
			charge.draw_recharge_flower(window, X, Y);

	}

	void draw_PeaPacket(RenderWindow& window, bool isAvailable)
	{
		wall_packet[1].setPosition(X, Y);
		wall_packet[0].setPosition(X, Y);
		wall_packet[2].setPosition(X, Y);


		if (isAvailable && !isSelected)
			window.draw(wall_packet[1]);

		else if (isAvailable && isSelected)
			window.draw(wall_packet[2]);

		else
			window.draw(wall_packet[0]);

		// 5 seconds

	}

	void roster_exclusive(RenderWindow& window, int& count, int& posX, int& posY, bool* packs_final, int& sfx_volume, Sound& packSFX, bool& packet_sfx_help)
	{
		X = posX;
		Y = posY;
		//isSelected will be used

		draw_PeaPacket(window, true);


		if (window.mapPixelToCoords(Mouse::getPosition(window)).x > X && window.mapPixelToCoords(Mouse::getPosition(window)).x < X + 150 &&
			window.mapPixelToCoords(Mouse::getPosition(window)).y > Y && window.mapPixelToCoords(Mouse::getPosition(window)).y < Y + 110 &&
			Mouse::isButtonPressed(Mouse::Left) && count <= 5 && check_pack_click
			)
		{
			if (packet_sfx_help)
			{
				packet_sfx_help = false;
				packSFX.setVolume(sfx_volume);
				packSFX.play();
			}


			check_pack_click = false;
			count += 1;
			isSelected = true;
			packs_final[4] = true;
		}

		else if (window.mapPixelToCoords(Mouse::getPosition(window)).x > X && window.mapPixelToCoords(Mouse::getPosition(window)).x < X + 150 &&
			window.mapPixelToCoords(Mouse::getPosition(window)).y > Y && window.mapPixelToCoords(Mouse::getPosition(window)).y < Y + 110 &&
			Mouse::isButtonPressed(Mouse::Right) && !check_pack_click
			)
		{
			packet_sfx_help = true;
			check_pack_click = true;
			count -= 1;
			isSelected = false;
			packs_final[4] = false;
		}
	}

};

class snow_shooter_seedPacket
{
	Sprite* pea_packet;
	Texture packetTexture;
	char identifier = 'N';
	bool check_pack_click = true;

public:

	int suns = 175;
	Recharge_animation charge;
	bool isSelected = false;
	int X = 100;
	int Y = 810;
	Clock recharge_clock_pea;

	snow_shooter_seedPacket()
	{
		pea_packet = new Sprite[3];

		packetTexture.loadFromFile("assets/Plants/snow_pack.png");
		pea_packet[1].setTextureRect(IntRect(0, 0, 26, 21.5));
		pea_packet[0].setTextureRect(IntRect(28, 0, 26, 21.5));
		pea_packet[2].setTextureRect(IntRect(0, 0, 26, 21.5));
		pea_packet[1].setTexture(packetTexture);
		pea_packet[0].setTexture(packetTexture);
		pea_packet[2].setTexture(packetTexture);
		pea_packet[2].setColor(Color(255, 400, 255, 255));
		pea_packet[1].setPosition(X, Y);
		pea_packet[0].setPosition(X, Y);
		pea_packet[2].setPosition(X, Y);
		pea_packet[1].setScale(5, 5);
		pea_packet[0].setScale(5, 5);
		pea_packet[2].setScale(5, 5);

	}
	//Functions:
	void pea_packet_functionality(RenderWindow& window, char& selected_identifier, int& sun_count, bool& packet_sfx_help, Sound& packSFX, int& sfx_volume)
	{

		if (
			window.mapPixelToCoords(Mouse::getPosition(window)).x > X && window.mapPixelToCoords(Mouse::getPosition(window)).x < X + 150 &&
			window.mapPixelToCoords(Mouse::getPosition(window)).y > Y && window.mapPixelToCoords(Mouse::getPosition(window)).y < Y + 110 &&
			Mouse::isButtonPressed(Mouse::Left) && sun_count >= 175 && recharge_clock_pea.getElapsedTime().asSeconds() > 9
			)
		{
			isSelected = true;
			selected_identifier = identifier;


			if (packet_sfx_help)
			{
				packet_sfx_help = false;
				packSFX.setVolume(sfx_volume);
				packSFX.play();
			}
		}


		if (sun_count >= 175 && recharge_clock_pea.getElapsedTime().asSeconds() > 9)
			draw_PeaPacket(window, true);

		else
			draw_PeaPacket(window, false);

		if (recharge_clock_pea.getElapsedTime().asSeconds() <= 9)
			charge.draw_recharge_flower(window, X, Y);


	}

	void draw_PeaPacket(RenderWindow& window, bool isAvailable)
	{

		pea_packet[1].setPosition(X, Y);
		pea_packet[0].setPosition(X, Y);
		pea_packet[2].setPosition(X, Y);


		if (isAvailable && !isSelected)
			window.draw(pea_packet[1]);

		else if (isAvailable && isSelected)
			window.draw(pea_packet[2]);

		else
			window.draw(pea_packet[0]);


	}

	void roster_exclusive(RenderWindow& window, int& count, int& posX, int& posY, bool* packs_final, int& sfx_volume, Sound& packSFX, bool& packet_sfx_help)
	{
		X = posX;
		Y = posY;
		//isSelected will be used

		draw_PeaPacket(window, true);


		if (window.mapPixelToCoords(Mouse::getPosition(window)).x > X && window.mapPixelToCoords(Mouse::getPosition(window)).x < X + 150 &&
			window.mapPixelToCoords(Mouse::getPosition(window)).y > Y && window.mapPixelToCoords(Mouse::getPosition(window)).y < Y + 110 &&
			Mouse::isButtonPressed(Mouse::Left) && count <= 5 && check_pack_click
			)
		{
			if (packet_sfx_help)
			{
				packet_sfx_help = false;
				packSFX.setVolume(sfx_volume);
				packSFX.play();
			}


			check_pack_click = false;
			count += 1;
			isSelected = true;
			packs_final[5] = true;
		}

		else if (window.mapPixelToCoords(Mouse::getPosition(window)).x > X && window.mapPixelToCoords(Mouse::getPosition(window)).x < X + 150 &&
			window.mapPixelToCoords(Mouse::getPosition(window)).y > Y && window.mapPixelToCoords(Mouse::getPosition(window)).y < Y + 110 &&
			Mouse::isButtonPressed(Mouse::Right) && !check_pack_click
			)
		{
			packet_sfx_help = true;
			check_pack_click = true;
			count -= 1;
			isSelected = false;
			packs_final[5] = false;
		}
	}
};

class fume_shooter_seedPacket
{
	Sprite* pea_packet;
	Texture packetTexture;
	char identifier = 'F';
	bool check_pack_click = true;

public:

	int suns = 75;
	Recharge_animation charge;
	bool isSelected = false;
	int X = 100;
	int Y = 910;
	Clock recharge_clock_pea;

	fume_shooter_seedPacket()
	{
		pea_packet = new Sprite[3];

		packetTexture.loadFromFile("assets/Plants/fume_pack.png");
		pea_packet[1].setTextureRect(IntRect(0, 0, 24, 22.5));
		pea_packet[0].setTextureRect(IntRect(25, 0, 24, 22.5));
		pea_packet[2].setTextureRect(IntRect(0, 0, 24, 22.5));
		pea_packet[1].setTexture(packetTexture);
		pea_packet[0].setTexture(packetTexture);
		pea_packet[2].setTexture(packetTexture);
		pea_packet[2].setColor(Color(255, 400, 255, 255));
		pea_packet[1].setPosition(X, Y);
		pea_packet[0].setPosition(X, Y);
		pea_packet[2].setPosition(X, Y);
		pea_packet[1].setScale(5, 5);
		pea_packet[0].setScale(5, 5);
		pea_packet[2].setScale(5, 5);

	}

	//Functions:
	void pea_packet_functionality(RenderWindow& window, char& selected_identifier, int& sun_count, bool& packet_sfx_help, Sound& packSFX, int& sfx_volume)
	{

		if (
			window.mapPixelToCoords(Mouse::getPosition(window)).x > X && window.mapPixelToCoords(Mouse::getPosition(window)).x < X + 150 &&
			window.mapPixelToCoords(Mouse::getPosition(window)).y > Y && window.mapPixelToCoords(Mouse::getPosition(window)).y < Y + 110 &&
			Mouse::isButtonPressed(Mouse::Left) && sun_count >= 75 && recharge_clock_pea.getElapsedTime().asSeconds() > 4
			)
		{
			isSelected = true;
			selected_identifier = identifier;


			if (packet_sfx_help)
			{
				packet_sfx_help = false;
				packSFX.setVolume(sfx_volume);
				packSFX.play();
			}
		}


		if (sun_count >= 75 && recharge_clock_pea.getElapsedTime().asSeconds() > 4)
			draw_PeaPacket(window, true);

		else
			draw_PeaPacket(window, false);

		if (recharge_clock_pea.getElapsedTime().asSeconds() <= 4)
			charge.draw_recharge_flower(window, X, Y);


	}

	void draw_PeaPacket(RenderWindow& window, bool isAvailable)
	{
		pea_packet[1].setPosition(X, Y);
		pea_packet[0].setPosition(X, Y);
		pea_packet[2].setPosition(X, Y);


		if (isAvailable && !isSelected)
			window.draw(pea_packet[1]);

		else if (isAvailable && isSelected)
			window.draw(pea_packet[2]);

		else
			window.draw(pea_packet[0]);


	}

	void roster_exclusive(RenderWindow& window, int& count, int& posX, int& posY, bool* packs_final, int& sfx_volume, Sound& packSFX, bool& packet_sfx_help)
	{
		X = posX;
		Y = posY;
		//isSelected will be used

		draw_PeaPacket(window, true);


		if (window.mapPixelToCoords(Mouse::getPosition(window)).x > X && window.mapPixelToCoords(Mouse::getPosition(window)).x < X + 150 &&
			window.mapPixelToCoords(Mouse::getPosition(window)).y > Y && window.mapPixelToCoords(Mouse::getPosition(window)).y < Y + 110 &&
			Mouse::isButtonPressed(Mouse::Left) && count <= 5 && check_pack_click
			)
		{
			if (packet_sfx_help)
			{
				packet_sfx_help = false;
				packSFX.setVolume(sfx_volume);
				packSFX.play();
			}


			check_pack_click = false;
			count += 1;
			isSelected = true;
			packs_final[6] = true;
		}

		else if (window.mapPixelToCoords(Mouse::getPosition(window)).x > X && window.mapPixelToCoords(Mouse::getPosition(window)).x < X + 150 &&
			window.mapPixelToCoords(Mouse::getPosition(window)).y > Y && window.mapPixelToCoords(Mouse::getPosition(window)).y < Y + 110 &&
			Mouse::isButtonPressed(Mouse::Right) && !check_pack_click
			)
		{
			packet_sfx_help = true;
			check_pack_click = true;
			count -= 1;
			isSelected = false;
			packs_final[6] = false;
		}
	}

};

class blover_seedPacket
{
	Sprite* wall_packet;
	Texture packetTexture;
	char identifier = 'V';
	bool check_pack_click = true;

public:

	int suns = 100;
	Recharge_animation charge;
	bool isSelected = false;
	int X = 100;
	int Y = 700;
	Clock recharge_clock_wall;

	blover_seedPacket()
	{
		wall_packet = new Sprite[3];

		packetTexture.loadFromFile("assets/Plants/blover_pack.png");
		wall_packet[1].setTextureRect(IntRect(0, 0, 25, 23));
		wall_packet[0].setTextureRect(IntRect(25, 0, 25, 23));
		wall_packet[2].setTextureRect(IntRect(0, 0, 25, 23));
		wall_packet[1].setTexture(packetTexture);
		wall_packet[0].setTexture(packetTexture);
		wall_packet[2].setTexture(packetTexture);
		wall_packet[2].setColor(Color(255, 400, 255, 255));
		wall_packet[1].setPosition(X, Y);
		wall_packet[0].setPosition(X, Y);
		wall_packet[2].setPosition(X, Y);
		wall_packet[1].setScale(5, 5);
		wall_packet[0].setScale(5, 5);
		wall_packet[2].setScale(5, 5);

	}


	//Functions:
	void cab_packet_functionality(RenderWindow& window, char& selected_identifier, int& sun_count, bool& packet_sfx_help, Sound& packSFX, int& sfx_volume)
	{

		if (
			window.mapPixelToCoords(Mouse::getPosition(window)).x > X && window.mapPixelToCoords(Mouse::getPosition(window)).x < X + 150 &&
			window.mapPixelToCoords(Mouse::getPosition(window)).y > Y && window.mapPixelToCoords(Mouse::getPosition(window)).y < Y + 110 &&
			Mouse::isButtonPressed(Mouse::Left) && sun_count >= 100 && recharge_clock_wall.getElapsedTime().asSeconds() > 10
			)
		{
			isSelected = true;
			selected_identifier = identifier;


			if (packet_sfx_help)
			{
				packet_sfx_help = false;
				packSFX.setVolume(sfx_volume);
				packSFX.play();
			}
		}


		if (sun_count >= 100 && recharge_clock_wall.getElapsedTime().asSeconds() > 10)
			draw_PeaPacket(window, true);

		else
			draw_PeaPacket(window, false);

		if (recharge_clock_wall.getElapsedTime().asSeconds() <= 10)
			charge.draw_recharge_flower(window, X, Y);

	}

	void draw_PeaPacket(RenderWindow& window, bool isAvailable)
	{
		wall_packet[1].setPosition(X, Y);
		wall_packet[0].setPosition(X, Y);
		wall_packet[2].setPosition(X, Y);


		if (isAvailable && !isSelected)
			window.draw(wall_packet[1]);

		else if (isAvailable && isSelected)
			window.draw(wall_packet[2]);

		else
			window.draw(wall_packet[0]);

	}

	void roster_exclusive(RenderWindow& window, int& count, int& posX, int& posY, bool* packs_final, int& sfx_volume, Sound& packSFX, bool& packet_sfx_help)
	{
		X = posX;
		Y = posY;
		//isSelected will be used

		draw_PeaPacket(window, true);


		if (window.mapPixelToCoords(Mouse::getPosition(window)).x > X && window.mapPixelToCoords(Mouse::getPosition(window)).x < X + 150 &&
			window.mapPixelToCoords(Mouse::getPosition(window)).y > Y && window.mapPixelToCoords(Mouse::getPosition(window)).y < Y + 110 &&
			Mouse::isButtonPressed(Mouse::Left) && count <= 5 && check_pack_click
			)
		{
			if (packet_sfx_help)
			{
				packet_sfx_help = false;
				packSFX.setVolume(sfx_volume);
				packSFX.play();
			}


			check_pack_click = false;
			count += 1;
			isSelected = true;
			packs_final[7] = true;
		}

		else if (window.mapPixelToCoords(Mouse::getPosition(window)).x > X && window.mapPixelToCoords(Mouse::getPosition(window)).x < X + 150 &&
			window.mapPixelToCoords(Mouse::getPosition(window)).y > Y && window.mapPixelToCoords(Mouse::getPosition(window)).y < Y + 110 &&
			Mouse::isButtonPressed(Mouse::Right) && !check_pack_click
			)
		{
			packet_sfx_help = true;
			check_pack_click = true;
			count -= 1;
			isSelected = false;
			packs_final[7] = false;
		}
	}

};

class cherry_seedPacket
{
	Sprite* pea_packet;
	Texture packetTexture;
	char identifier = 'B';

	bool check_pack_click = true;
public:

	int suns = 175;
	Recharge_animation charge;
	bool isSelected = false;
	int X = 100;
	int Y = 0;
	Clock recharge_clock_pea;

	cherry_seedPacket()
	{
		pea_packet = new Sprite[3];

		packetTexture.loadFromFile("assets/Plants/cherry_pack.png");
		pea_packet[1].setTextureRect(IntRect(0, 0, 25, 25));
		pea_packet[0].setTextureRect(IntRect(25, 0, 25, 25));
		pea_packet[2].setTextureRect(IntRect(0, 0, 25, 25));
		pea_packet[1].setTexture(packetTexture);
		pea_packet[0].setTexture(packetTexture);
		pea_packet[2].setTexture(packetTexture);
		pea_packet[2].setColor(Color(255, 400, 255, 255));
		pea_packet[1].setPosition(X, Y);
		pea_packet[0].setPosition(X, Y);
		pea_packet[2].setPosition(X, Y);
		pea_packet[1].setScale(5, 5);
		pea_packet[0].setScale(5, 5);
		pea_packet[2].setScale(5, 5);

	}

	void pea_packet_functionality(RenderWindow& window, char& selected_identifier, int& sun_count, bool& packet_sfx_help, Sound& packSFX, int& sfx_volume)
	{

		if (
			window.mapPixelToCoords(Mouse::getPosition(window)).x > X && window.mapPixelToCoords(Mouse::getPosition(window)).x < X + 150 &&
			window.mapPixelToCoords(Mouse::getPosition(window)).y > Y && window.mapPixelToCoords(Mouse::getPosition(window)).y < Y + 110 &&
			Mouse::isButtonPressed(Mouse::Left) && sun_count >= 150 && recharge_clock_pea.getElapsedTime().asSeconds() > 20
			)
		{
			isSelected = true;
			selected_identifier = identifier;


			if (packet_sfx_help)
			{
				packet_sfx_help = false;
				packSFX.setVolume(sfx_volume);
				packSFX.play();
			}
		}


		if (sun_count >= 150 && recharge_clock_pea.getElapsedTime().asSeconds() > 20)
			draw_PeaPacket(window, true);

		else
			draw_PeaPacket(window, false);

		if (recharge_clock_pea.getElapsedTime().asSeconds() <= 20)
			charge.draw_recharge_flower(window, X, Y);


	}

	void draw_PeaPacket(RenderWindow& window, bool isAvailable)
	{
		pea_packet[1].setPosition(X, Y);
		pea_packet[0].setPosition(X, Y);
		pea_packet[2].setPosition(X, Y);


		if (isAvailable && !isSelected)
			window.draw(pea_packet[1]);

		else if (isAvailable && isSelected)
			window.draw(pea_packet[2]);

		else
			window.draw(pea_packet[0]);

	}

	void roster_exclusive(RenderWindow& window, int& count, int& posX, int& posY, bool* packs_final, int& sfx_volume, Sound& packSFX, bool& packet_sfx_help)
	{
		X = posX;
		Y = posY;
		//isSelected will be used

		draw_PeaPacket(window, true);


		if (window.mapPixelToCoords(Mouse::getPosition(window)).x > X && window.mapPixelToCoords(Mouse::getPosition(window)).x < X + 150 &&
			window.mapPixelToCoords(Mouse::getPosition(window)).y > Y && window.mapPixelToCoords(Mouse::getPosition(window)).y < Y + 110 &&
			Mouse::isButtonPressed(Mouse::Left) && count <= 5 && check_pack_click
			)
		{
			if (packet_sfx_help)
			{
				packet_sfx_help = false;
				packSFX.setVolume(sfx_volume);
				packSFX.play();
			}


			check_pack_click = false;
			count += 1;
			isSelected = true;
			packs_final[8] = true;
		}

		else if (window.mapPixelToCoords(Mouse::getPosition(window)).x > X && window.mapPixelToCoords(Mouse::getPosition(window)).x < X + 150 &&
			window.mapPixelToCoords(Mouse::getPosition(window)).y > Y && window.mapPixelToCoords(Mouse::getPosition(window)).y < Y + 110 &&
			Mouse::isButtonPressed(Mouse::Right) && !check_pack_click
			)
		{
			packet_sfx_help = true;
			check_pack_click = true;
			count -= 1;
			isSelected = false;
			packs_final[8] = false;
		}
	}
};



class catProjectile
{
public:
	Texture PeaTexture;

	struct Bullet
	{
		float x = -100.f;
		float y = -100.f;
		bool active = false;
	};
	static constexpr int MAX_BULLETS = 6;
	Bullet bullets[MAX_BULLETS];

	float pea_x = -100;
	float pea_y = -100;
	Sprite pea;
	bool pea_proj_destroy = true;

	SharedSoundBuffer shootBuff;
	SharedSound shoot_sfx;

	Clock shooting_animation_adjustment_clock;
	Clock pea_shoot_clock;

	float zomX = -100;
	float zomY = -100;

	//Constructor
	catProjectile()
	{
		PeaTexture.loadFromFile("assets/Plants/pea_proj.png");
		pea.setTexture(PeaTexture);
		pea.setScale(4, 4);

		shootBuff.loadFromFile("assets/Sounds/throw.ogg");
		shoot_sfx.setBuffer(shootBuff);
	}

	void clear()
	{
		for (int i = 0; i < MAX_BULLETS; ++i)
			bullets[i].active = false;
		pea_x = -100.f;
		pea_y = -100.f;
		pea_proj_destroy = true;
	}

	bool consumeHit(float zx, float zy)
	{
		for (int i = 0; i < MAX_BULLETS; ++i)
		{
			if (bullets[i].active &&
				bullets[i].x >= zx + 10.f && bullets[i].x <= zx + 95.f &&
				bullets[i].y >= zy + 20.f && bullets[i].y <= zy + 135.f)
			{
				bullets[i].active = false;
				return true;
			}
		}
		return false;
	}

	//Functions
	void pea_functionalty(RenderWindow& window, bool& zombie_present, int& sfx_volume, bool& pea_helper, float x, float& y, float time)
	{
		if (pea_shoot_clock.getElapsedTime().asSeconds() > time && zombie_present)
		{
			for (int i = 0; i < MAX_BULLETS; ++i)
			{
				if (!bullets[i].active)
				{
					bullets[i].x = x + 60.f;
					bullets[i].y = y + 5.f;
					bullets[i].active = true;
					break;
				}
			}

			shoot_sfx.setVolume(sfx_volume);
			shoot_sfx.play();
			pea_shoot_clock.restart();
			pea_helper = true;
			pea_proj_destroy = false;
			shooting_animation_adjustment_clock.restart();
		}

		for (int i = 0; i < MAX_BULLETS; ++i)
		{
			if (!bullets[i].active)
				continue;

			if (zombie_present && zomX > 0.f)
			{
				float tx = zomX + 35.f;
				float ty = zomY + 65.f;
				float dx = tx - bullets[i].x;
				float dy = ty - bullets[i].y;
				float dist = std::sqrt(dx * dx + dy * dy);
				if (dist > 0.1f)
				{
					const float speed = 11.5f;
					bullets[i].x += (dx / dist) * speed;
					bullets[i].y += (dy / dist) * speed;
				}
			}
			else
			{
				bullets[i].x += 12.f;
			}

			if (bullets[i].x > 1960.f || bullets[i].x < -120.f || bullets[i].y < -120.f || bullets[i].y > 1200.f)
			{
				bullets[i].active = false;
				continue;
			}

			pea.setPosition(bullets[i].x, bullets[i].y);
			window.draw(pea);
		}
	}
};
//////////////////////////////
class Projectile
{
public:
	struct Bullet
	{
		float x = -100.f;
		float y = -100.f;
		bool active = false;
	};
	static constexpr int MAX_BULLETS = 6;
	Bullet bullets[MAX_BULLETS];

	Texture PeaTexture;

	float pea_x = -100;
	float pea_y = -100;
	Sprite pea;
	bool pea_proj_destroy = true;

	SharedSoundBuffer shootBuff;
	SharedSound shoot_sfx;

	Clock shooting_animation_adjustment_clock;
	Clock pea_shoot_clock;

	//Constructor
	Projectile()
	{
		PeaTexture.loadFromFile("assets/Plants/pea_proj.png");
		pea.setTexture(PeaTexture);
		pea.setScale(4, 4);

		shootBuff.loadFromFile("assets/Sounds/throw.ogg");
		shoot_sfx.setBuffer(shootBuff);
	}

	void clear()
	{
		for (int i = 0; i < MAX_BULLETS; ++i)
			bullets[i].active = false;
		pea_x = -100.f;
		pea_y = -100.f;
		pea_proj_destroy = true;
	}

	bool consumeHit(float zx)
	{
		for (int i = 0; i < MAX_BULLETS; ++i)
		{
			if (bullets[i].active && bullets[i].x >= zx && bullets[i].x <= zx + 100.f)
			{
				bullets[i].active = false;
				return true;
			}
		}
		return false;
	}

	//Functions
	void pea_functionalty(RenderWindow& window, bool& zombie_present, int& sfx_volume, bool& pea_helper, float x, float& y, float time)
	{
		if (pea_shoot_clock.getElapsedTime().asSeconds() > time && zombie_present)
		{
			for (int i = 0; i < MAX_BULLETS; ++i)
			{
				if (!bullets[i].active)
				{
					bullets[i].x = x + 60.f;
					bullets[i].y = y + 5.f;
					bullets[i].active = true;
					break;
				}
			}

			shoot_sfx.setVolume(sfx_volume);
			shoot_sfx.play();
			pea_shoot_clock.restart();
			pea_helper = true;
			pea_proj_destroy = false;
			shooting_animation_adjustment_clock.restart();
		}

		for (int i = 0; i < MAX_BULLETS; ++i)
		{
			if (!bullets[i].active)
				continue;

			bullets[i].x += 14.f;
			if (bullets[i].x > 1960.f)
			{
				bullets[i].active = false;
				continue;
			}

			pea.setPosition(bullets[i].x, bullets[i].y);
			window.draw(pea);
		}
	}
};

class peashooter
{
	Sprite* Peashooter_idle;
	Sprite* Peashooter_shoot;

	float player_scale = 3.5;

	Clock peashooter_idle_animation_clock;
	Clock peashooter_shoot_animation_clock;


	int idle_animation_cycles = 0;
	int shoot_animation_cycles = 0;

	Texture peashooter_idle_Tex;
	int peashooter_idle_sprites = 8;
	int peashooter_idle_height = 32;
	int peashooter_idle_width = 217;
	int peashooter_idle_rows = 1;
	int peashooter_idle_cols = 8;


	Texture peashooter_shoot_Tex;
	int peashooter_shoot_sprites = 3;
	int peashooter_shoot_height = 31;
	int peashooter_shoot_width = 78;
	int peashooter_shoot_rows = 1;
	int peashooter_shoot_cols = 3;


	bool pea_helper = 1;
	Clock health_clock;


public:

	bool dead = false;
	int row_number = -2;
	Projectile pea_proj;
	bool notExisting = false;
	float position_x = 0;
	float position_y = 0;

	int depleter = 1;
	bool zombie_present = false;
	int health = 4;
	Clock health_depletion_clock;


	peashooter()
	{


		peashooter_idle_Tex.loadFromFile("assets/Plants/Peashooter_idle.png");
		peashooter_shoot_Tex.loadFromFile("assets/Plants/Peashooter_shoot.png");

		Peashooter_idle = new Sprite[peashooter_idle_sprites];
		Peashooter_shoot = new Sprite[peashooter_shoot_sprites];


		int y_factor = peashooter_idle_height / peashooter_idle_rows;
		int x_factor = peashooter_idle_width / peashooter_idle_cols;


		for (int i = 0; i < peashooter_idle_rows; i += 1)
		{
			for (int j = 0; j < peashooter_idle_cols; j += 1)
			{

				Peashooter_idle[j].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				Peashooter_idle[j].setTexture(peashooter_idle_Tex);
				Peashooter_idle[j].setScale(player_scale, player_scale);

			}
		}


		y_factor = peashooter_shoot_height / peashooter_shoot_rows;
		x_factor = peashooter_shoot_width / peashooter_shoot_cols;

		for (int i = 0; i < peashooter_shoot_rows; i += 1)
		{
			for (int j = 0; j < peashooter_shoot_cols; j += 1)
			{

				Peashooter_shoot[j].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				Peashooter_shoot[j].setTexture(peashooter_shoot_Tex);
				Peashooter_shoot[j].setScale(player_scale, player_scale);

			}
		}
	}

	void draw_peashooter(RenderWindow& window, int& row, int& sfx_volume)
	{
		row_number = row;

		pea_proj.pea_functionalty(window, zombie_present, sfx_volume, pea_helper, position_x, position_y, 1.5);

		//		cout << "\nZombie present : " << zombie_present;

		if (zombie_present && (pea_proj.shooting_animation_adjustment_clock.getElapsedTime().asSeconds() < 0.3))
		{

			if (peashooter_shoot_animation_clock.getElapsedTime().asMilliseconds() > 120)
			{
				peashooter_shoot_animation_clock.restart();
				shoot_animation_cycles += 1;
			}


			if (shoot_animation_cycles >= peashooter_shoot_sprites)
				shoot_animation_cycles = 0;


			Peashooter_shoot[shoot_animation_cycles].setPosition(position_x + 3, position_y + 4);
			window.draw(Peashooter_shoot[shoot_animation_cycles]);
		}

		/////////////////////////////////////////////////////////////////
		if (pea_proj.shooting_animation_adjustment_clock.getElapsedTime().asSeconds() >= 0.3)
		{

			if (peashooter_idle_animation_clock.getElapsedTime().asMilliseconds() > 120)
			{
				peashooter_idle_animation_clock.restart();
				idle_animation_cycles += 1;
			}


			if (idle_animation_cycles >= peashooter_idle_sprites)
				idle_animation_cycles = 0;


			Peashooter_idle[idle_animation_cycles].setPosition(position_x, position_y);
			window.draw(Peashooter_idle[idle_animation_cycles]);
		}

		/////////////////////////////////////////////////////////////////


	}

	void position_set(float x_, float y_)
	{
		if (!dead)
		{
			position_x = x_;
			position_y = y_;
		}
	}

	void end_peaShooter()
	{
		dead = true;
		health = -1;
		notExisting = true;
		position_x = -200;
		position_y = -200;
		zombie_present = false;
		pea_helper = 0;
		row_number = -10;
		pea_proj.clear();
	}

	void revive(int hp)
	{
		dead = false;
		notExisting = false;
		health = hp;
		zombie_present = false;
		pea_proj.clear();
	}

	void existence_check()
	{
		if (health <= 0 && !dead)
		{
			end_peaShooter();
		}

	}

	~peashooter()
	{
		delete[] Peashooter_idle;
	}


};

class SunFlower
{

	Sprite* Sunflower_idle;
	Texture Sunflower_idle_texture;
	float player_scale = 3.5;
	Clock sun_animation_clock;
	int animation_cycles = 0;
	bool notExisting = false;
	SharedSoundBuffer spitBuff;
	SharedSound spitSFX;



	////////////////////// simple sun

	Sprite* sunSprite;
	Texture sunTexture;
	Clock Sun_spit_clock;
	float x_sun = -100;
	float y_sun = -100;
	int animation_cycles_sun = 0;
	SharedSoundBuffer sunBuff;
	SharedSound sunSFX;
	bool sun_show = false;
	Clock actual_sun_animation_clock;
	Clock sun_drop_animation_clock;
	bool spitSFX_help = false;

public:
	bool dead = false;
	int depleter = 1;

	Clock health_depletion_clock;
	float position_x = -10;
	float position_y = -10;
	int row_number = -2;
	int health = 5;

	SunFlower()
	{

		Sunflower_idle_texture.loadFromFile("assets/Plants/sunflower.png");
		Sunflower_idle = new Sprite[6];


		int y_factor = 31 / 1; //single sprite height
		int x_factor = 186 / 6; //single sprite width


		for (int i = 0; i < 1; i += 1)
		{
			for (int j = 0; j < 6; j += 1)
			{

				Sunflower_idle[j].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				Sunflower_idle[j].setTexture(Sunflower_idle_texture);
				Sunflower_idle[j].setScale(player_scale, player_scale);

			}
		}

		//////////////////////////////////////////////////

		sunSprite = new Sprite[2];

		sunTexture.loadFromFile("assets/Accessories/sun.png");
		sunSprite[0].setTextureRect(IntRect(0, 0, 26, 26));
		sunSprite[1].setTextureRect(IntRect(26, 0, 26, 26));
		sunSprite[0].setTexture(sunTexture);
		sunSprite[1].setTexture(sunTexture);
		sunSprite[0].setScale(3, 3);
		sunSprite[1].setScale(3, 3);

		sunBuff.loadFromFile("assets/Sounds/sun.ogg");
		sunSFX.setBuffer(sunBuff);

		spitBuff.loadFromFile("assets/Sounds/sun_spit.ogg");
		spitSFX.setBuffer(spitBuff);


	}

	void draw_sun_Flower(RenderWindow& window, int& row, int& sfx_volume, int& sun_count)
	{
		if (!notExisting)
		{
			row_number = row;

			if (sun_animation_clock.getElapsedTime().asMilliseconds() > 120)
			{
				sun_animation_clock.restart();
				animation_cycles += 1;
			}


			if (animation_cycles >= 6)
				animation_cycles = 0;


			Sunflower_idle[animation_cycles].setPosition(position_x + 3, position_y + 4);
			window.draw(Sunflower_idle[animation_cycles]);

			sun_throw(window, sfx_volume, sun_count);
		}
	}

	void position_set(float x_, float y_)
	{
		if (!dead)
		{

			if (sun_show)
			{
				x_sun = x_;
				y_sun = y_;
			}
			position_x = x_;
			position_y = y_;
		}
	}

	void sun_throw(RenderWindow& window, int& sfx_volume, int& sun_count)
	{

		if (Sun_spit_clock.getElapsedTime().asSeconds() >= 25)
		{
			spitSFX_help = true;
			Sun_spit_clock.restart();
			sun_show = false;
		}

		else if (Sun_spit_clock.getElapsedTime().asSeconds() >= 15)
		{
			if (spitSFX_help)
			{
				spitSFX.setVolume(sfx_volume);
				spitSFX.play();
				spitSFX_help = false;
			}

			sun_show = true;
		}

		if (sun_show)
		{
			sun_drop_animation(window);
		}

		if (!sun_show)
		{
			sun_drop_animation_clock.restart();
		}

		if (
			window.mapPixelToCoords(Mouse::getPosition(window)).x > x_sun && window.mapPixelToCoords(Mouse::getPosition(window)).x < x_sun + 70 &&
			window.mapPixelToCoords(Mouse::getPosition(window)).y > y_sun && window.mapPixelToCoords(Mouse::getPosition(window)).y < y_sun + 70 &&
			Mouse::isButtonPressed(Mouse::Left) && sun_show
			)
		{
			Sun_spit_clock.restart();

			spitSFX_help = true;

			sun_count += 25;
			sun_show = false;
			sunSFX.setVolume(sfx_volume);
			sunSFX.play();
		}


	}

	void sun_drop_animation(RenderWindow& window)
	{

		if (actual_sun_animation_clock.getElapsedTime().asMilliseconds() > 400)
		{
			actual_sun_animation_clock.restart();
			animation_cycles_sun += 1;
		}

		if (animation_cycles_sun >= 2)
			animation_cycles_sun = 0;


		sunSprite[animation_cycles_sun].setPosition(x_sun, y_sun + 40);
		window.draw(sunSprite[animation_cycles_sun]);

	}

	void end_sunflower()
	{
		health = -1;
		notExisting = true;
		position_x = -200;
		position_y = -200;
		row_number = -10;
		dead = true;
	}

	void revive(int hp)
	{
		dead = false;
		notExisting = false;
		health = hp;
		sun_show = false;
		spitSFX_help = false;
		Sun_spit_clock.restart();
	}

	void existence_check()
	{
		if (health <= 0 && !dead)
		{
			end_sunflower();
		}
	}
	~SunFlower()
	{
		delete[]Sunflower_idle;
	}
};

//////////////////////////////////
class peashooter2
{
	Sprite* Peashooter2_idle;
	Sprite* Peashooter2_shoot;

	float player_scale = 3.5;

	Clock peashooter2_idle_animation_clock;
	Clock peashooter2_shoot_animation_clock;


	int idle2_animation_cycles = 0;
	int shoot2_animation_cycles = 0;

	Texture peashooter2_idle_Tex;
	int peashooter2_idle_sprites = 5;
	int peashooter2_idle_height = 31;
	int peashooter2_idle_width = 175;
	int peashooter2_idle_rows = 1;
	int peashooter2_idle_cols = 5;


	Texture peashooter2_shoot_Tex;
	int peashooter2_shoot_sprites = 2;
	int peashooter2_shoot_height = 30;
	int peashooter2_shoot_width = 67;
	int peashooter2_shoot_rows = 1;
	int peashooter2_shoot_cols = 2;


	bool pea_helper = 1;
	Clock health_clock;


public:

	bool dead = false;
	int row_number = -2;
	Projectile pea_proj1;
	Projectile pea_proj2;
	bool notExisting = false;
	float position_x = 0;
	float position_y = 0;

	int depleter = 1;
	bool zombie_present = false;
	int health = 7;
	Clock health_depletion_clock;


	peashooter2()
	{

		health = 7;



		peashooter2_idle_Tex.loadFromFile("assets/Plants/rep.png");
		peashooter2_shoot_Tex.loadFromFile("assets/Plants/rep_shoot.png");

		Peashooter2_idle = new Sprite[peashooter2_idle_sprites];
		Peashooter2_shoot = new Sprite[peashooter2_shoot_sprites];


		int y_factor = peashooter2_idle_height / peashooter2_idle_rows;
		int x_factor = peashooter2_idle_width / peashooter2_idle_cols;


		for (int i = 0; i < peashooter2_idle_rows; i += 1)
		{
			for (int j = 0; j < peashooter2_idle_cols; j += 1)
			{

				Peashooter2_idle[j].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				Peashooter2_idle[j].setTexture(peashooter2_idle_Tex);
				Peashooter2_idle[j].setScale(player_scale, player_scale);

			}
		}


		y_factor = peashooter2_shoot_height / peashooter2_shoot_rows;
		x_factor = peashooter2_shoot_width / peashooter2_shoot_cols;

		for (int i = 0; i < peashooter2_shoot_rows; i += 1)
		{
			for (int j = 0; j < peashooter2_shoot_cols; j += 1)
			{

				Peashooter2_shoot[j].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				Peashooter2_shoot[j].setTexture(peashooter2_shoot_Tex);
				Peashooter2_shoot[j].setScale(player_scale, player_scale);

			}
		}
	}

	void draw_peashooter2(RenderWindow& window, int& row, int& sfx_volume)
	{
		row_number = row;
		{
			pea_proj1.pea_functionalty(window, zombie_present, sfx_volume, pea_helper, position_x, position_y, 1.5);
			pea_proj2.pea_functionalty(window, zombie_present, sfx_volume, pea_helper, position_x - 40, position_y, 1.5);
		}

		if (zombie_present && (pea_proj1.shooting_animation_adjustment_clock.getElapsedTime().asSeconds() < 0.2))
		{

			if (peashooter2_shoot_animation_clock.getElapsedTime().asMilliseconds() > 120)
			{
				peashooter2_shoot_animation_clock.restart();
				shoot2_animation_cycles += 1;
			}


			if (shoot2_animation_cycles >= peashooter2_shoot_sprites)
				shoot2_animation_cycles = 0;


			Peashooter2_shoot[shoot2_animation_cycles].setPosition(position_x + 3, position_y + 4);
			window.draw(Peashooter2_shoot[shoot2_animation_cycles]);
		}

		/////////////////////////////////////////////////////////////////
		if (pea_proj1.shooting_animation_adjustment_clock.getElapsedTime().asSeconds() >= 0.2)
		{

			if (peashooter2_idle_animation_clock.getElapsedTime().asMilliseconds() > 120)
			{
				peashooter2_idle_animation_clock.restart();
				idle2_animation_cycles += 1;
			}


			if (idle2_animation_cycles >= peashooter2_idle_sprites)
				idle2_animation_cycles = 0;


			Peashooter2_idle[idle2_animation_cycles].setPosition(position_x, position_y);
			window.draw(Peashooter2_idle[idle2_animation_cycles]);
		}

		/////////////////////////////////////////////////////////////////


	}

	void position_set(float x_, float y_)
	{
		if (!dead)
		{
			position_x = x_;
			position_y = y_;
		}
	}

	void end_peaShooter2()
	{
		dead = true;
		health = -1;
		notExisting = true;
		position_x = -200;
		position_y = -200;
		zombie_present = false;
		pea_helper = 0;

		row_number = -10;
		pea_proj1.clear();
		pea_proj2.clear();
	}

	void revive(int hp)
	{
		dead = false;
		notExisting = false;
		health = hp;
		zombie_present = false;
		pea_proj1.clear();
		pea_proj2.clear();
	}

	void existence_check()
	{
		if (health <= 0 && !dead)
		{
			end_peaShooter2();
		}

	}

	~peashooter2()
	{
		delete[] Peashooter2_idle;
	}


};

class Cattail
{
	Sprite* Peashooter_idle;
	Sprite* Peashooter_shoot;

	float player_scale = 3.5;

	Clock peashooter_idle_animation_clock;
	Clock peashooter_shoot_animation_clock;


	int idle_animation_cycles = 0;
	int shoot_animation_cycles = 0;

	Texture peashooter_idle_Tex;
	int peashooter_idle_sprites = 5;
	int peashooter_idle_height = 32;
	int peashooter_idle_width = 215;
	int peashooter_idle_rows = 1;
	int peashooter_idle_cols = 5;


	Texture peashooter_shoot_Tex;
	int peashooter_shoot_sprites = 4;
	int peashooter_shoot_height = 32;
	int peashooter_shoot_width = 178;
	int peashooter_shoot_rows = 1;
	int peashooter_shoot_cols = 4;


	bool pea_helper = 1;
	Clock health_clock;


public:

	bool dead = false;
	int row_number = -2;
	catProjectile pea_proj;
	bool notExisting = false;
	float position_x = 0;
	float position_y = 0;

	int depleter = 1;
	bool zombie_present = false;
	int health = 4;
	Clock health_depletion_clock;


	Cattail()
	{
		pea_proj.PeaTexture.loadFromFile("assets/Plants/cat_proj.png");
		pea_proj.pea.setTexture(pea_proj.PeaTexture);

		peashooter_idle_Tex.loadFromFile("assets/Plants/cat.png");
		peashooter_shoot_Tex.loadFromFile("assets/Plants/cat_throw.png");

		Peashooter_idle = new Sprite[peashooter_idle_sprites];
		Peashooter_shoot = new Sprite[peashooter_shoot_sprites];


		int y_factor = peashooter_idle_height / peashooter_idle_rows;
		int x_factor = peashooter_idle_width / peashooter_idle_cols;


		for (int i = 0; i < peashooter_idle_rows; i += 1)
		{
			for (int j = 0; j < peashooter_idle_cols; j += 1)
			{

				Peashooter_idle[j].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				Peashooter_idle[j].setTexture(peashooter_idle_Tex);
				Peashooter_idle[j].setScale(player_scale, player_scale);

			}
		}


		y_factor = peashooter_shoot_height / peashooter_shoot_rows;
		x_factor = peashooter_shoot_width / peashooter_shoot_cols;

		for (int i = 0; i < peashooter_shoot_rows; i += 1)
		{
			for (int j = 0; j < peashooter_shoot_cols; j += 1)
			{

				Peashooter_shoot[j].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				Peashooter_shoot[j].setTexture(peashooter_shoot_Tex);
				Peashooter_shoot[j].setScale(player_scale, player_scale);

			}
		}
	}

	void draw_peashooter(RenderWindow& window, int& row, int& sfx_volume)
	{
		row_number = row;

		pea_proj.pea_functionalty(window, zombie_present, sfx_volume, pea_helper, position_x, position_y, 1);

		//		cout << "\nZombie present : " << zombie_present;

		if (zombie_present && (pea_proj.shooting_animation_adjustment_clock.getElapsedTime().asSeconds() < 0.3))
		{

			if (peashooter_shoot_animation_clock.getElapsedTime().asMilliseconds() > 120)
			{
				peashooter_shoot_animation_clock.restart();
				shoot_animation_cycles += 1;
			}


			if (shoot_animation_cycles >= peashooter_shoot_sprites)
				shoot_animation_cycles = 0;


			Peashooter_shoot[shoot_animation_cycles].setPosition(position_x - 40, position_y + 4);
			window.draw(Peashooter_shoot[shoot_animation_cycles]);
		}

		/////////////////////////////////////////////////////////////////
		if (pea_proj.shooting_animation_adjustment_clock.getElapsedTime().asSeconds() >= 0.3)
		{

			if (peashooter_idle_animation_clock.getElapsedTime().asMilliseconds() > 120)
			{
				peashooter_idle_animation_clock.restart();
				idle_animation_cycles += 1;
			}


			if (idle_animation_cycles >= peashooter_idle_sprites)
				idle_animation_cycles = 0;


			Peashooter_idle[idle_animation_cycles].setPosition(position_x - 40, position_y);
			window.draw(Peashooter_idle[idle_animation_cycles]);
		}

		/////////////////////////////////////////////////////////////////


	}

	void position_set(float x_, float y_)
	{
		if (!dead)
		{
			position_x = x_;
			position_y = y_;
		}
	}

	void end_peaShooter()
	{
		dead = true;
		health = -1;
		notExisting = true;
		position_x = -200;
		position_y = -200;
		zombie_present = false;
		pea_helper = 0;
		row_number = -10;
		pea_proj.clear();
	}

	void revive(int hp)
	{
		dead = false;
		notExisting = false;
		health = hp;
		zombie_present = false;
		pea_proj.clear();
	}

	void existence_check()
	{
		if (health <= 0 && !dead)
		{
			end_peaShooter();
		}

	}

	~Cattail()
	{
		delete[] Peashooter_idle;
	}


};

class Wallnut
{
	Sprite* wallnuts;

	float player_scale = 3.5;

	Clock animation_clock;


	int animation_cycles_a = 0;
	int animation_cycles_b = 5;
	int animation_cycles_c = 10;

	Texture wallnut_Tex;

public:

	bool dead = false;
	int row_number = -2;
	bool notExisting = false;
	float position_x = 0;
	float position_y = 0;

	int health = 30;
	Clock health_depletion_clock;


	Wallnut()
	{


		wallnut_Tex.loadFromFile("assets/Plants/wall.png");

		wallnuts = new Sprite[15];

		float y_factor = (90 / 3);
		float x_factor = 135 / 5;


		int n = 0;

		for (int i = 0; i < 3; i += 1)
		{
			for (int j = 0; j < 5; j += 1)
			{
				if (n == 15)break;
				wallnuts[n].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				wallnuts[n].setTexture(wallnut_Tex);
				wallnuts[n].setScale(player_scale, player_scale);
				n += 1;
			}
			if (n == 15)break;
		}


	}







	void draw_wall(RenderWindow& window, int& row, int& sfx_volume)
	{
		row_number = row;

		if (health >= 20)
		{
			if (animation_clock.getElapsedTime().asMilliseconds() > 120)
			{
				animation_clock.restart();
				animation_cycles_a += 1;
			}


			if (animation_cycles_a >= 5)
				animation_cycles_a = 0;


			wallnuts[animation_cycles_a].setPosition(position_x, position_y);
			window.draw(wallnuts[animation_cycles_a]);
		}

		else if (health < 20 && health > 10)
		{
			if (animation_clock.getElapsedTime().asMilliseconds() > 120)
			{
				animation_clock.restart();
				animation_cycles_b += 1;
			}

			if (animation_cycles_b >= 10)
				animation_cycles_b = 5;

			wallnuts[animation_cycles_b].setPosition(position_x, position_y);
			window.draw(wallnuts[animation_cycles_b]);
		}

		else
		{
			if (animation_clock.getElapsedTime().asMilliseconds() > 120)
			{
				animation_clock.restart();
				animation_cycles_c += 1;
			}

			if (animation_cycles_c >= 15)
				animation_cycles_c = 10;


			wallnuts[animation_cycles_c].setPosition(position_x, position_y);
			window.draw(wallnuts[animation_cycles_c]);

		}

		/////////////////////////////////////////////////////////////////


	}

	void position_set(float x_, float y_)
	{
		if (!dead)
		{
			position_x = x_;
			position_y = y_;
		}
	}

	void end_wallnut()
	{
		dead = true;
		health = -1;
		notExisting = true;
		position_x = -200;
		position_y = -200;
		row_number = -10;

	}

	void revive(int hp)
	{
		dead = false;
		notExisting = false;
		health = hp;
	}

	void existence_check()
	{
		if (health <= 0 && !dead)
		{
			end_wallnut();
		}

	}

	~Wallnut()
	{
		delete[] wallnuts;
	}


};

class snow_peashooter
{
	Sprite* snow_Peashooter_idle;
	Sprite* snow_Peashooter_shoot;

	float player_scale = 3.5;

	Clock snow_peashooter_idle_animation_clock;
	Clock snow_peashooter_shoot_animation_clock;


	int idle_animation_cycles = 0;
	int shoot_animation_cycles = 0;

	Texture snow_peashooter_idle_Tex;
	int snow_peashooter_idle_sprites = 8;
	int snow_peashooter_idle_height = 32;
	int snow_peashooter_idle_width = 241;
	int snow_peashooter_idle_rows = 1;
	int snow_peashooter_idle_cols = 8;


	Texture snow_peashooter_shoot_Tex;
	int snow_peashooter_shoot_sprites = 3;
	int snow_peashooter_shoot_height = 29;
	int snow_peashooter_shoot_width = 89;
	int snow_peashooter_shoot_rows = 1;
	int snow_peashooter_shoot_cols = 3;


	bool pea_helper = 1;
	Clock health_clock;


public:

	bool dead = false;
	int row_number = -2;
	Projectile snow_proj;
	bool notExisting = false;
	float position_x = 0;
	float position_y = 0;


	bool zombie_present = false;
	int health = 4;
	Clock health_depletion_clock;


	snow_peashooter()
	{
		snow_proj.PeaTexture.loadFromFile("assets/Plants/snow_proj.png");

		snow_peashooter_idle_Tex.loadFromFile("assets/Plants/snow_idle.png");
		snow_peashooter_shoot_Tex.loadFromFile("assets/Plants/snow_shoot.png");

		snow_Peashooter_idle = new Sprite[snow_peashooter_idle_sprites];
		snow_Peashooter_shoot = new Sprite[snow_peashooter_shoot_sprites];


		int y_factor = snow_peashooter_idle_height / snow_peashooter_idle_rows;
		int x_factor = snow_peashooter_idle_width / snow_peashooter_idle_cols;


		for (int i = 0; i < snow_peashooter_idle_rows; i += 1)
		{
			for (int j = 0; j < snow_peashooter_idle_cols; j += 1)
			{

				snow_Peashooter_idle[j].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				snow_Peashooter_idle[j].setTexture(snow_peashooter_idle_Tex);
				snow_Peashooter_idle[j].setScale(player_scale, player_scale);

			}
		}


		y_factor = snow_peashooter_shoot_height / snow_peashooter_shoot_rows;
		x_factor = snow_peashooter_shoot_width / snow_peashooter_shoot_cols;

		for (int i = 0; i < snow_peashooter_shoot_rows; i += 1)
		{
			for (int j = 0; j < snow_peashooter_shoot_cols; j += 1)
			{

				snow_Peashooter_shoot[j].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				snow_Peashooter_shoot[j].setTexture(snow_peashooter_shoot_Tex);
				snow_Peashooter_shoot[j].setScale(player_scale, player_scale);

			}
		}
	}

	void draw_peashooter(RenderWindow& window, int& row, int& sfx_volume)
	{
		row_number = row;

		snow_proj.pea_functionalty(window, zombie_present, sfx_volume, pea_helper, position_x, position_y, 1.5);

		//		cout << "\nZombie present : " << zombie_present;

		if (zombie_present && (snow_proj.shooting_animation_adjustment_clock.getElapsedTime().asSeconds() < 0.3))
		{

			if (snow_peashooter_shoot_animation_clock.getElapsedTime().asMilliseconds() > 120)
			{
				snow_peashooter_shoot_animation_clock.restart();
				shoot_animation_cycles += 1;
			}


			if (shoot_animation_cycles >= snow_peashooter_shoot_sprites)
				shoot_animation_cycles = 0;


			snow_Peashooter_shoot[shoot_animation_cycles].setPosition(position_x + 3, position_y + 4);
			window.draw(snow_Peashooter_shoot[shoot_animation_cycles]);
		}

		/////////////////////////////////////////////////////////////////
		if (snow_proj.shooting_animation_adjustment_clock.getElapsedTime().asSeconds() >= 0.3)
		{

			if (snow_peashooter_idle_animation_clock.getElapsedTime().asMilliseconds() > 120)
			{
				snow_peashooter_idle_animation_clock.restart();
				idle_animation_cycles += 1;
			}


			if (idle_animation_cycles >= snow_peashooter_idle_sprites)
				idle_animation_cycles = 0;


			snow_Peashooter_idle[idle_animation_cycles].setPosition(position_x, position_y);
			window.draw(snow_Peashooter_idle[idle_animation_cycles]);
		}

		/////////////////////////////////////////////////////////////////


	}

	void position_set(float x_, float y_)
	{
		if (!dead)
		{
			position_x = x_;
			position_y = y_;
		}
	}

	void end_peaShooter()
	{
		dead = true;
		health = -1;
		notExisting = true;
		position_x = -200;
		position_y = -200;
		zombie_present = false;
		pea_helper = 0;
		row_number = -10;
		snow_proj.clear();
	}

	void revive(int hp)
	{
		dead = false;
		notExisting = false;
		health = hp;
		zombie_present = false;
		snow_proj.clear();
	}

	void existence_check()
	{
		if (health <= 0 && !dead)
		{
			end_peaShooter();
		}

	}

	~snow_peashooter()
	{
		delete[] snow_Peashooter_idle;
	}


};

class FumeShroom
{
	Sprite* Peashooter_idle;
	Sprite* Peashooter_shoot;

	float player_scale = 3.5;

	Clock peashooter_idle_animation_clock;
	Clock peashooter_shoot_animation_clock;


	int idle_animation_cycles = 0;
	int shoot_animation_cycles = 0;

	Texture peashooter_idle_Tex;
	int peashooter_idle_sprites = 4;
	int peashooter_idle_height = 32;
	int peashooter_idle_width = 135;
	int peashooter_idle_rows = 1;
	int peashooter_idle_cols = 4;


	Texture peashooter_shoot_Tex;
	int peashooter_shoot_sprites = 4;
	int peashooter_shoot_height = 32;
	int peashooter_shoot_width = 165;
	int peashooter_shoot_rows = 1;
	int peashooter_shoot_cols = 4;


	bool pea_helper = 1;
	Clock health_clock;


public:

	bool dead = false;
	int row_number = -2;
	Projectile pea_proj;
	bool notExisting = false;
	float position_x = 0;
	float position_y = 0;

	int depleter = 1;
	bool zombie_present = false;
	int health = 4;
	Clock health_depletion_clock;


	FumeShroom()
	{

		pea_proj.PeaTexture.loadFromFile("assets/Plants/fume_proj.png");
		pea_proj.pea.setTexture(pea_proj.PeaTexture);

		peashooter_idle_Tex.loadFromFile("assets/Plants/fume_idle.png");
		peashooter_shoot_Tex.loadFromFile("assets/Plants/fume_shoot.png");

		Peashooter_idle = new Sprite[peashooter_idle_sprites];
		Peashooter_shoot = new Sprite[peashooter_shoot_sprites];


		int y_factor = peashooter_idle_height / peashooter_idle_rows;
		int x_factor = peashooter_idle_width / peashooter_idle_cols;


		for (int i = 0; i < peashooter_idle_rows; i += 1)
		{
			for (int j = 0; j < peashooter_idle_cols; j += 1)
			{

				Peashooter_idle[j].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				Peashooter_idle[j].setTexture(peashooter_idle_Tex);
				Peashooter_idle[j].setScale(player_scale, player_scale);

			}
		}


		y_factor = peashooter_shoot_height / peashooter_shoot_rows;
		x_factor = peashooter_shoot_width / peashooter_shoot_cols;

		for (int i = 0; i < peashooter_shoot_rows; i += 1)
		{
			for (int j = 0; j < peashooter_shoot_cols; j += 1)
			{

				Peashooter_shoot[j].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				Peashooter_shoot[j].setTexture(peashooter_shoot_Tex);
				Peashooter_shoot[j].setScale(player_scale, player_scale);

			}
		}
	}

	void draw_peashooter(RenderWindow& window, int& row, int& sfx_volume)
	{
		row_number = row;

		pea_proj.pea_functionalty(window, zombie_present, sfx_volume, pea_helper, position_x, position_y, 1.5);

		//		cout << "\nZombie present : " << zombie_present;

		if (zombie_present && (pea_proj.shooting_animation_adjustment_clock.getElapsedTime().asSeconds() < 0.4))
		{

			if (peashooter_shoot_animation_clock.getElapsedTime().asMilliseconds() > 120)
			{
				peashooter_shoot_animation_clock.restart();
				shoot_animation_cycles += 1;
			}


			if (shoot_animation_cycles >= peashooter_shoot_sprites)
				shoot_animation_cycles = 0;


			Peashooter_shoot[shoot_animation_cycles].setPosition(position_x + 3, position_y - 20);
			window.draw(Peashooter_shoot[shoot_animation_cycles]);
		}

		/////////////////////////////////////////////////////////////////
		if (pea_proj.shooting_animation_adjustment_clock.getElapsedTime().asSeconds() >= 0.4)
		{

			if (peashooter_idle_animation_clock.getElapsedTime().asMilliseconds() > 120)
			{
				peashooter_idle_animation_clock.restart();
				idle_animation_cycles += 1;
			}


			if (idle_animation_cycles >= peashooter_idle_sprites)
				idle_animation_cycles = 0;


			Peashooter_idle[idle_animation_cycles].setPosition(position_x - 2, position_y - 10);
			window.draw(Peashooter_idle[idle_animation_cycles]);
		}

		/////////////////////////////////////////////////////////////////


	}

	void position_set(float x_, float y_)
	{
		if (!dead)
		{
			position_x = x_;
			position_y = y_;
		}
	}

	void end_peaShooter()
	{
		dead = true;
		health = -1;
		notExisting = true;
		position_x = -200;
		position_y = -200;
		zombie_present = false;
		pea_helper = 0;
		row_number = -10;
		pea_proj.clear();
	}

	void revive(int hp)
	{
		dead = false;
		notExisting = false;
		health = hp;
		zombie_present = false;
		pea_proj.clear();
	}

	void existence_check()
	{
		if (health <= 0 && !dead)
		{
			end_peaShooter();
		}

	}

	~FumeShroom()
	{
		delete[] Peashooter_idle;
	}


};

class Cherry
{
	Clock animation_clock;

	Texture c1;
	Texture c2;

	Sprite* cherry1;


	float player_scale = 3.5;

public:

	int animation_cycles = 0;
	char identifier = 'B';

	int row_number = -10;
	Clock main_clock;
	float position_x = -100;
	float position_y = -100;

	bool exp = true;
	SharedSound expSFX;
	SharedSoundBuffer expBuff;


	Cherry()
	{

		c1.loadFromFile("assets/Plants/cherry1.png");
		c2.loadFromFile("assets/Plants/cherry2.png");

		cherry1 = new Sprite[10];


		int y_factor = 36;
		int x_factor = 209 / 4;


		for (int i = 0; i < 1; i += 1)
		{
			for (int j = 0; j < 4; j += 1)
			{

				cherry1[j].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				cherry1[j].setTexture(c1);
				cherry1[j].setScale(player_scale, player_scale);

			}
		}


		y_factor = 134 / 2;
		x_factor = 465 / 5;
		int n = 4;

		for (int i = 0; i < 2; i += 1)
		{
			for (int j = 0; j < 5; j += 1)
			{

				if (n == 10)break;
				cherry1[n].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				cherry1[n].setTexture(c2);
				cherry1[n].setScale(player_scale, player_scale);
				n += 1;
			}
			if (n == 10)break;
		}

		expBuff.loadFromFile("assets/Sounds/explosion.ogg");
		expSFX.setBuffer(expBuff);
	}

	void draw_peashooter(RenderWindow& window, int& row, int& sfx_volume)
	{

		if (main_clock.getElapsedTime().asSeconds() >= 0.4 && exp)
		{
			exp = false;
			expSFX.setVolume(sfx_volume);
			expSFX.play();
		}

		if (main_clock.getElapsedTime().asSeconds() <= 1.7)
		{
			row_number = row;


			if (animation_clock.getElapsedTime().asMilliseconds() > 150)
			{
				animation_clock.restart();
				animation_cycles += 1;
			}

			if (animation_cycles >= 10)
				animation_cycles = 9;

			if (animation_cycles > 3)
				cherry1[animation_cycles].setPosition(position_x - 70, position_y - 40);
			else
				cherry1[animation_cycles].setPosition(position_x + 3, position_y + 4);
			window.draw(cherry1[animation_cycles]);

		}

	}

	void position_set(float x_, float y_)
	{

		if (main_clock.getElapsedTime().asSeconds() <= 2)
		{
			position_x = x_;
			position_y = y_;
		}
	}
};

class Blover
{
	Clock animation_clock;

	Texture c1;

	Sprite* cherry1;


	float player_scale = 2.5;

public:

	int animation_cycles = 0;
	char identifier = 'V';

	int row_number = -10;
	Clock main_clock;
	float position_x = -100;
	float position_y = -100;

	bool exp = true;
	SharedSound expSFX;
	SharedSoundBuffer expBuff;


	Blover()
	{

		c1.loadFromFile("assets/Plants/clover.png");

		cherry1 = new Sprite[16];


		int y_factor = 228 / 4;
		int x_factor = 275 / 5;
		int n = 0;

		for (int i = 0; i < 4; i += 1)
		{
			for (int j = 0; j < 5; j += 1)
			{

				if (n == 16)break;
				cherry1[n].setTextureRect(IntRect(j * x_factor, i * y_factor, x_factor, y_factor));
				cherry1[n].setTexture(c1);
				cherry1[n].setScale(player_scale, player_scale);
				n += 1;
			}
			if (n == 16)break;
		}

		expBuff.loadFromFile("assets/Sounds/blover.ogg");
		expSFX.setBuffer(expBuff);
	}

	void draw_peashooter(RenderWindow& window, int& row, int& sfx_volume)
	{

		if (main_clock.getElapsedTime().asSeconds() >= 0.6 && exp)
		{
			exp = false;
			expSFX.setVolume(sfx_volume);
			expSFX.play();
		}

		if (main_clock.getElapsedTime().asSeconds() <= 1.7)
		{
			row_number = row;


			if (animation_clock.getElapsedTime().asMilliseconds() > 100)
			{
				animation_clock.restart();
				animation_cycles += 1;
			}

			if (animation_cycles >= 16)
				animation_cycles = 15;

			cherry1[animation_cycles].setPosition(position_x - 30, position_y - 20);
			window.draw(cherry1[animation_cycles]);

		}

	}

	void position_set(float x_, float y_)
	{

		if (main_clock.getElapsedTime().asSeconds() <= 2)
		{
			position_x = x_;
			position_y = y_;
		}
	}
};

class PLANTS
{
public:

	snow_peashooter* snowPlant;
	peashooter* testPlant;
	FumeShroom* fumePlant;
	Wallnut* wallnuts;
	Cattail* cats;
	peashooter2* repeater;
	SunFlower* sunflowers;
	Cherry lev_cherry;
	Blover lev_blover;

	Pea_shooter_seedPacket pea_packet;
	snow_shooter_seedPacket snow_packet;
	fume_shooter_seedPacket fume_pack;
	Pea2_shooter_seedPacket pea2_packet;
	sun_flower_seed_packet sun_pack;
	cattail_seedPacket cat_pack;
	wall_seedPacket wall_pack;
	cherry_seedPacket cherry_pack;
	blover_seedPacket blover_pack;


	PLANTS()
	{
		testPlant = new peashooter[45];
		snowPlant = new snow_peashooter[45];
		sunflowers = new SunFlower[45];
		repeater = new peashooter2[45];
		wallnuts = new Wallnut[45];
		cats = new Cattail[45];
		fumePlant = new FumeShroom[45];
	}

	~PLANTS()
	{
		delete[]testPlant;
		delete[]snowPlant;
		delete[]sunflowers;
		delete[]repeater;
		delete[]wallnuts;
		delete[]cats;
		delete[]fumePlant;
	}


};
