#pragma once
#include "Gamestate.h"

class MenuState : public Gamestate
{
private:
	//## Data
	sf::Texture thisSyntaxIsSoFuckingStupid;
	sf::Sprite backgroundSprite = sf::Sprite(thisSyntaxIsSoFuckingStupid);
	bool doShowDemoGui = false;
	

	//## Util
	void showButtons();
	void startNextState(En_Gamestate type);

public:
	//## Constructor and Destructor
	MenuState(TextureRegistry* textureRegistry, AudioManager* audioManager, sf::RenderWindow* window);
	~MenuState();

	//## Primary Functions
	void poll(sf::RenderWindow& win, std::optional<sf::Event> event);
	void update(float dt);
	void draw(sf::RenderWindow& win);
};

