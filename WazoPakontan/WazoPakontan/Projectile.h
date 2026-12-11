#pragma once
#include "Utilities.h"


class Projectile
{
public:
	int damage = 1;
	Calque sprite;
	SDL_FRect rect{ 0.0f, 0.0f, 30.0f, 10.0f };
	float vitesse = 900.0f;
	bool actif = false; //quand le tir est actif

	int Damage();

	// Place le projectile au point de depart
	void Lancer(float x, float y);

	// Fait avancer le projectile ; il se desactive en sortant de l'ecran
	void MettreAJour(double secondes);
};


// Gere tous les projectiles à l'écran
class Tirs
{
	std::vector<Projectile> projectiles;

public:
	void Tirer(float x, float y);
	void MettreAJour(double secondes);

	// Dessine chaque projectile comme un rectangle TEMPORAIRE
	bool DessinerProjectile(SDL_Renderer* rendu) const;

	//liste les projectiles
	std::vector<Projectile>& Liste() 
	{ 
		return projectiles; 
	}
};
