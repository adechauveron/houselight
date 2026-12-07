#pragma once
#include "Utilities.h" 
#include <SDL3/SDL.h>

inline constexpr int largeur = 1600;
inline constexpr int hauteur = 900;
inline constexpr float scrollSpeed = 200.0f;

using Calques = std::array<Calque, 16>;

bool chargerCalques(SDL_Renderer* rendu, Calques& plans);
bool dessiner(SDL_Renderer* rendu, const Calques& plans);