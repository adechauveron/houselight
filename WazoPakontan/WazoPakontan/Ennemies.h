#pragma once
#include "Entity.h"

class Ennemies:public Entity
{
public:
	Ennemies();
	virtual ~Ennemies() { std::cout << "Ennemies detruite\n"; }

	void MoveEnnemies();
	void ShootEnnemies(Projectile& bullet);
};

