#include "Affichage.h"

static bool dessinerCalque(SDL_Renderer* rendu, const Calque& plan, double cameraX) {
    double decalage = std::fmod(cameraX * plan.facteur, largeur);
    if (decalage < 0) decalage += largeur;
    SDL_FRect destination{ static_cast<float>(-decalage), 0, largeur, hauteur };
    if (!SDL_RenderTexture(rendu, plan.texture, nullptr, &destination)) return false;
    destination.x += largeur;
    return SDL_RenderTexture(rendu, plan.texture, nullptr, &destination);
}

bool loadFiles(SDL_Renderer* rendu, Calques& plans) {
    plans = Calques{ {
        {"Background/skycolor.png", 0.10f},
        {"Background/skycloud.png", 0.15f},
        {"Background/watercolor.png", 0.15f},
        {"Background/reflectcloud.png", 0.15f},
        {"Background/reflecteiffeltower.png", 0.35f},
        {"Background/reflectbuilding.png", 0.40f},
        {"Background/reflectriverbank.png", 0.50f},
        {"Background/backhill.png", 0.15f},
        {"Background/backbuilding3.png", 0.17f},
        {"Background/backbuilding2.png", 0.20f},
        {"Background/backbuilding1.png", 0.23f},
        {"Background/eifeltower.png", 0.35f},
        {"Background/riversidebuilding.png", 0.40f},
        {"Background/riverbankwithpeople.png", 0.50f},
        {"Background/barge river.png", 1.75f},
        {"Background/frontforest.png", 3.0f},
    } };
    const char* base = SDL_GetBasePath();
    if (!base) {
        SDL_Log("Dossier du jeu : %s", SDL_GetError());
        return false;
    }
    for (auto& plan : plans) {
        const std::string chemin = std::string(base) + "assets/" + plan.fichier;
        plan.texture = IMG_LoadTexture(rendu, chemin.c_str());
        if (!plan.texture) {
            SDL_Log("Chargement de %s : %s", chemin.c_str(), SDL_GetError());
            return false;
        }
    }
    return true;
}

bool render(SDL_Renderer* rendu, const Calques& plans, double cameraX) {
    if (!SDL_RenderClear(rendu)) return false;
    for (const auto& plan : plans) {
        if (!dessinerCalque(rendu, plan, cameraX)) return false;
    }
    return SDL_RenderPresent(rendu);
}

void parallax(double& cameraX, double secondes) {
    cameraX += 200 * secondes;
}

int gameLoopRender(SDL_Renderer* rendu) {
    Calques plans;
    if (!loadFiles(rendu, plans)) return 1;

    double cameraX = 0;
    Uint64 precedent = SDL_GetTicksNS();

    for (;;) {
        // Events
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT ||
                (e.type == SDL_EVENT_KEY_DOWN && e.key.scancode == SDL_SCANCODE_ESCAPE))
                return 0;
        }

        // Delta time
        const Uint64 maintenant = SDL_GetTicksNS();
        const double secondes = static_cast<double>(maintenant - precedent) / 1.0e9;
        precedent = maintenant;

        // Movement + draw
        parallax(cameraX, secondes);
        if (!render(rendu, plans, cameraX)) break;
        SDL_Delay(8);
    }
    SDL_Log("Dessin : %s", SDL_GetError());
    return 1;
}