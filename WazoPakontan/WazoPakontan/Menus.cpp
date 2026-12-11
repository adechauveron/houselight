#include "Menus.h"

Button::Button() {
	SDL_FRect rect{ 100.0f, 100.0f, 100.0f, 100.0f};
}

void Button::Render(SDL_Renderer* rendu, SDL_FRect rect) {
	float x, y;
	SDL_GetMouseState(&x, &y);
	if (x >= rect.x && x <= rect.x + rect.w &&
		y >= rect.y && y <= rect.y + rect.h) {
		OnMouseEnter();
	}
	else {
		OnMouseExit();
	}
	SDL_RenderTexture(rendu, texture, nullptr, rect);
	return;
}

void Button::OnMouseEnter() {
	isHovering = true;
	return;
}

void Button::OnMouseExit() {
	isHovering = false;
	return;
}

void Button::OnLeftClick() {
	return;
}