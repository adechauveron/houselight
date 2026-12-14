#include "Menus.h"

// Variables statiques pour la position des boutons
static constexpr float boutonY = 460.0f;
static constexpr float ecartButtons = 100.0f;

static SDL_Texture* loadTexture(SDL_Renderer* rendu, const char* file) {
	const char* base = SDL_GetBasePath();
	if (!base) {
		SDL_Log("Folder : %s", SDL_GetError());
		return nullptr;
	}
	const std::string path = std::string(base) + "assets/" + file;
	SDL_Texture* texture = IMG_LoadTexture(rendu, path.c_str());
	if (!texture)
		SDL_Log("Failed to load %s : %s", path.c_str(), SDL_GetError());
	return texture;
}

Button::Button() {
}

Button::~Button() {
	// We dont want to load unused assets
	if (texture)
		SDL_DestroyTexture(texture);
}

bool Button::Render(SDL_Renderer* rendu) {
	float x, y;
	SDL_GetMouseState(&x, &y);
	if (IsHovering(x, y)) {
		OnMouseEnter();
	}
	else {
		OnMouseExit();
	}

	// I found this on the wiki, it should make the button darker when hovering
	const Uint8 teinte = isHovering ? 180 : 255;
	SDL_SetTextureColorMod(texture, teinte, teinte, teinte);
	return SDL_RenderTexture(rendu, texture, nullptr, &rect);
}

void Button::OnMouseEnter() {
	isHovering = true;
	return;
}

// EXTREMELY COMPLICATED FUNCTION, EVEN I DONT KNOW WHAT IT DOES
void Button::OnMouseExit() {
	isHovering = false;
	return;
}

void Button::OnLeftClick() {
	return;
}

void Button::HandleEvent(SDL_Event& e) {
	if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN && e.button.button == SDL_BUTTON_LEFT &&
		IsHovering(e.button.x, e.button.y))
		OnLeftClick();
}

void Button::SetTexture(SDL_Texture* newTexture) {
	// If we ever want to change an existing texture we remove the old one
	if (texture && texture != newTexture)
		SDL_DestroyTexture(texture);
	texture = newTexture;
}

MenuActions Button::TakeAction() {
	const MenuActions result = action;
	action = MenuActions::None;
	return result;
}

// Same logic as the collision script
bool Button::IsHovering(float x, float y) const {
	return x >= rect.x && x <= rect.x + rect.w &&
		y >= rect.y && y <= rect.y + rect.h;
}

PlayButton::PlayButton() {
	rect.x = (largeur - ecartButtons) / 2.0f - rect.w;
	rect.y = boutonY;
}

void PlayButton::OnLeftClick() {
	action = MenuActions::Play;
}

ExitButton::ExitButton() {
	rect.x = (largeur + ecartButtons) / 2.0f;
	rect.y = boutonY;
}

void ExitButton::OnLeftClick() {
	action = MenuActions::Quit;
}

// We destroy the textures to free memory
Menu::~Menu() {
	if (background)
		SDL_DestroyTexture(background);
	if (title)
		SDL_DestroyTexture(title);
}

bool Menu::LoadFiles(SDL_Renderer* rendu) {
	background = loadTexture(rendu, "Menu/background.png");
	title = loadTexture(rendu, "Menu/title.png");
	SDL_Texture* imageJouer = loadTexture(rendu, "Menu/play.png");
	SDL_Texture* imageQuitter = loadTexture(rendu, "Menu/quit.png");
	play.SetTexture(imageJouer);
	quit.SetTexture(imageQuitter);

	return background && title && imageJouer && imageQuitter;
}

bool Menu::Render(SDL_Renderer* rendu) {
	if (!SDL_RenderClear(rendu)) return false;
	if (!SDL_RenderTexture(rendu, background, nullptr, nullptr)) return false;

	float w, h;
	if (!SDL_GetTextureSize(title, &w, &h)) return false;
	SDL_FRect destination{ (largeur - w) / 2.0f, (boutonY - h) / 2.0f, w, h };
	if (!SDL_RenderTexture(rendu, title, nullptr, &destination)) return false;

	if (!play.Render(rendu)) return false;
	if (!quit.Render(rendu)) return false;

	return SDL_RenderPresent(rendu);
}

MenuActions Menu::Run(SDL_Renderer* rendu) {
	for (;;) {
		SDL_Event e;
		while (SDL_PollEvent(&e)) {
			if (e.type == SDL_EVENT_QUIT)
				return MenuActions::Quit;

			play.HandleEvent(e);
			quit.HandleEvent(e);

			MenuActions choix = play.TakeAction();
			if (choix == MenuActions::None)
				choix = quit.TakeAction();
			if (choix != MenuActions::None)
				return choix;
		}

		if (!Render(rendu)) break;
		SDL_Delay(8);
	}
	SDL_Log("Dessin du menu : %s", SDL_GetError());
	return MenuActions::Error;
}