#include <iostream>
#include <algorithm>
#include "Menu.h"
using namespace sf;

static float menuLerp(float a, float b, float t)
{
	return a + (b - a) * t;
}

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
	Window 9: Game
*/

Menu::Menu(float x , float y)
{
	//Initializing values
	screen = 2;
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
	font.loadFromFile("assets/Fonts/Dwarven PVZ Font.ttf");

	//Text Initialization
	for (int i = 0; i < 1; ++i)
	{
		MenuText[i].setFont(font);
		MenuText[i].setFillColor(Color::White);
		MenuText[i].setCharacterSize(charsize);
	}
	//Exit Game Text (removed since Escape pauses in-game instead of quitting)
	MenuText[0].setString("");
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
	buttons_texture[0].loadFromFile("assets/Accessories/buttons/newgame.png");
	buttons_texture[1].loadFromFile("assets/Accessories/buttons/continue.png");
	buttons_texture[2].loadFromFile("assets/Accessories/buttons/options.png");
	buttons_texture[3].loadFromFile("assets/Accessories/buttons/instructions.png");
	buttons_texture[4].loadFromFile("assets/Accessories/buttons/credits.png");
	buttons_texture[5].loadFromFile("assets/Accessories/buttons/highscores.png");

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
	options_cursor_m = 5;
	options_cursor_s = 5;

	//Back btn pos
	options_backx = optionsx + 489;	//787;
	options_backy = optionsy + 567;	//725;

	//Loading buttons and screen
	options_texture[0].loadFromFile("assets/Accessories/buttons/optionsmenu.png");
	options_texture[1].loadFromFile("assets/Accessories/buttons/plus.png");
	options_texture[2].loadFromFile("assets/Accessories/buttons/plus.png");
	options_texture[3].loadFromFile("assets/Accessories/buttons/minus.png");
	options_texture[4].loadFromFile("assets/Accessories/buttons/minus.png");
	options_texture[5].loadFromFile("assets/Accessories/buttons/back.png");
	options_texture[6].loadFromFile("assets/Accessories/buttons/cursor.png");
	options_texture[7].loadFromFile("assets/Accessories/buttons/cursor.png");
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

	instructions_texture->loadFromFile("assets/Accessories/Notes/Instructions Page.png");
	instructions_sprite->setTexture(*instructions_texture);
	instructions_sprite->setPosition(instructions_x, instructions_y);

	escape_text = new Text("Press Esc or click X to return", font, 36);
	escape_text->setFillColor(Color(232, 196, 85));
	escape_text->setOutlineColor(Color(18, 16, 10));
	escape_text->setOutlineThickness(2.f);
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

	credits_texture->loadFromFile("assets/Accessories/Notes/Credits Page.png");
	credits_sprite->setTexture(*credits_texture);
	credits_sprite->setPosition(credits_x, credits_y);

	//////////// Highscores ////////////
	highscores_texture = new Texture();
	highscores_sprite = new Sprite();

	highscores_texture->loadFromFile("assets/Accessories/Notes/Highscores Empty Page.png");
	highscores_sprite->setTexture(*highscores_texture);
	highscores_sprite->setPosition(credits_x, credits_y);
	if (!highscores_font.loadFromFile("assets/Fonts/Brianne's Hand.ttf"))
		highscores_font = font;
	highscores_loaded = false;

	//////////// Exit Button (Main Menu) ////////////
	exit_btn_texture.loadFromFile("assets/Accessories/buttons/menubutton.png");
	exit_btn_sprite.setTexture(exit_btn_texture);
	exit_btn_x = static_cast<float>(linex + linegapx * 2);
	exit_btn_y = static_cast<float>(line2y + linegapy);
	exit_btn_text.setFont(font);
	exit_btn_text.setString("EXIT");
	exit_btn_text.setCharacterSize(42);
	exit_btn_text.setFillColor(Color(56, 218, 56));
	exit_btn_text.setOutlineColor(Color(14, 22, 14));
	exit_btn_text.setOutlineThickness(2.5f);

	if (!options_ui_font.loadFromFile("assets/Fonts/font_main.otf"))
		options_ui_font = font;
	display_btn_scale = 1.0f;

	for (int i = 0; i < 7; ++i) button_scales[i] = 1.0f;
	for (int i = 0; i < 8; ++i) options_scales[i] = 1.0f;
	close_btn_scale = 1.0f;
	was_mouse_pressed = false;
}

