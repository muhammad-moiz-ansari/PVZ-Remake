#pragma once
using namespace std;
using namespace sf;

/*
	Windows:

	Window 1: Home screen
	Window 2: Main Menu
	Window 3: New Game
	Window 4: Continue
	Window 5: Options
	Window 6: Instructions
	Window 7: Credits
	Window 8: High scores
	(Window 9: Controls)
*/

class Menu
{
private:
	int screen;
	int numofmenus;
	int charsize, charx, chary;
	
	sf::Font font;
	sf::Text* MenuText;

	//Buttons
	int numbuttons,
		button_height,
		button_length;
	sf::Texture* buttons_texture;
	sf::Sprite* buttons_sprite;

	// Buttons Main Menu
	int linex,
		line1y,
		line2y,
		linegapx,
		linegapy;

	//Options
	int options_pm_size,
		optionsx, optionsy,
		options_x,
		options_gapx, 
		options_y, 
		options_gapy,
		options_backx, options_backy,
		numofoptions,
		//Music pointer
		options_musicx, options_musicy,
		//Sound pointer
		options_soundx, options_soundy,
		//Cursor
		options_cursor_jump, options_cursor_l,
		options_cursor_m, options_cursor_s;
	sf::Texture* options_texture;
	sf::Sprite* options_sprite;

	//Instructions
	sf::Texture* instructions_texture;
	sf::Sprite* instructions_sprite;
	int instructions_x, instructions_y;
	sf::Text* escape_text;

	/////////////////////
	//                 //
	//     Credits     //
	//                 //
	/////////////////////
	sf::Texture* credits_texture;
	sf::Sprite* credits_sprite;
	int credits_x, credits_y;

public:
	Menu(float x = 1920, float y = 1080);

	//Setters
	void setWindow(int win);

	//Getters
	int getWindow();
	int getNumOfMenus();
	Text getMenuText(int index);

	int getNumOfButtons();
	Sprite getButtonSprite(int index);

	int getNumOfOptions();
	Sprite getOptionsSprite(int index);

	Sprite getInstructionsSprite();
	Text getEscapeText();

	Sprite getCreditsSprite();

	//Functions:
	void checkWindow();
	void drawMenu();
	void checkMenuMousePosition(RenderWindow& window);
	void checkOptionsMousePosition(RenderWindow& window);
	void scrollingInstructions(View& view, RenderWindow& window, Event& events, Sprite& home_s);
	void scrollingCredits(View& view, RenderWindow& window, Event& events, Sprite& home_s);

	//Destructor:
	~Menu();
};

