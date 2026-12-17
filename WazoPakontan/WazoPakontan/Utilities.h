#pragma once
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <array>
#include <cmath>
#include <string>
#include <vector>
#include <algorithm>
#include <iostream>
#include <memory>
#include <fstream>

struct Calque {
    const char* fichier ="";
    double facteur = 0.0;
    SDL_Texture* texture = nullptr;
};
// Inline est utile si l'on utilise des fonctions/ variables frequemment
// constexpr est un type special de const qui ont l'air plus optimisees pour la compilation
inline constexpr int largeur = 1500;
inline constexpr int hauteur = 800;

bool seRecouvrent(const SDL_FRect& a, const SDL_FRect& b);