//Setters:
void Menu::setWindow(int win)
{
	screen = win;
}

//Getters:
int& Menu::getWindow()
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

void Menu::returnToMainMenu(View& view, Sprite& home_s)
{
	screen = 2;
	view.setCenter(960.f, 540.f);
	home_s.setPosition(0.f, 0.f);
}

void Menu::drawCloseButton(RenderWindow& window, View& view, Sprite& Home_sprite)
{
	float viewLeft = view.getCenter().x - 960.f;
	float viewTop = view.getCenter().y - 540.f;

	// Keep hint pinned to top-left of viewport while scrolling
	escape_text->setPosition(viewLeft + 24.f, viewTop + 20.f);
	window.draw(*escape_text);

	// Small PvZ stone cross (X) button pinned to top-right of viewport
	const float size = 54.f;
	float cx = viewLeft + 1920.f - 52.f;
	float cy = viewTop + 48.f;
	FloatRect hitRect(cx - size * 0.5f, cy - size * 0.5f, size, size);

	Vector2f mousePos = window.mapPixelToCoords(Mouse::getPosition(window), view);
	bool hovered = hitRect.contains(mousePos);
	bool mouseDown = Mouse::isButtonPressed(Mouse::Left);
	bool justClicked = mouseDown && !was_mouse_pressed;

	float targetScale = (hovered && mouseDown) ? 0.94f : (hovered ? 1.12f : 1.0f);
	close_btn_scale = menuLerp(close_btn_scale, targetScale, 0.25f);
	float s = close_btn_scale;

	RectangleShape box(Vector2f(size, size));
	box.setOrigin(size * 0.5f, size * 0.5f);
	box.setPosition(cx, cy);
	box.setScale(s, s);
	box.setFillColor(hovered ? Color(175, 52, 52) : Color(92, 94, 124));
	box.setOutlineThickness(3.f);
	box.setOutlineColor(Color(24, 25, 38));
	window.draw(box);

	// Crisp X cross bars
	RectangleShape bar1(Vector2f(30.f, 5.5f));
	bar1.setOrigin(15.f, 2.75f);
	bar1.setPosition(cx, cy);
	bar1.setRotation(45.f);
	bar1.setScale(s, s);
	bar1.setFillColor(hovered ? Color(255, 240, 200) : Color(235, 235, 245));
	window.draw(bar1);

	RectangleShape bar2(Vector2f(30.f, 5.5f));
	bar2.setOrigin(15.f, 2.75f);
	bar2.setPosition(cx, cy);
	bar2.setRotation(-45.f);
	bar2.setScale(s, s);
	bar2.setFillColor(hovered ? Color(255, 240, 200) : Color(235, 235, 245));
	window.draw(bar2);

	if (hovered && justClicked)
	{
		returnToMainMenu(view, Home_sprite);
	}
}

