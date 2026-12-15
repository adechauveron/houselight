#pragma once
#include "Utilities.h"

class Projectile
{
public:
	int damage = 1;
	Calque sprite;
	SDL_FRect rect{ 0.0f, 0.0f, 48.0f, 30.0f };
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
	SDL_Texture* texture = nullptr;

public:
	void Tirer(float x, float y, float direction = 1.0f);
	void MettreAJour(double secondes);

	Tirs() = default;
	Tirs(const Tirs&) = delete;   // pour ne pas detruire la texture deux fois
	Tirs& operator=(const Tirs&) = delete;
	~Tirs();

	// fichier : chemin a partir du dossier assets
	bool LoadSprite(SDL_Renderer* rendu, const std::string& fichier);
	bool DessinerProjectile(SDL_Renderer* rendu) const;

	std::vector<Projectile>& Liste() 
	{ 
		return projectiles; 
	}
};