#pragma once
#include "Entity.h"
#include "Projectile.h"
class Player:public Entity
{
public:
	Player();
	virtual ~Player() { std::cout << "Player detruite\n"; }
	//Fonctions Utiles
	void ChangeWeapon();
	void MovePlayer(double secondes, int dx, int dy);
	/*
		void ShootPlayer(Projectile& bullet);
	*/
	void MovePlayer(float secondes,int index, int dx, int dy);
	void ShootPlayer(Projectile& bullet);

};

