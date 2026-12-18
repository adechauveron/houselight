#include "Affichage.h"

// Dessine un calque avec un facteur de parallax
static bool dessinerCalque(SDL_Renderer* rendu, const Calque& plan, double cameraX) {
    double decalage = std::fmod(cameraX * plan.facteur, largeur);
    if (decalage < 0) decalage += largeur;
    SDL_FRect destination{ static_cast<float>(-decalage), 0, largeur, hauteur };
    if (!SDL_RenderTexture(rendu, plan.texture, nullptr, &destination)) return false;
    destination.x += largeur;
    return SDL_RenderTexture(rendu, plan.texture, nullptr, &destination);
}

// Dessine une entite a l'ecran
static bool dessinerEntity(SDL_Renderer* rendu, Entity& entity) {
    SDL_FRect destination{ entity.GetPosition(0), entity.GetPosition(1),
                           entity.GetPosition(2), entity.GetPosition(3) };
    SDL_Texture* sprite = entity.GetTexture();
    // RECTANGLE MOCHE
    if (!sprite) return SDL_RenderFillRect(rendu, &destination);

    return SDL_RenderTexture(rendu, sprite, nullptr, &destination);
}

// Charge les fichiers necessaires pour le jeu
// (pour eviter de prendre 36x trop de memoire)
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
    if (!joueur.ObtainTirs().LoadSprite(rendu, "Pigeon_MainChr/Fireball.png")) return false;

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

// Dessine tout le jeu a l'ecran
// plans : calques du parallax
bool render(SDL_Renderer* rendu, const Calques& plans, Player& joueur,
    const Ennemis& ennemis, const Tirs& tirsEnnemis, double cameraX,
    TTF_Text* texteScore, TTF_Text* texteLife, TTF_Text* texteWave) {

    if (!SDL_RenderClear(rendu)) return false;
    for (const auto& plan : plans) {
        if (!dessinerCalque(rendu, plan, cameraX)) return false;
    }

    for (const auto& ennemi : ennemis) {
        if (!dessinerEntity(rendu, *ennemi)) return false;
    }

    if (!tirsEnnemis.DessinerProjectile(rendu)) return false;
    if (!dessinerEntity(rendu, joueur)) return false;
    if (!joueur.GetTirs().DessinerProjectile(rendu)) return false;

    //Wave:
    if (!TTF_DrawRendererText(texteWave, 400.0f, 10.0f)) return false;
    // Score:
    if (!TTF_DrawRendererText(texteScore, 200.0f, 10.0f)) return false;
    //Life:
    if (!TTF_DrawRendererText(texteLife, 50.0f, 10.0f)) return false;

    return SDL_RenderPresent(rendu);
}

// Calcule la parallaxe ?
void parallax(double& cameraX, double secondes) {
    cameraX += 200 * secondes;
}

// Fait apparaitre les enemies
static void EnnemiSpawn(SDL_Renderer* rendu, Ennemis& ennemis, MobType type) {
    const float departX = static_cast<float>(largeur);
    const float departY = static_cast<float>(SDL_rand(hauteur - static_cast<int>(tailleMob)));
    switch (type)
    {
        // Il tombe toujours du meme point
    case MobType::Mob1:
        ennemis.push_back(std::make_unique<mob>(rendu, 1300, 0));
        break;
        // Tout a droite avec un Y random
    case MobType::Mob2:
        ennemis.push_back(std::make_unique<mob2>(rendu, departX, departY));
        break;
    case MobType::Mob3:
        ennemis.push_back(std::make_unique<mob3>(rendu, departX, departY));
        break;
        // Spawn toujours vers la droite
    case MobType::Boss:
        ennemis.push_back(std::make_unique<Boss>(rendu, 1200, 400));
        break;
    }
}

// On supprime l'object si il a 0hp
static bool ennemiARetirer(std::unique_ptr<Ennemies>& ennemi) {
    return ennemi->GetLife() <= 0;
}

