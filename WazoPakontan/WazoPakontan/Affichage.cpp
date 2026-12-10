#include "Affichage.h"

static bool dessinerCalque(SDL_Renderer* rendu, const Calque& plan, double cameraX) {
    double decalage = std::fmod(cameraX * plan.facteur, largeur);
    if (decalage < 0) decalage += largeur;
    SDL_FRect destination{ static_cast<float>(-decalage), 0, largeur, hauteur };
    if (!SDL_RenderTexture(rendu, plan.texture, nullptr, &destination)) return false;
    destination.x += largeur;
    return SDL_RenderTexture(rendu, plan.texture, nullptr, &destination);
}

static bool dessinerEntity(SDL_Renderer* rendu, Entity& entity) {
    SDL_Texture* sprite = entity.GetTexture();
    if (!sprite) return true; // shouldnt activate but in case there is no sprite

    SDL_FRect destination{ entity.GetPosition(0), entity.GetPosition(1),
                           entity.GetPosition(2), entity.GetPosition(3) };
    return SDL_RenderTexture(rendu, sprite, nullptr, &destination);
}

bool loadFiles(SDL_Renderer* rendu, Calques& plans, Entities& entity) {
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

    // temporaire
    Entity john;
    john.SetPosition(368.0f, 268.0f, 128.0f, 128.0f);
    if (!john.SetTexture(rendu, "Pigeon_MainChr/Pigeon idle.png")) return false;
    entity.push_back(john);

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

bool render(SDL_Renderer* rendu, const Calques& plans,Entities& entity, double cameraX) {
    if (!SDL_RenderClear(rendu)) return false;
    for (const auto& plan : plans) {
        if (!dessinerCalque(rendu, plan, cameraX)) return false;
    }
    SDL_SetRenderDrawColor(rendu, 152, 67, 42, 255);
    for (auto& entities : entity) {
        if (!dessinerEntity(rendu, entities)) return false;
    }
    return SDL_RenderPresent(rendu);
}

void parallax(double& cameraX, double secondes) {
    cameraX += 200 * secondes;
}

int gameLoopRender(SDL_Renderer* rendu) {
    Calques plans;
    Entities entity;
    if (!loadFiles(rendu, plans, entity)) return 1;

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

        //ADDED BY ALEX FOR MOVEMENT
        // Clavier
        const bool* touches = SDL_GetKeyboardState(nullptr);
        const int dx = touches[SDL_SCANCODE_RIGHT] - touches[SDL_SCANCODE_LEFT];
        const int dy = touches[SDL_SCANCODE_DOWN] - touches[SDL_SCANCODE_UP];

        // Movement + draw
        entity.front().Move(secondes, dx, dy);
        parallax(cameraX, secondes);

        // Movement + draw
        parallax(cameraX, secondes);
        if (!render(rendu, plans, entity, cameraX)) break;
        SDL_Delay(8);
    }
    SDL_Log("Dessin : %s", SDL_GetError());
    return 1;
}