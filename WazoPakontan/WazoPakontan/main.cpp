#include "Utilities.h"
#include "Affichage.h"
#include <SDL3/SDL_main.h>
#include "Player.h"

int main(int, char**) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Initialisation : %s", SDL_GetError());
        return 1;
    }
    if (!TTF_Init())
    {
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
    
    const int resultat = gameLoopRender(rendu);

    
    SDL_DestroyRenderer(rendu); // Destructeur de textures
    SDL_DestroyWindow(fenetre);
    TTF_Quit();
    SDL_Quit();
    return resultat;
}