// Fonction utilisee pour montrer le gameover/win screen
static bool AfficherEcranFin(SDL_Renderer* rendu, const char* fichier)
{
    const char* base = SDL_GetBasePath();
    if (!base) { SDL_Log("Dossier du jeu : %s", SDL_GetError()); return false; }

    const std::string chemin = std::string(base) + fichier;
    SDL_Texture* texture = IMG_LoadTexture(rendu, chemin.c_str());
    if (!texture) { SDL_Log("Chargement de %s : %s", chemin.c_str(), SDL_GetError()); return false; }

    const SDL_FRect ecran{ 0.0f, 0.0f, static_cast<float>(largeur), static_cast<float>(hauteur) };

    // Le temps de voir l'ecran de fin
    SDL_Delay(2000);

    SDL_Event e;
    while (SDL_PollEvent(&e))
    {
        // 2 types de fermetures
        // Quit vas fermer le jeu
        // Key_Down le relancer
        if (e.type == SDL_EVENT_QUIT)
        {
            SDL_DestroyTexture(texture);
            return false;
        }
        if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat)
        {
            SDL_DestroyTexture(texture);
            return true;
        }
    }
    SDL_SetRenderDrawColor(rendu, 0, 0, 0, 255);
    SDL_RenderClear(rendu);
    SDL_RenderTexture(rendu, texture, nullptr, &ecran);
    SDL_RenderPresent(rendu);
    SDL_Delay(16);
}

