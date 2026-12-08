#pragma once
#include "Utilities.h" 
#include <SDL3/SDL.h>

inline constexpr int largeur = 1600;
inline constexpr int hauteur = 900;

using Calques = std::array<Calque, 16>;

bool dessinerCalque(SDL_Renderer* rendu, Calques& plans, double cameraX);
int parallax(SDL_Renderer* rendu);