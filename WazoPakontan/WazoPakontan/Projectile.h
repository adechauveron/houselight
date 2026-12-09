#pragma once
#include "Utilities.h"
#include "Affichage.h"

class Projectile
{
protected:
	int damage = 1;
	Calque sprite;
	SDL_FRect rect{ 0.0f, 0.0f, 16.0f, 6.0f };
	float vitesse = 900.0f;
	bool actif = false; //quand le tir est actif
public:
	int Damage();

	// Place le projectile au point de depart
	void Lancer(float x, float y);

	// Fait avancer le projectile ; il se desactive en sortant de l'ecran
	void MettreAJour(double secondes);
};

// Gere tous les projectiles du joueur presents a l'ecran
class Tirs
{
	std::vector<Projectile> projectiles;

public:
	void Tirer(float x, float y);
	void MettreAJour(double secondes);
};
