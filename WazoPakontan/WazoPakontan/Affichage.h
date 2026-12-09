#pragma once
#include "Utilities.h" 
#include <SDL3/SDL.h>

inline constexpr int largeur = 1600;
inline constexpr int hauteur = 900;

using Calques = std::array<Calque, 16>;

static bool dessinerCalque(SDL_Renderer* rendu, Calques& plans, double cameraX);
// loads every files in different arrays (like plans for the parallax)
// Pas sur de cette fonction
bool loadFiles(SDL_Renderer* rendu, Calques& plans);
// Calculates the parallax movement of the background based on delta time
void parallax(double& cameraX, double secondes);
// Shows the current calculated frame (ment to be in a game loop)
bool render(SDL_Renderer* rendu, const Calques& plans, double cameraX);
// boucle qui affiche tout
int gameLoopRender(SDL_Renderer* rendu);