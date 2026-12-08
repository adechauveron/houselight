#pragma once
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <array>
#include <cmath>
#include <string>
<<<<<<< Updated upstream
=======
#include <vector>
#include <algorithm>
#include <iostream>
>>>>>>> Stashed changes

struct Calque {
    const char* fichier;
    double facteur = 0.0;
    SDL_Texture* texture = nullptr;
};