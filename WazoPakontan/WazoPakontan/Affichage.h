#pragma once
#include "Utilities.h" 
#include <SDL3/SDL.h>

inline constexpr int largeur = 1600;
inline constexpr int hauteur = 900;

using Calques = std::array<Calque, 16>;

static bool dessinerCalque(SDL_Renderer* rendu, Calques& plans, double cameraX);
// loads every files in different arrays (like plans for the parallax)
void loadFiles();
// Calculates the parallax movement of the background based on delta time
int parallax(SDL_Renderer* rendu);
// Shows the current calculated frame (ment to be in a game loop)
void afficher(SDL_Renderer* rendu);