#include "Utilities.h"
#include "Affichage.h"
#include <SDL3/SDL_main.h>
#include "Player.h"

int main(int, char**) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Initialisation : %s", SDL_GetError());
        return 1;
    }
    SDL_Window* fenetre = nullptr;
    SDL_Renderer* rendu = nullptr;
    if (!SDL_CreateWindowAndRenderer("Wazo Pakontan",
        largeur, hauteur, 0, &fenetre, &rendu)) {
        SDL_Log("Fenetre : %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_EVENT_QUIT ||
            (e.type == SDL_EVENT_KEY_DOWN && e.key.scancode == SDL_SCANCODE_ESCAPE))
            return 0;
        
    }
    Player player;
    int index=0;
    const bool* touches = SDL_GetKeyboardState(nullptr);
    float dt = 1.0f;
    const int dx = touches[SDL_SCANCODE_RIGHT] - touches[SDL_SCANCODE_LEFT];
    const int dy = touches[SDL_SCANCODE_DOWN] - touches[SDL_SCANCODE_UP];
    player.MovePlayer(dt,index,dx,dy);
    const int resultat = gameLoopRender(rendu);

    SDL_DestroyRenderer(rendu); // Destructeur de textures
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return resultat;
}
