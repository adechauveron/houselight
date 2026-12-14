#pragma once
#include "Utilities.h"

class Projectile
{
public:
	int damage = 1;
	Calque sprite;
	SDL_FRect rect{ 0.0f, 0.0f, 30.0f, 10.0f };
	float vitesse = 900.0f;
	float direction = 1.0f;   // 1 = vers la droite, -1 = vers la gauche
	bool actif = false;

	int Damage();

	// dir = 1 (droite) ou -1 (gauche)
	void Lancer(float x, float y, float dir = 1.0f);
	void MettreAJour(double secondes);
};

class Tirs
{
	std::vector<Projectile> projectiles;

public:
	void Tirer(float x, float y, float direction = 1.0f);
	void MettreAJour(double secondes);

	// Couleur par défaut : jaune (joueur)
	bool DessinerProjectile(SDL_Renderer* rendu,
		Uint8 r = 255, Uint8 g = 230, Uint8 b = 0) const;

	std::vector<Projectile>& Liste() 
	{ 
		return projectiles; 
	}
};