void Menu::checkMenuMousePosition(RenderWindow& window)
{
	Vector2f mousePos = window.mapPixelToCoords(Mouse::getPosition(window));
	bool mouseDown = Mouse::isButtonPressed(Mouse::Left);
	bool justClicked = mouseDown && !was_mouse_pressed;

	const float bx[6] = {
		static_cast<float>(linex + linegapx * 0),
		static_cast<float>(linex + linegapx * 2),
		static_cast<float>(linex + linegapx * 4),
		static_cast<float>(linex + linegapx * 0),
		static_cast<float>(linex + linegapx * 2),
		static_cast<float>(linex + linegapx * 4)
	};
	const float by[6] = {
		static_cast<float>(line1y), static_cast<float>(line1y), static_cast<float>(line1y),
		static_cast<float>(line2y), static_cast<float>(line2y), static_cast<float>(line2y)
	};
	const int targets[6] = { 3, 4, 5, 6, 7, 8 };

	for (int i = 0; i < numbuttons; ++i)
	{
		FloatRect r(bx[i], by[i], static_cast<float>(button_length), static_cast<float>(button_height));
		bool hovered = r.contains(mousePos);
		float targetScale = (hovered && mouseDown) ? 0.97f : (hovered ? 1.06f : 1.0f);
		button_scales[i] = menuLerp(button_scales[i], targetScale, 0.22f);

		FloatRect lb = buttons_sprite[i].getLocalBounds();
		buttons_sprite[i].setOrigin(lb.width * 0.5f, lb.height * 0.5f);
		buttons_sprite[i].setPosition(bx[i] + lb.width * 0.5f, by[i] + lb.height * 0.5f);
		buttons_sprite[i].setScale(button_scales[i], button_scales[i]);
		buttons_sprite[i].setColor(hovered ? Color(255, 255, 255) : Color(228, 228, 234));

		if (hovered && justClicked)
		{
			screen = targets[i];
		}
	}

	// Exit button (centered below row 2)
	FloatRect exitRect(exit_btn_x, exit_btn_y, static_cast<float>(button_length), static_cast<float>(button_height));
	bool exitHovered = exitRect.contains(mousePos);
	float exitTarget = (exitHovered && mouseDown) ? 0.97f : (exitHovered ? 1.06f : 1.0f);
	button_scales[6] = menuLerp(button_scales[6], exitTarget, 0.22f);

	float s = button_scales[6];
	Vector2u texSz = exit_btn_texture.getSize();
	if (texSz.x > 0 && texSz.y > 0)
	{
		exit_btn_sprite.setOrigin(texSz.x * 0.5f, texSz.y * 0.5f);
		exit_btn_sprite.setScale((static_cast<float>(button_length) / texSz.x) * s, (static_cast<float>(button_height) / texSz.y) * s);
		exit_btn_sprite.setPosition(exit_btn_x + button_length * 0.5f, exit_btn_y + button_height * 0.5f);
		exit_btn_sprite.setColor(exitHovered ? Color(255, 255, 255) : Color(228, 228, 234));
	}

	FloatRect tb = exit_btn_text.getLocalBounds();
	exit_btn_text.setOrigin(tb.left + tb.width * 0.5f, tb.top + tb.height * 0.5f);
	exit_btn_text.setScale(s, s);
	exit_btn_text.setPosition(exit_btn_x + button_length * 0.5f, exit_btn_y + button_height * 0.5f - 2.f);
	exit_btn_text.setFillColor(exitHovered ? Color(115, 255, 110) : Color(56, 218, 56));

	if (exitHovered && justClicked)
	{
		window.close();
	}
}

