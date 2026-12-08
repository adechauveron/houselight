#include "Affichage.h"

namespace {
    bool dessinerCalque(SDL_Renderer* r, const Calque& plan) {
        const float l = static_cast<float>(largeur);
        SDL_FRect destination{ plan.x, 0.0f, l, static_cast<float>(hauteur) };
        if (!SDL_RenderTexture(r, plan.texture, nullptr, &destination)) return false;
        // copie du calque pour le défilement continu
		destination.x += l; 
        return SDL_RenderTexture(r, plan.texture, nullptr, &destination);
    }
}

bool chargerCalques(SDL_Renderer* r, Calques& plans) {
    const char* base = SDL_GetBasePath();
    if (!base) {
        SDL_Log("Dossier du jeu : %s", SDL_GetError());
        return false;
    }
    for (auto& plan : plans) {
        const std::string chemin = std::string(base) + "assets/" + plan.fichier;
        plan.texture = IMG_LoadTexture(r, chemin.c_str());
        if (!plan.texture) {
            SDL_Log("Chargement de %s : %s", chemin.c_str(), SDL_GetError());
            return false;
        }
    }
    return true;
}

bool dessiner(SDL_Renderer* r, Calques& plans) {

    // création du delta time
    static Uint64 precedent = SDL_GetTicksNS();
    const Uint64 maintenant = SDL_GetTicksNS();
    const float dt = static_cast<float>(maintenant - precedent) / 1.0e9f;
    precedent = maintenant;

    const float l = static_cast<float>(largeur);
    for (auto& plan : plans) {
        plan.x -= scrollSpeed * plan.facteur * dt;
        while (plan.x <= -l) plan.x += l;
    }

    if (!SDL_SetRenderDrawColor(r, 0, 0, 0, 255) || !SDL_RenderClear(r)) {
        return false;
    }
    for (const auto& plan : plans)
        if (!dessinerCalque(r, plan)) {
            return false;
        }
    return SDL_RenderPresent(r);
}