Menu::Menu(float x, float y)
{
	//Initializing values
	screen = 1;
	numofmenus = 6;

	//////////////////
	//				//
	//     Text     //
	//				//
	//////////////////

	//Text
	charsize = 45;
	charx = 20;
	chary = 16;
	MenuText = new Text[1];

	//Loading font
	font.loadFromFile("Data/Fonts/Dwarven PVZ Font.ttf");

	//Text Initialization
	for (int i = 0; i < 1; ++i)
	{
		MenuText[i].setFont(font);
		MenuText[i].setFillColor(Color::White);
		MenuText[i].setCharacterSize(charsize);
	}
	//Exit Game Text
	MenuText[0].setString("Press Escape to Exit");
	MenuText[0].setPosition(charx, chary);

	//Buttons:
	button_height = 89;
	button_length = 338;


	//////////////////////////
	//						//
	//     Menu Buttons     //
	//						//
	//////////////////////////

	numbuttons = 6;
	buttons_texture = new Texture[numbuttons];
	buttons_sprite = new Sprite[numbuttons];

	//Buttons:
	/*
	0. New Game
	1. Continue
	2. Options
	3. Instructions
	4. Credits
	5. High Scores
	*/

	// Lines Main Menu
	linex = 730;
	linegapx = 183;
	line1y = 740;	//710;
	linegapy = 115;
	line2y = line1y + linegapy;	//840;

	//Loading Buttons
	buttons_texture[0].loadFromFile("Data/Accessories/buttons/newgame.png");
	buttons_texture[1].loadFromFile("Data/Accessories/buttons/continue.png");
	buttons_texture[2].loadFromFile("Data/Accessories/buttons/options.png");
	buttons_texture[3].loadFromFile("Data/Accessories/buttons/instructions.png");
	buttons_texture[4].loadFromFile("Data/Accessories/buttons/credits.png");
	buttons_texture[5].loadFromFile("Data/Accessories/buttons/highscores.png");

	for (int i = 0; i < numbuttons; ++i)
		buttons_sprite[i].setTexture(buttons_texture[i]);

	buttons_sprite[0].setPosition(linex + linegapx * 0, line1y);
	buttons_sprite[1].setPosition(linex + linegapx * 2, line1y);
	buttons_sprite[2].setPosition(linex + linegapx * 4, line1y);
	buttons_sprite[3].setPosition(linex + linegapx * 0, line2y);
	buttons_sprite[4].setPosition(linex + linegapx * 2, line2y);
	buttons_sprite[5].setPosition(linex + linegapx * 4, line2y);


	/////////////////////
	//			       //
	//     Options     //
	//				   //
	/////////////////////

	//Options:

	numofoptions = 8;
	options_texture = new Texture[numofoptions];
	options_sprite = new Sprite[numofoptions];

	/*
	0: Options menu
	1: Music Plus button
	2: Sound Plus button
	3: Music Minus button
	4: Sound Minus button
	5: Back button
	6: Music p
	7: Sound p
	*/

	//Options:
	//Window Pos
	optionsx = 298;
	optionsy = 80;		//158;

	//Plus, Minus btn Size
	options_pm_size = 56;

	//Plus,Minus btn Pos
	options_x = optionsx + 1077;	// 1375;
	options_gapx = 73;
	options_y = optionsy + 193;	 // 351;
	options_gapy = 89;

	//Music pointer
	options_musicx = optionsx + 682;	//980 to 1300
	options_musicy = options_y;

	//Sound pointer
	options_soundx = optionsx + 682;	//980 to 1300
	options_soundy = options_y + options_gapy;

	//Cursor
	options_cursor_jump = 32;
	options_cursor_l = 10;
	options_cursor_m = 0;
	options_cursor_s = 0;

	//Back btn pos
	options_backx = optionsx + 489;	//787;
	options_backy = optionsy + 567;	//725;

	//Loading buttons and screen
	options_texture[0].loadFromFile("Data/Accessories/buttons/optionsmenu.png");
	options_texture[1].loadFromFile("Data/Accessories/buttons/plus.png");
	options_texture[2].loadFromFile("Data/Accessories/buttons/plus.png");
	options_texture[3].loadFromFile("Data/Accessories/buttons/minus.png");
	options_texture[4].loadFromFile("Data/Accessories/buttons/minus.png");
	options_texture[5].loadFromFile("Data/Accessories/buttons/back.png");
	options_texture[6].loadFromFile("Data/Accessories/buttons/cursor.png");
	options_texture[7].loadFromFile("Data/Accessories/buttons/cursor.png");
	options_sprite[0].setTexture(options_texture[0]);
	options_sprite[1].setTexture(options_texture[1]);
	options_sprite[2].setTexture(options_texture[2]);
	options_sprite[3].setTexture(options_texture[3]);
	options_sprite[4].setTexture(options_texture[4]);
	options_sprite[5].setTexture(options_texture[5]);
	options_sprite[6].setTexture(options_texture[6]);
	options_sprite[7].setTexture(options_texture[7]);
	options_sprite[0].setPosition(optionsx, optionsy);
	options_sprite[1].setPosition(options_x + options_gapx, options_y);//music plus
	options_sprite[2].setPosition(options_x + options_gapx, options_y + options_gapy);//sound plus
	options_sprite[3].setPosition(options_x, options_y);//music minus
	options_sprite[4].setPosition(options_x, options_y + options_gapy);//sound minus
	options_sprite[5].setPosition(options_backx, options_backy);//back
	options_sprite[6].setPosition(options_musicx + (options_cursor_m * options_cursor_jump), options_musicy);
	options_sprite[7].setPosition(options_soundx + (options_cursor_s * options_cursor_jump), options_soundy);

	//////////////////////////
	//                      //
	//     Instructions     //
	//                      //
	//////////////////////////

	instructions_texture = new Texture();
	instructions_sprite = new Sprite();
	instructions_x = 235;
	instructions_y = 158;

	instructions_texture->loadFromFile("Data/Accessories/Notes/Instructions Page.png");
	instructions_sprite->setTexture(*instructions_texture);
	instructions_sprite->setPosition(instructions_x, instructions_y);

	escape_text = new Text("Press E to go to Main Menu", font, charsize);
	escape_text->setPosition(charx, chary);

	/////////////////////
	//                 //
	//     Credits     //
	//                 //
	/////////////////////

	credits_texture = new Texture();
	credits_sprite = new Sprite();
	credits_x = 235;
	credits_y = 158;

	credits_texture->loadFromFile("Data/Accessories/Notes/Credits Page.png");
	credits_sprite->setTexture(*credits_texture);
	credits_sprite->setPosition(credits_x, credits_y);
}

