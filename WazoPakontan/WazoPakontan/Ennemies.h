#pragma once
#include "Entity.h"
#include "Utilities.h"

class Ennemies:public Entity
{
	int life = 1;
	int damage = 1;
	float x = 0;
	float y = 0;
	float w = 0;
	float h = 0;
	Calque sprite;
public:
	Ennemies();
	virtual ~Ennemies() { std::cout << "Ennemies detruite\n"; }

	void MoveEnnemies();
	void ShootEnnemies(Projectile& bullet);
};

