#pragma once
#include <iostream>
#include <vector>
#include <SFML/Graphics.hpp>
#include "DisplayMode.h"
#include "HighscoreManager.h"
using namespace std;
using namespace sf;

/*
	Screens:

	Window 1: Home screen
	Window 2: Main Menu
	Window 3: New Game
	Window 4: Continue
	Window 5: Options
	Window 6: Instructions
	Window 7: Credits
	Window 8: High scores
	Window 9: Game
*/

class Menu
{
private:
	int screen;
	int numofmenus;

	//Texts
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

	/////////// Highscores //////////////
	sf::Texture* highscores_texture;
	sf::Sprite* highscores_sprite;
	sf::Font highscores_font;
	std::vector<HighscoreEntry> cached_highscores;
	bool highscores_loaded;

	// Exit button on Main Menu (using menubutton.png)
	sf::Texture exit_btn_texture;
	sf::Sprite exit_btn_sprite;
	sf::Text exit_btn_text;
	float exit_btn_x, exit_btn_y;

	// Display mode button in Options menu
	sf::Font options_ui_font;
	float display_btn_scale;

	// Smooth hover animation state
	float button_scales[7];
	float options_scales[8];
	float close_btn_scale;
	bool was_mouse_pressed;

	void drawCloseButton(RenderWindow& window, View& view, Sprite& Home_sprite);
	void drawHighscoresPage(RenderWindow& window);

public:
	Menu(float x = 1920, float y = 1080);

	//Setters
	void setWindow(int win);

	//Getters
	int& getWindow();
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
	void checkOptionsMousePosition(RenderWindow& window, int& sfx_volume, int& bg_volume, DisplayMode& displayMode);
	void drawOptionsDisplayControl(RenderWindow& window, DisplayMode displayMode);
	void scrollingInstructions(View& view, RenderWindow& window, Event& events, Sprite& home_s);
	void scrollingCredits(View& view, RenderWindow& window, Event& events, Sprite& home_s);
	void returnToMainMenu(View& view, Sprite& home_s);

	void runMainMenu(RenderWindow& window, Sprite& Home_sprite, View& view, int& sfx_volume, int& bg_volume, DisplayMode& displayMode);

	//Destructor:
	~Menu();
};