void Menu::checkOptionsMousePosition(RenderWindow& window, int& sfx_volume, int& bg_volume, DisplayMode& displayMode)
{
	Vector2f mousePos = window.mapPixelToCoords(Mouse::getPosition(window));
	bool mouseDown = Mouse::isButtonPressed(Mouse::Left);
	bool justClicked = mouseDown && !was_mouse_pressed;

	// Sync cursors with current volumes (keeps Main Menu Options & Pause Settings in sync)
	options_cursor_m = std::max(0, std::min(options_cursor_l, bg_volume / 10));
	options_cursor_s = std::max(0, std::min(options_cursor_l, sfx_volume / 10));

	// Interactive options button rects (indices 1..5 in options_sprite)
	const FloatRect optRects[5] = {
		FloatRect(static_cast<float>(options_x + options_gapx), static_cast<float>(options_y), static_cast<float>(options_pm_size), static_cast<float>(options_pm_size)),               // 1: music +
		FloatRect(static_cast<float>(options_x + options_gapx), static_cast<float>(options_y + options_gapy), static_cast<float>(options_pm_size), static_cast<float>(options_pm_size)), // 2: sound +
		FloatRect(static_cast<float>(options_x), static_cast<float>(options_y), static_cast<float>(options_pm_size), static_cast<float>(options_pm_size)),                              // 3: music -
		FloatRect(static_cast<float>(options_x), static_cast<float>(options_y + options_gapy), static_cast<float>(options_pm_size), static_cast<float>(options_pm_size)),               // 4: sound -
		FloatRect(static_cast<float>(options_backx), static_cast<float>(options_backy), static_cast<float>(button_length), static_cast<float>(button_height))                           // 5: back
	};

	for (int k = 0; k < 5; ++k)
	{
		int idx = k + 1;
		bool hovered = optRects[k].contains(mousePos);
		float hoverScale = (idx == 5) ? 1.06f : 1.12f;
		float targetScale = (hovered && mouseDown) ? 0.94f : (hovered ? hoverScale : 1.0f);
		options_scales[idx] = menuLerp(options_scales[idx], targetScale, 0.24f);

		FloatRect lb = options_sprite[idx].getLocalBounds();
		options_sprite[idx].setOrigin(lb.width * 0.5f, lb.height * 0.5f);
		options_sprite[idx].setPosition(optRects[k].left + lb.width * 0.5f, optRects[k].top + lb.height * 0.5f);
		options_sprite[idx].setScale(options_scales[idx], options_scales[idx]);
		options_sprite[idx].setColor(hovered ? Color(255, 255, 255) : Color(228, 228, 234));

		if (hovered && justClicked)
		{
			if (idx == 1) bg_volume = std::min(100, bg_volume + 10);
			else if (idx == 3) bg_volume = std::max(0, bg_volume - 10);
			else if (idx == 2) sfx_volume = std::min(100, sfx_volume + 10);
			else if (idx == 4) sfx_volume = std::max(0, sfx_volume - 10);
			else if (idx == 5) screen = 2;
		}
	}

	options_cursor_m = std::max(0, std::min(options_cursor_l, bg_volume / 10));
	options_cursor_s = std::max(0, std::min(options_cursor_l, sfx_volume / 10));
	options_sprite[6].setPosition(static_cast<float>(options_musicx + (options_cursor_m * options_cursor_jump)), static_cast<float>(options_musicy));
	options_sprite[7].setPosition(static_cast<float>(options_soundx + (options_cursor_s * options_cursor_jump)), static_cast<float>(options_soundy));

	// Screen Mode toggle button in Options menu
	FloatRect dispRect(static_cast<float>(optionsx + 675), static_cast<float>(optionsy + 392), 545.f, 70.f);
	bool dispHover = dispRect.contains(mousePos);
	float dispTarget = (dispHover && mouseDown) ? 0.96f : (dispHover ? 1.05f : 1.0f);
	display_btn_scale += (dispTarget - display_btn_scale) * 0.22f;
	if (dispHover && justClicked)
	{
		displayMode = nextDisplayMode(displayMode);
	}
}

void Menu::drawOptionsDisplayControl(RenderWindow& window, DisplayMode displayMode)
{
	Text lbl("SCREEN MODE", font, 40);
	lbl.setFillColor(Color(232, 196, 85));
	lbl.setOutlineColor(Color(18, 16, 10));
	lbl.setOutlineThickness(2.5f);
	lbl.setPosition(static_cast<float>(optionsx + 175), static_cast<float>(optionsy + 404));
	window.draw(lbl);

	FloatRect rect(static_cast<float>(optionsx + 675), static_cast<float>(optionsy + 392), 545.f, 70.f);
	Vector2f mousePos = window.mapPixelToCoords(Mouse::getPosition(window));
	bool hovered = rect.contains(mousePos);
	float cx = rect.left + rect.width * 0.5f;
	float cy = rect.top + rect.height * 0.5f;
	float s = display_btn_scale;

	Sprite btn(exit_btn_texture);
	Vector2u texSz = exit_btn_texture.getSize();
	if (texSz.x > 0 && texSz.y > 0)
	{
		btn.setOrigin(texSz.x * 0.5f, texSz.y * 0.5f);
		btn.setScale((rect.width / static_cast<float>(texSz.x)) * s, (rect.height / static_cast<float>(texSz.y)) * s);
		btn.setPosition(cx, cy);
		btn.setColor(hovered ? Color(255, 255, 255) : Color(230, 230, 238));
		window.draw(btn);
	}

	Text val(displayModeLabel(displayMode), options_ui_font, 28);
	val.setFillColor(hovered ? Color(120, 255, 115) : Color(56, 218, 56));
	val.setOutlineColor(Color(14, 22, 14));
	val.setOutlineThickness(2.5f);
	FloatRect vb = val.getLocalBounds();
	val.setOrigin(vb.left + vb.width * 0.5f, vb.top + vb.height * 0.5f);
	val.setScale(s, s);
	val.setPosition(cx, cy - 2.f);
	window.draw(val);
}

