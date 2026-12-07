#include "Affichage.h"
#include <SDL3/SDL_main.h>

namespace {
    int jouer(SDL_Renderer* rendu) {
        Calques plans{ {
            {"skycolor.png", 0.10f},
            {"skycloud.png", 0.15f},
            {"watercolor.png", 0.15f},
            {"reflectcloud.png", 0.15f},
            {"reflecteiffeltower.png", 0.35f},
            {"reflectbuilding.png", 0.40f},
            {"reflectriverbank.png", 0.50f},
            {"backhill.png", 0.15f},
            {"backbuilding3.png", 0.17f},
            {"backbuilding2.png", 0.20f},
            {"backbuilding1.png", 0.23f},
            {"eifeltower.png", 0.35f},
            {"riversidebuilding.png", 0.40f},
            {"riverbankwithpeople.png", 0.50f},
            {"barge river.png", 1.75f},
            {"frontforest.png", 1.0f},
        } };
        if (!chargerCalques(rendu, plans)) return 1;

        bool ingame = true;
        while (ingame) {
            SDL_Event e;
            while (SDL_PollEvent(&e)) {
                if (e.type == SDL_EVENT_QUIT ||
                    (e.type == SDL_EVENT_KEY_DOWN && e.key.scancode == SDL_SCANCODE_ESCAPE))
                    return 0;
            }
            if (!dessiner(rendu, plans)) {
                SDL_Log("Dessin : %s", SDL_GetError());
                return 1;
            }
            SDL_Delay(8);
        }
        return 0;
    }
}

int main(int, char**) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Initialisation : %s", SDL_GetError());
        return 1;
    }
    SDL_Window* fenetre = nullptr;
    SDL_Renderer* rendu = nullptr;
    if (!SDL_CreateWindowAndRenderer("Paris",
        largeur, hauteur, SDL_WINDOW_RESIZABLE, &fenetre, &rendu)) {
        SDL_Log("Fenetre : %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    const int resultat = jouer(rendu);
    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return resultat;
}