//Setters:
void Menu::setWindow(int win)
{
	screen = win;
}

//Getters:
int Menu::getWindow()
{
	return screen;
}

int Menu::getNumOfMenus()
{
	return numofmenus;
}

Text Menu::getMenuText(int index)
{
	return MenuText[index];
}

int Menu::getNumOfButtons()
{
	return numbuttons;
}

Sprite Menu::getButtonSprite(int index)
{
	return buttons_sprite[index];
}

int Menu::getNumOfOptions()
{
	return numofoptions;
}

Sprite Menu::getOptionsSprite(int index)
{
	return options_sprite[index];
}

Sprite Menu::getInstructionsSprite()
{
	return *instructions_sprite;
}

Sprite Menu::getCreditsSprite()
{
	return *credits_sprite;
}

Text Menu::getEscapeText()
{
	return *escape_text;
}

//Functions:
void Menu::checkWindow()
{

}

void Menu::drawMenu()
{

}

void Menu::checkMenuMousePosition(RenderWindow& window)
{
	static bool cursor = 0;

	//New Game
	if (Mouse::getPosition(window).x > linex + linegapx * 0 && Mouse::getPosition(window).x < linex + linegapx * 0 + button_length &&
		Mouse::getPosition(window).y>line1y && Mouse::getPosition(window).y < line1y + button_height &&
		Mouse::isButtonPressed(Mouse::Left))
	{
		screen = 3;
	}

	//Continue
	if (Mouse::getPosition(window).x > linex + linegapx * 2 && Mouse::getPosition(window).x < linex + linegapx * 2 + button_length &&
		Mouse::getPosition(window).y>line1y && Mouse::getPosition(window).y < line1y + button_height &&
		Mouse::isButtonPressed(Mouse::Left))
	{
		screen = 3;	//4
	}

	//Options
	if (Mouse::getPosition(window).x > linex + linegapx * 4 && Mouse::getPosition(window).x < linex + linegapx * 4 + button_length &&
		Mouse::getPosition(window).y>line1y && Mouse::getPosition(window).y < line1y + button_height &&
		Mouse::isButtonPressed(Mouse::Left))
	{
		screen = 5;
	}

	//Instructions
	if (Mouse::getPosition(window).x > linex + linegapx * 0 && Mouse::getPosition(window).x < linex + linegapx * 0 + button_length &&
		Mouse::getPosition(window).y>line2y && Mouse::getPosition(window).y < line2y + button_height &&
		Mouse::isButtonPressed(Mouse::Left))
	{
		screen = 6;
	}

	//Credits
	if (Mouse::getPosition(window).x > linex + linegapx * 2 && Mouse::getPosition(window).x < linex + linegapx * 2 + button_length &&
		Mouse::getPosition(window).y>line2y && Mouse::getPosition(window).y < line2y + button_height &&
		Mouse::isButtonPressed(Mouse::Left))
	{
		screen = 7;
	}

	//Highscores
	if (Mouse::getPosition(window).x > linex + linegapx * 4 && Mouse::getPosition(window).x < linex + linegapx * 4 + button_length &&
		Mouse::getPosition(window).y>line2y && Mouse::getPosition(window).y < line2y + button_height &&
		Mouse::isButtonPressed(Mouse::Left))
	{
		screen = 3;	//8
	}
}

