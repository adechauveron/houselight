#pragma once
#include "Entity.h"

class Ennemies:public Entity
{

public:
	//Constructeurs et Destructeurs
	Ennemies();
	virtual ~Ennemies() { std::cout << "Ennemies detruite\n"; }

	//Fonctions Utiles
	void MoveEnnemies(SDL_FRect carre,double secondes, int dx, int dy);
	void ShootEnnemies(Projectile& bullet);
	void UpdateEnnemies(Ennemies ennemy);
};

