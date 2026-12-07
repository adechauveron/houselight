#pragma once
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <array>
#include <cmath>
#include <string>
#include <vector>

struct Calque {
    const char* fichier;
    float facteur = 0.0f;
    SDL_Texture* texture = nullptr;
    float x = 0.0f;
    float y = 0.0f;
};