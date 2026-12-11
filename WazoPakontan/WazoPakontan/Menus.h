#pragma once
#include "Utilities.h"

class Button {
public:
	Button();
	~Button() = default;

	void Render(SDL_Renderer* rendu, SDL_FRect area);

	virtual void OnMouseEnter();
	virtual void OnMouseExit();
	virtual void OnLeftClick();

	void HandleEvent(SDL_Event& e);

	void SetTexture(SDL_Texture& texture);

protected:
	SDL_FRect rect;
	SDL_Texture texture;
	bool isHovering = false;
};