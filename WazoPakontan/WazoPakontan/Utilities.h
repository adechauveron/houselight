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

struct TexteDynamique {
    TTF_Font* police = nullptr;
    SDL_Texture* texture = nullptr;
    SDL_FRect rect = { 0.0f, 0.0f, 0.0f, 0.0f };
    std::string texteActuel = "";
    SDL_Color couleur = { 255, 255, 255, 255 };

    void mettreAJour(SDL_Renderer* renderer, const std::string& nouveauTexte, float x, float y) {
        rect.x = x;
        rect.y = y;

        // On ne régénère la texture que si le texte a réellement changé
        if (nouveauTexte == texteActuel && texture != nullptr) {
            return;
        }

        texteActuel = nouveauTexte;

        // Détruire l'ancienne texture avant d'en créer une nouvelle
        if (texture != nullptr) {
            SDL_DestroyTexture(texture);
            texture = nullptr;
        }

        if (texteActuel.empty()) return;

        // 1. Créer la surface (0 indique que la chaîne est terminée par '\0')
        SDL_Surface* surface = TTF_RenderText_Blended(police, texteActuel.c_str(), 0, couleur);
        if (!surface) return;

        // 2. Convertir en texture et récupérer les dimensions
        texture = SDL_CreateTextureFromSurface(renderer, surface);
        rect.w = static_cast<float>(surface->w);
        rect.h = static_cast<float>(surface->h);

        // 3. Libérer la surface devenue inutile
        SDL_DestroySurface(surface);
    }

    void afficher(SDL_Renderer* renderer) {
        if (texture != nullptr) {
            SDL_RenderTexture(renderer, texture, nullptr, &rect);
        }
    }

    void nettoyer() {
        if (texture) SDL_DestroyTexture(texture);
        if (police) TTF_CloseFont(police);
    }
};

inline constexpr int largeur = 1500;
inline constexpr int hauteur = 800;

bool seRecouvrent(const SDL_FRect& a, const SDL_FRect& b);