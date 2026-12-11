#pragma once
#include "Utilities.h"

#pragma once
#include <SDL3/SDL.h>

class Button {
public:
	Button(const SDL_Rect& rect);
	~Button() = default;

	virtual void Render(SDL_Surface* surface);

	virtual void OnMouseEnter() {}
	virtual void OnMouseExit() {}
	virtual void OnLeftClick() {}

	void HandleEvent(SDL_Event& e);

	void SetTexture(SDL_Texture& texture);

protected:
	SDL_Rect rect;
	SDL_Texture texture;
	bool isHovering = false;
};