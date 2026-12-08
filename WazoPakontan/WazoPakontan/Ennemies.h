#pragma once
#include "Entity.h"

class Ennemies:public Entity
{
public:
	Ennemies();
	virtual ~Ennemies() { std::cout << "Ennemies detruite\n"; }

	void MoveEnnemies(SDL_FRect carre,double secondes, int dx, int dy);
	void ShootEnnemies(Projectile& bullet);
};