void Menu::checkOptionsMousePosition(RenderWindow& window)
{
	static bool cursorb = 0;
	static bool cursormp = 0;
	static bool cursormn = 0;
	static bool cursorsp = 0;
	static bool cursorsm = 0;

	//Back
	if (Mouse::getPosition(window).x > options_backx && Mouse::getPosition(window).x < options_backx + button_length &&
		Mouse::getPosition(window).y > options_backy && Mouse::getPosition(window).y < options_backy + button_height &&
		Mouse::isButtonPressed(Mouse::Left))
	{
		if (!cursorb)
		{
			screen = 2;

			cursorb = true;
		}
	}
	else
		cursorb = false;

	//Music Plus
	if (Mouse::getPosition(window).x > options_x + options_gapx && Mouse::getPosition(window).x < options_x + options_gapx + options_pm_size &&
		Mouse::getPosition(window).y > options_y && Mouse::getPosition(window).y < options_y + options_pm_size &&
		Mouse::isButtonPressed(Mouse::Left))
	{
		if (!cursormp)
		{
			if (options_cursor_m < options_cursor_l)
				++options_cursor_m;

			options_sprite[6].setPosition(options_musicx + (options_cursor_m * options_cursor_jump), options_musicy);

			cursormp = true;
		}
	}
	else
		cursormp = false;

	//Music Minus
	if (Mouse::getPosition(window).x > options_x && Mouse::getPosition(window).x < options_x + options_pm_size &&
		Mouse::getPosition(window).y > options_y && Mouse::getPosition(window).y < options_y + options_pm_size &&
		Mouse::isButtonPressed(Mouse::Left))
	{
		if (!cursormn)
		{
			if (options_cursor_m > 0)
				--options_cursor_m;
			options_sprite[6].setPosition(options_musicx + (options_cursor_m * options_cursor_jump), options_musicy);

			cursormn = true;
		}
	}
	else
		cursormn = false;

	//Sound Plus
	if (Mouse::getPosition(window).x > options_x + options_gapx && Mouse::getPosition(window).x < options_x + options_gapx + options_pm_size &&
		Mouse::getPosition(window).y > options_y + options_gapy && Mouse::getPosition(window).y < options_y + options_gapy + options_pm_size &&
		Mouse::isButtonPressed(Mouse::Left))
	{
		if (!cursorsp)
		{
			if (options_cursor_s < options_cursor_l)
				++options_cursor_s;
			options_sprite[7].setPosition(options_soundx + (options_cursor_s * options_cursor_jump), options_soundy);

			cursorsp = true;
		}
	}
	else
		cursorsp = false;

	//Sound Minus
	if (Mouse::getPosition(window).x > options_x && Mouse::getPosition(window).x < options_x + options_pm_size &&
		Mouse::getPosition(window).y > options_y + options_gapy && Mouse::getPosition(window).y < options_y + options_gapy + options_pm_size &&
		Mouse::isButtonPressed(Mouse::Left))
	{
		if (!cursorsm)
		{
			if (options_cursor_s > 0)
				--options_cursor_s;
			options_sprite[7].setPosition(options_soundx + (options_cursor_s * options_cursor_jump), options_soundy);

			cursorsm = true;
		}
	}
	else
		cursorsm = false;
}

void Menu::scrollingInstructions(View& view, RenderWindow& window, Event& events, Sprite& home_s)
{
	float scrollspeed = 8;

	Vector2f viewpos = view.getCenter();

	if (events.type == Event::MouseWheelScrolled)
	{
		if (events.mouseWheelScroll.delta > 0 && viewpos.y > 540)
			view.move(0, -scrollspeed);
		else if (events.mouseWheelScroll.delta < 0 && viewpos.y < 4180)
			view.move(0, +scrollspeed);
	}
	if (Keyboard::isKeyPressed(Keyboard::E))
	{
		screen = 2;
		view.setCenter(1920 / 2, 1080 / 2);
		Vector2f viewpos = view.getCenter();
		home_s.setPosition(viewpos.x - 960, viewpos.y - 540);
	}
}

void Menu::scrollingCredits(View& view, RenderWindow& window, Event& events, Sprite& home_s)
{
	float scrollspeed = 5;

	Vector2f viewpos = view.getCenter();

	if (events.type == Event::MouseWheelScrolled)
	{
		if (events.mouseWheelScroll.delta > 0 && viewpos.y > 540)
			view.move(0, -scrollspeed);
		else if (events.mouseWheelScroll.delta < 0 && viewpos.y < 1150)
			view.move(0, +scrollspeed);
	}
	if (Keyboard::isKeyPressed(Keyboard::E))
	{
		screen = 2;
		view.setCenter(1920 / 2, 1080 / 2);
		Vector2f viewpos = view.getCenter();
		home_s.setPosition(viewpos.x - 960, viewpos.y - 540);
	}
}

//Destructor
Menu::~Menu()
{
	delete[] MenuText;
	delete[] buttons_sprite;
	delete[] buttons_texture;
	delete[] options_texture;
	delete[] options_sprite;
	delete instructions_sprite;
	delete instructions_texture;
	delete escape_text;
}
