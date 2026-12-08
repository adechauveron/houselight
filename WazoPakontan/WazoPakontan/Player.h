#pragma once
#include "Entity.h"
#include "Utilities.h"

class Player:public Entity
{
	int life = 1;
	int damage = 1;
	float x = 0;
	float y = 0;
	float w = 0;
	float h = 0;
	Calque sprite;
public:
	Player();
	virtual ~Player() { std::cout << "Player detruite\n"; }
	
	void ChangeWeapon();
	void MovePlayer(float secondes, int dx, int dy);
	void ShootPlayer(Projectile& bullet);
};

