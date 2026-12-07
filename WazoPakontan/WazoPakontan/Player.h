#pragma once
#include "Entity.h"

class Player:public Entity
{
public:
	Player();
	virtual ~Player() { std::cout << "Player detruite\n"; }
	
	void ChangeWeapon();
	void MovePlayer();
	void ShootPlayer();
};

