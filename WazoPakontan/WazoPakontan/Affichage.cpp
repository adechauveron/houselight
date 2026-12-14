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
    SDL_FRect destination{ entity.GetPosition(0), entity.GetPosition(1),
                           entity.GetPosition(2), entity.GetPosition(3) };

    SDL_Texture* sprite = entity.GetTexture();
    // RECTANGLE MOCHE
    if (!sprite) return SDL_RenderFillRect(rendu, &destination);

    return SDL_RenderTexture(rendu, sprite, nullptr, &destination);
}

bool loadFiles(SDL_Renderer* rendu, Calques& plans, Player& joueur) {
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
    
    // Le joueur (le pigeon)
    joueur.SetPosition(368.0f, 268.0f, 128.0f, 128.0f);
    if (!joueur.LoadAnimation(rendu)) return false;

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

bool render(SDL_Renderer* rendu, const Calques& plans, Player& joueur,
    const Ennemis& ennemis, const Tirs& tirsEnnemis, double cameraX) {
    
    if (!SDL_RenderClear(rendu)) return false;
    for (const auto& plan : plans) {
        if (!dessinerCalque(rendu, plan, cameraX)) return false;
    }

    for (const auto& ennemi : ennemis) {
        if (!dessinerEntity(rendu, *ennemi)) return false;
    }

    // Projectiles ennemis (rouges)
    if (!tirsEnnemis.DessinerProjectile(rendu, 255, 40, 40)) return false;

    if (!dessinerEntity(rendu, joueur)) return false;
    if (!joueur.GetTirs().DessinerProjectile(rendu)) return false;

    return SDL_RenderPresent(rendu);
}

void parallax(double& cameraX, double secondes) {
    cameraX += 200 * secondes;
}

// Fait apparaitre un ennemi au bord droit, a une hauteur au hasard
static void EnnemiSpawn(SDL_Renderer* rendu, Ennemis& ennemis, int numero) {
    const float departX = static_cast<float>(largeur);
    const float departY = static_cast<float>(SDL_rand(hauteur - static_cast<int>(tailleMob)));

    // Mob SPAWN ALEATOIRE TEMPORAIRE PARSER SOON
    if (numero % 3 == 1)
    {
        ennemis.push_back(std::make_unique<mob2>(rendu, departX, departY));
    }
    else if (numero % 3 == 2)
    {
        ennemis.push_back(std::make_unique<mob3>(rendu, departX, departY));
    }
    else
        ennemis.push_back(std::make_unique<mob>(rendu, departX, departY));
}

static bool ennemiARetirer(std::unique_ptr<Ennemies>& ennemi) {
    return ennemi->GetLife() <= 0;
}

int gameLoopRender(SDL_Renderer* rendu) {
    Calques plans;
    Player joueur;
    Projectile bullet;
    int score = 0;

    TTF_TextEngine* engine = TTF_CreateRendererTextEngine(rendu);
    TTF_Font* font = TTF_OpenFont("assets/Fonts/Grapesoda.ttf", 12.0f);
    TTF_Text *scoretext = TTF_CreateText(engine, font, "Score : 0", 0);
    char current_str[10] = "Score : 0";
    char next_str[10];

    Ennemis ennemis;
    Tirs tirsEnnemis;
    if (!loadFiles(rendu, plans, joueur)) return 1;

    // Show Menu before anything else
    Menu menu;
    if (!menu.LoadFiles(rendu)) return 1;
    MenuActions choix = menu.Run(rendu);
    if (choix != MenuActions::Play) return choix == MenuActions::Error ? 1 : 0;

    double cameraX = 0;
    Uint64 precedent = SDL_GetTicksNS();

    // Apparition des ennemis
    constexpr double delaiApparition = 1.5;
    double chronoApparition = 0;
    int nombreApparus = 0;

    for (;;) {
        // Events
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT)
                return 0;
            // Echap pauses the game and puts you in the menu
            // Note for later : the pause might not work and can be removed
            if (e.type == SDL_EVENT_KEY_DOWN && e.key.scancode == SDL_SCANCODE_ESCAPE && !e.key.repeat) {
                choix = menu.Run(rendu);
                if (choix != MenuActions::Play) return choix == MenuActions::Error ? 1 : 0;
                //Pause
                precedent = SDL_GetTicksNS();
            }
           
            //ADDED BY ALEX FOR SHOOTING
            if (e.type == SDL_EVENT_KEY_DOWN && e.key.scancode == SDL_SCANCODE_C && !e.key.repeat)
            {
                joueur.ShootPlayer();
            }
        }

        const Uint64 maintenant = SDL_GetTicksNS();
        const double secondes = static_cast<double>(maintenant - precedent) / 1.0e9;
        precedent = maintenant;

        //ADDED BY ALEX FOR MOVEMENT
        // Clavier
        const bool* touches = SDL_GetKeyboardState(nullptr);
        const int dx = touches[SDL_SCANCODE_RIGHT] - touches[SDL_SCANCODE_LEFT];
        const int dy = touches[SDL_SCANCODE_DOWN] - touches[SDL_SCANCODE_UP];

        // Mouvement Joueur + Projectille
        joueur.MovePlayer(secondes, dx, dy);
        joueur.UpdatePlayer(secondes);

        //ADDED BY ALEX : ENNEMI SPAWN
        chronoApparition += secondes;
        if (chronoApparition >= delaiApparition) 
        {
            chronoApparition -= delaiApparition;
            EnnemiSpawn(rendu, ennemis, nombreApparus++);
        }
        for (auto& ennemi : ennemis)
        {
            ennemi->MoveEnnemies(secondes);
            ennemi->UpdateEnnemies(joueur.ObtainTirs(),score);
        }
        ennemis.erase(std::remove_if(ennemis.begin(), ennemis.end(), ennemiARetirer), ennemis.end());
        std::cout << score;
       
        //AFFICHAGE SCORE
        snprintf(next_str, sizeof(next_str), "Score : %d", score);

        if (strcmp(current_str, next_str) != 0) {
            snprintf(current_str, sizeof(current_str), "%s", next_str);
            TTF_SetTextString(scoretext, current_str, 0);
        }
        // Dessin à la position (x = 20, y = 20)
        TTF_DrawRendererText(scoretext, 80.0f, 80.0f);
        
        // Collision joueur <-> ennemis
            ennemi->UpdateEnnemies(joueur.ObtainTirs());
            ennemi->ShootEnnemies(tirsEnnemis, secondes);   
        }
        ennemis.erase(std::remove_if(ennemis.begin(), ennemis.end(), ennemiARetirer), ennemis.end());

        tirsEnnemis.MettreAJour(secondes);                 

        // Collision joueur <-> ennemis 
        const SDL_FRect corpsJoueur = joueur.GetRect();
        for (const auto& ennemi : ennemis)
        {
            if (seRecouvrent(joueur.GetRect(), ennemi->GetRect()))
            {
                joueur.SetLife(0);
                break;
            }
        }

        // Collision joueur <-> projectiles ennemis 
        for (auto& baguette : tirsEnnemis.Liste())
        {
            if (baguette.actif && seRecouvrent(corpsJoueur, baguette.rect))
            {
                joueur.SetLife(joueur.GetLife() - baguette.Damage());
                baguette.actif = false;
                break;
            }
        }

        // Partie terminée
        if (joueur.GetLife() <= 0)
        {
            render(rendu, plans, joueur, ennemis, tirsEnnemis, cameraX); // dernière image, le pigeon sur l'ennemi
            SDL_Log("Game over !");
            SDL_Delay(1500);                                // on laisse le temps de voir
            return 0;
        }

        parallax(cameraX, secondes);
        if (!render(rendu, plans, joueur, ennemis, tirsEnnemis, cameraX)) break;
        SDL_Delay(8);
    }
    SDL_Log("Dessin : %s", SDL_GetError());
    return 1;
}