// La loop qui affiche tout
int gameLoopRender(SDL_Renderer* rendu)
{
    //Initialisation
    Calques plans;
    Menu menu;
    Player joueur;
    Ennemis ennemis;
    Tirs tirsEnnemis;
    double cameraX = 0;
    Uint64 precedent = SDL_GetTicksNS();
    int score = 0;
    int scoreAffiche = 0;
    double chronoApparition = 0;
    int numeroVague = 1;
    size_t prochainMob = 0; // c'est un int special qui peut pas etre negatif (vector.size return ce genre d'int)

    TTF_TextEngine* moteurTexte = TTF_CreateRendererTextEngine(rendu);
    if (!moteurTexte) { SDL_Log("Moteur texte : %s", SDL_GetError()); return 1; }

    const char* base = SDL_GetBasePath();
    if (!base) { SDL_Log("Dossier du jeu : %s", SDL_GetError()); return 1; }
   
    // On load le font
    const std::string cheminPolice = std::string(base) + "assets/Fonts/Grapesoda.ttf";
    TTF_Font* police = TTF_OpenFont(cheminPolice.c_str(), 36.0f);
    if (!police) { SDL_Log("Font : %s", SDL_GetError()); return 1; }


    //Les Textes qui apparaissent en gameplay
    TTF_Text* texteWave = TTF_CreateText(moteurTexte, police, "Wave : 1", 0);
    if (!texteWave) { SDL_Log("Texte : %s", SDL_GetError()); return 1; }
    TTF_SetTextColor(texteWave, 255, 255, 255, 255);
    TTF_Text* texteScore = TTF_CreateText(moteurTexte, police, "Score : 0", 0);
    if (!texteScore) { SDL_Log("Texte : %s", SDL_GetError()); return 1; }
    TTF_SetTextColor(texteScore, 255, 255, 255, 255);
    TTF_Text* texteLife = TTF_CreateText(moteurTexte, police, "Life : 3", 0);
    if (!texteLife) { SDL_Log("Texte : %s", SDL_GetError()); return 1; }
    TTF_SetTextColor(texteLife, 255, 255, 255, 255);

    // On check le load des files
    if (!loadFiles(rendu, plans, joueur)) return 1;
    if (!tirsEnnemis.LoadSprite(rendu, "Enemy/Fireball.png")) return 1;

    // Show Menu before anything else
    if (!menu.LoadFiles(rendu)) return 1;
    MenuActions choix = menu.Run(rendu);
    if (choix != MenuActions::Play) return choix == MenuActions::Error ? 1 : 0;

    // Apparition des ennemis
    if (!ChargerNiveau(numeroVague)) {
        SDL_Log("Impossible de charger la premiere vague");
        return 1;
    }

    // Ligne pour relancer le jeu
	// chaque valeur correspond a une façon de quitter le jeu : 0 = quitter, 1 = erreur, 2 = retour au menu
    int intQuit = 1;
    // aka while true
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

        // Delta time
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

        //ADDED BY ALEX (and modified by alex no2) : ENNEMI SPAWN
        chronoApparition += secondes;
        if (prochainMob < mobWave.size() && chronoApparition >= mobDelais[prochainMob])
        {
            chronoApparition = 0;
            EnnemiSpawn(rendu, ennemis, mobWave[prochainMob++]);
        }

        // Enemy behavior loop
        for (auto& ennemi : ennemis)
        {
            ennemi->MoveEnnemies(rendu,secondes);
            ennemi->UpdateEnnemies(joueur.ObtainTirs(), score);
            ennemi->ShootEnnemies(tirsEnnemis, secondes);
        }
        ennemis.erase(std::remove_if(ennemis.begin(), ennemis.end(), ennemiARetirer), ennemis.end());

        tirsEnnemis.MettreAJour(secondes);

        // On ne regenere le texte que quand le score change
        if (score != scoreAffiche)
        {
            scoreAffiche = score;
            const std::string texte = "Score : " + std::to_string(score);
            TTF_SetTextString(texteScore, texte.c_str(), 0);
        }
        // Collision joueur <-> ennemis 
        const SDL_FRect corpsJoueur = joueur.GetRect();
        for (const auto& ennemi : ennemis)
        {
            if (seRecouvrent(corpsJoueur, ennemi->GetRect()))
            {
                joueur.SetLife((joueur.GetLife() - 1));
                ennemi->SetLife(ennemi->GetLife() - 5);
                const std::string texte = "Life : " + std::to_string(joueur.GetLife());
                TTF_SetTextString(texteLife, texte.c_str(), 0);
                break;
            }
            if (ennemi->GetRect().x <= 0.0f)
            {
                joueur.SetLife((joueur.GetLife() - 3));
            }
        }

        // Collision joueur <-> projectiles ennemis 
        for (auto& baguette : tirsEnnemis.Liste())
        {
            if (baguette.actif && seRecouvrent(corpsJoueur, baguette.rect))
            {
                joueur.SetLife(joueur.GetLife() - baguette.Damage());
                baguette.actif = false;
                const std::string texte = "Life : " + std::to_string(joueur.GetLife());
                TTF_SetTextString(texteLife, texte.c_str(), 0);
                break;
            }
        }

        // Partie terminee
        if (joueur.GetLife() <= 0)
        {
            render(rendu, plans, joueur, ennemis, tirsEnnemis, cameraX, texteScore, texteLife, texteWave);
            SDL_Log("Game over !");
            intQuit = AfficherEcranFin(rendu, "assets/Menu/Gameoverwazo.png") ? 2 : 0;
            break;
        }

        if (prochainMob == mobWave.size() && ennemis.empty())
        {
            // false = pas de fichier suivant : il n'y a plus de vagues
            if (!ChargerNiveau(++numeroVague))
            {
                render(rendu, plans, joueur, ennemis, tirsEnnemis, cameraX, texteScore, texteLife, texteWave);
                SDL_Log("Victoire !");
                intQuit = AfficherEcranFin(rendu, "assets/Menu/Youwinwazo.png") ? 2 : 0;
                break;
            }
            const std::string texte = "Wave : " + std::to_string(numeroVague);
            TTF_SetTextString(texteWave, texte.c_str(), 0);
            prochainMob = 0;
            chronoApparition = 0;
        }

        parallax(cameraX, secondes);
        if (!render(rendu, plans, joueur, ennemis, tirsEnnemis, cameraX, texteScore, texteLife, texteWave)) break;
        SDL_Delay(8);
    }
    if (intQuit == 1) SDL_Log("Dessin : %s", SDL_GetError());
    for (auto& plan : plans) SDL_DestroyTexture(plan.texture);
    TTF_DestroyText(texteScore);
    TTF_DestroyText(texteLife);
    TTF_DestroyText(texteWave);
    TTF_CloseFont(police);
    TTF_DestroyRendererTextEngine(moteurTexte);
    return intQuit;
}
