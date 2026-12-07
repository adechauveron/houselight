#pragma once
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <array>
#include <cmath>
#include <string>

struct Calque {
    const char* fichier;
    double facteur;
    SDL_Texture* texture = nullptr;
};