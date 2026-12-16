#pragma once
#include "Utilities.h"
#include "Entity.h"
#include "Player.h"
#include "Ennemies.h"
#include "Menus.h"
#include "Levels.h"



using Calques = std::array<Calque, 16>;
using Entities = std::vector<Entity>;

// Debug
bool AFFICHER_HITBOX = false;

using Ennemis = std::vector<std::unique_ptr<Ennemies>>;

// Pas sur de cette fonction
bool loadFiles(SDL_Renderer* rendu, Calques& plans, Player& joueur);
void parallax(double& cameraX, double secondes);
bool render(SDL_Renderer* rendu, const Calques& plans, Player& joueur,
    const Ennemis& ennemis, const Tirs& tirsEnnemis, double cameraX,
    TTF_Text* texteScore, TTF_Text* texteLife);
// boucle qui affiche tout
int gameLoopRender(SDL_Renderer* rendu);
