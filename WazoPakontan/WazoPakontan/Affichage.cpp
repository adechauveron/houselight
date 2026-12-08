#include "Affichage.h"

bool dessinerCalque(SDL_Renderer* rendu, const Calque& plan, double cameraX) {
    double decalage = std::fmod(cameraX * plan.facteur, largeur);
    if (decalage < 0) decalage += largeur;
    SDL_FRect destination{ static_cast<float>(-decalage), 0, largeur, hauteur };
    if (!SDL_RenderTexture(rendu, plan.texture, nullptr, &destination)) return false;
    destination.x += largeur;
    return SDL_RenderTexture(rendu, plan.texture, nullptr, &destination);
}

// A move dans game quand on aura un personnage qui marche
int parallax(SDL_Renderer* rendu) {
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
        {"frontforest.png", 3.0f},
    } };
    const char* base = SDL_GetBasePath();
    if (!base) {
        SDL_Log("Dossier du jeu : %s", SDL_GetError());
        return 1;
    }
    for (auto& plan : plans) {
        const std::string chemin = std::string(base) + "assets/" + plan.fichier;
        plan.texture = IMG_LoadTexture(rendu, chemin.c_str());
        if (!plan.texture) {
            SDL_Log("Chargement de %s : %s", chemin.c_str(), SDL_GetError());
            return 1;
        }
    }

    double cameraX = 0;
    Uint64 precedent = SDL_GetTicksNS();
    for (;;) {
        // Delta time + scroll
        const Uint64 maintenant = SDL_GetTicksNS();
        const double secondes = static_cast<double>(maintenant - precedent) / 1.0e9;
        precedent = maintenant;
        cameraX += 200 * secondes;

        if (!SDL_RenderClear(rendu)) break;
        bool dessinOK = true;
        for (const auto& plan : plans) {
            if (!dessinerCalque(rendu, plan, cameraX)) {
                dessinOK = false;
                break;
            }
        }
        if (!dessinOK || !SDL_RenderPresent(rendu)) break;
        SDL_Delay(8);
    }
    SDL_Log("Dessin : %s", SDL_GetError());
    return 1;
}