#pragma once
#include "Utilities.h"

// Toutes actions que le joueur peut faire dans le menu
enum class MenuActions { None, Play, Quit, Error };

class Button {
public:
	Button();
	virtual ~Button();

	bool Render(SDL_Renderer* rendu);

	virtual void OnMouseEnter();
	virtual void OnMouseExit();
	virtual void OnLeftClick();

	void HandleEvent(SDL_Event& e);

	void SetTexture(SDL_Texture* nouvelle);

	MenuActions TakeAction();

protected:
	SDL_FRect rect{ 0.0f, 0.0f, 512.0f, 256.0f };
	SDL_Texture* texture = nullptr;
	bool isHovering = false;
	MenuActions action = MenuActions::None;

	bool IsHovering(float x, float y) const;
};

class PlayButton :public Button
{
public:
	PlayButton();
	virtual void OnLeftClick() override;
};

class ExitButton :public Button
{
public:
	ExitButton();
	virtual void OnLeftClick() override;
};

class Menu {
	SDL_Texture* background = nullptr;
	SDL_Texture* title = nullptr;
	PlayButton play;
	ExitButton quit;

	bool Render(SDL_Renderer* rendu);

public:
	Menu() = default;
	~Menu();

	bool LoadFiles(SDL_Renderer* rendu);
	MenuActions Run(SDL_Renderer* rendu);
};