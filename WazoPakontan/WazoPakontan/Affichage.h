#pragma once
#include "Utilities.h" 
#include "Entity.h"



inline constexpr int largeur = 1500;
inline constexpr int hauteur = 800;
using Calques = std::array<Calque, 16>;
using Entities = std::vector<Entity>;

static bool dessinerCalque(SDL_Renderer* rendu, Calque& plans, double cameraX);
static bool dessinerEntity(SDL_Renderer* rendu, Entity& entity);
// loads every files in different arrays (like plans for the parallax)
// Pas sur de cette fonction
bool loadFiles(SDL_Renderer* rendu, Calques& plans, Entities& entity);
// Calculates the parallax movement of the background based on delta time
void parallax(double& cameraX, double secondes);
// Shows the current calculated frame (ment to be in a game loop)
bool render(SDL_Renderer* rendu, const Calques& plans, const Entities& entity, double cameraX);
// boucle qui affiche tout
int gameLoopRender(SDL_Renderer* rendu);