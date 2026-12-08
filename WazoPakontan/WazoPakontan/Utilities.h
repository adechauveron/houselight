#pragma once
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <array>
#include <cmath>
#include <string>
#include <vector>

struct Calque {
    const char* fichier;
    double facteur;
    SDL_Texture* texture = nullptr;
};