void Menu::scrollingInstructions(View& view, RenderWindow& window, Event& events, Sprite& home_s)
{
	float scrollspeed = 32.f;
	float viewposy = view.getCenter().y;

	if (events.type == Event::MouseWheelScrolled)
	{
		if (events.mouseWheelScroll.delta > 0 && viewposy > 540)
			view.move(0, -scrollspeed);
		else if (events.mouseWheelScroll.delta < 0 && viewposy < 4180)
			view.move(0, +scrollspeed);
	}
}

void Menu::scrollingCredits(View& view, RenderWindow& window, Event& events, Sprite& home_s)
{
	float scrollspeed = 24.f;
	float viewposy = view.getCenter().y;

	if (events.type == Event::MouseWheelScrolled)
	{
		if (events.mouseWheelScroll.delta > 0 && viewposy > 540)
			view.move(0, -scrollspeed);
		else if (events.mouseWheelScroll.delta < 0 && viewposy < 1150)
			view.move(0, +scrollspeed);
	}
}

void Menu::runMainMenu(RenderWindow& window, Sprite& Home_sprite, View& view, int& sfx_volume, int& bg_volume, DisplayMode& displayMode)
{
	////////////////////////////
	//                        //
	//     1. Home Screen     //
	//                        //
	////////////////////////////
	if (screen == 1)
	{
		window.draw(Home_sprite);
	}

	//////////////////////////
	//                      //
	//     2. Main Menu     //
	//                      //
	//////////////////////////
	if (screen == 2)
	{
		view.setCenter(960.f, 540.f);
		window.setView(view);
		Home_sprite.setPosition(0.f, 0.f);

		window.draw(Home_sprite);

		checkMenuMousePosition(window);

		for (int i = 0; i < 1; ++i)
			window.draw(MenuText[i]);

		for (int i = 0; i < numbuttons; ++i)
			window.draw(buttons_sprite[i]);

		window.draw(exit_btn_sprite);
		window.draw(exit_btn_text);
	}

	/////////////////////////////
	//                         //
	//     5. Menu Options     //
	//                         //
	/////////////////////////////
	if (screen == 5)
	{
		view.setCenter(960.f, 540.f);
		window.setView(view);
		window.draw(Home_sprite);

		checkOptionsMousePosition(window, sfx_volume, bg_volume, displayMode);

		for (int i = 0; i < numofoptions; ++i)
			window.draw(options_sprite[i]);
		drawOptionsDisplayControl(window, displayMode);
	}

	/////////////////////////////
	//                         //
	//     6. Instructions     //
	//                         //
	/////////////////////////////
	if (screen == 6)
	{
		float viewposx = view.getCenter().x;
		float viewposy = view.getCenter().y;

		Home_sprite.setPosition(viewposx - 960, viewposy - 540);

		window.setView(view);
		window.draw(Home_sprite);
		window.draw(*instructions_sprite);
		drawCloseButton(window, view, Home_sprite);
	}

	////////////////////////
	//                    //
	//     7. Credits     //
	//                    //
	////////////////////////
	if (screen == 7)
	{
		float viewposx = view.getCenter().x;
		float viewposy = view.getCenter().y;

		Home_sprite.setPosition(viewposx - 960, viewposy - 540);

		window.setView(view);
		window.draw(Home_sprite);
		window.draw(*credits_sprite);
		drawCloseButton(window, view, Home_sprite);
	}

	///////////////////////////
	//                       //
	//     8. High Score     //
	//                       //
	///////////////////////////
	if (screen == 8)
	{
		if (!highscores_loaded)
		{
			cached_highscores = HighscoreManager::load();
			highscores_loaded = true;
		}

		view.setCenter(960.f, 540.f);
		window.setView(view);
		Home_sprite.setPosition(0.f, 0.f);

		window.draw(Home_sprite);
		window.draw(*highscores_sprite);
		drawHighscoresPage(window);
		drawCloseButton(window, view, Home_sprite);
	}
	else
	{
		highscores_loaded = false;
	}

	was_mouse_pressed = Mouse::isButtonPressed(Mouse::Left);
}

