#include "MenuState.h"

void MenuState::showButtons()
{
	ImGuiWindowFlags windowFlags = 0;
	windowFlags |= ImGuiWindowFlags_NoBackground;
	windowFlags |= ImGuiWindowFlags_NoCollapse;
	windowFlags |= ImGuiWindowFlags_NoMove;
	windowFlags |= ImGuiWindowFlags_NoResize;
	windowFlags |= ImGuiWindowFlags_NoScrollbar;
	windowFlags |= ImGuiWindowFlags_NoTitleBar;

	float sizeX = 110.f;
	float sizeY = 85.f;

	float posX = (float)win->getSize().x / 2.f - (sizeX / 2.f);
	float posY = (float)win->getSize().y / 2.f - (sizeY / 2.f);

	

	ImGui::Begin("mainMenu", NULL, windowFlags);

	ImGui::SetWindowPos(ImVec2(posX, posY));
	ImGui::SetWindowSize(ImVec2(sizeX, sizeY));

	//Buttons
	if (ImGui::Button(" Start Game "))
	{
		audioManager->playSound("rocket_fire", 0.f);
		this->startNextState(En_Gamestate::GAME);
	}

	if (ImGui::Button("Level Editor"))
	{
		this->startNextState(En_Gamestate::EDITOR);
	}

	if (ImGui::Button("    Quit    "))
	{
		this->startNextState(En_Gamestate::END);
	}

	ImGui::End();
}

void MenuState::startNextState(En_Gamestate type)
{
	this->nextState = type;
	this->isFinished = true;
}

MenuState::MenuState(TextureRegistry* textureRegistry, AudioManager* audioManager, sf::RenderWindow* window)
	: Gamestate(textureRegistry, audioManager, window)
{
	backgroundSprite.setTexture(*texReg->lookup("bg_sky_0"), true);
	float scaleX = (float)win->getSize().x / (float)backgroundSprite.getTexture().getSize().x;
	float scaleY = (float)win->getSize().y / (float)backgroundSprite.getTexture().getSize().y;
	backgroundSprite.setScale({ scaleX, scaleY });
	backgroundSprite.setPosition({ 0.f,0.f });
}

MenuState::~MenuState()
{
}


void MenuState::poll(sf::RenderWindow& win, std::optional<sf::Event> event)
{
	//## Key Release
	if (const auto* keyRel = event->getIf<sf::Event::KeyReleased>())
	{
		if (keyRel->code == sf::Keyboard::Key::Grave)
		{
			doShowDemoGui = true;
		}
	}
}


void MenuState::update(float dt)
{
	this->showButtons();
	if(doShowDemoGui){ ImGui::ShowDemoWindow(&doShowDemoGui); }
}


void MenuState::draw(sf::RenderWindow& win)
{
	win.draw(backgroundSprite);
}