void Menu::drawHighscoresPage(RenderWindow& window)
{
	const float noteLeft = static_cast<float>(credits_x);
	const float noteTop = static_cast<float>(credits_y);
	const float noteCenterX = noteLeft + highscores_sprite->getGlobalBounds().width * 0.5f;

	// Title
	Text title("Highscores", highscores_font, 74);
	title.setFillColor(Color(58, 36, 18));
	FloatRect tb = title.getLocalBounds();
	title.setOrigin(tb.left + tb.width * 0.5f, tb.top + tb.height * 0.5f);
	title.setPosition(noteCenterX, noteTop + 92.f);
	window.draw(title);

	// Subtle ink underline
	RectangleShape rule(Vector2f(820.f, 3.f));
	rule.setFillColor(Color(112, 78, 44, 150));
	rule.setPosition(noteCenterX - 410.f, noteTop + 140.f);
	window.draw(rule);

	if (cached_highscores.empty())
	{
		Text emptyTitle("No highscores yet!", highscores_font, 52);
		emptyTitle.setFillColor(Color(76, 48, 24));
		FloatRect eb = emptyTitle.getLocalBounds();
		emptyTitle.setOrigin(eb.left + eb.width * 0.5f, eb.top + eb.height * 0.5f);
		emptyTitle.setPosition(noteCenterX, noteTop + 345.f);
		window.draw(emptyTitle);

		Text emptySub("Defend your lawn to set your first record.", highscores_font, 36);
		emptySub.setFillColor(Color(108, 74, 42));
		FloatRect sb = emptySub.getLocalBounds();
		emptySub.setOrigin(sb.left + sb.width * 0.5f, sb.top + sb.height * 0.5f);
		emptySub.setPosition(noteCenterX, noteTop + 415.f);
		window.draw(emptySub);
		return;
	}

	// Column layout inside the parchment note (note width = 1450, centered at 960)
	const float colRankX  = noteLeft + 275.f;
	const float colScoreX = noteLeft + 445.f;
	const float colStageX = noteLeft + 740.f;
	const float colDateX  = noteLeft + 1015.f;
	const float headerY   = noteTop + 162.f;

	auto drawCell = [&](const std::string& str, float x, float y, unsigned int size, Color col)
	{
		Text t(str, highscores_font, size);
		t.setFillColor(col);
		t.setPosition(x, y);
		window.draw(t);
	};

	const Color headerColor(115, 76, 40);
	drawCell("Rank",  colRankX,  headerY, 34, headerColor);
	drawCell("Score", colScoreX, headerY, 34, headerColor);
	drawCell("Stage", colStageX, headerY, 34, headerColor);
	drawCell("Date",  colDateX,  headerY, 34, headerColor);

	const float startY = noteTop + 220.f;
	const float rowStep = 60.f;

	for (size_t i = 0; i < cached_highscores.size(); ++i)
	{
		const auto& entry = cached_highscores[i];
		float y = startY + static_cast<float>(i) * rowStep;

		Color rowColor = Color(58, 38, 22);
		if (i == 0)
			rowColor = Color(148, 82, 12);
		else if (i == 1 || i == 2)
			rowColor = Color(86, 50, 20);

		drawCell("#" + std::to_string(i + 1), colRankX, y, 40, rowColor);
		drawCell(std::to_string(entry.score), colScoreX, y, 40, rowColor);
		drawCell(entry.levelLabel, colStageX, y, 38, rowColor);
		drawCell(entry.date, colDateX, y, 34, Color(102, 72, 44));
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
	delete instructions_texture;
	delete instructions_sprite;
	delete escape_text;
	delete credits_texture;
	delete credits_sprite;
	delete highscores_sprite;
	delete highscores_texture;
}