#pragma once

class Entity
{
	int life = 1;
	int damage = 1;
	float x, y, w, h;

public:
	//Getters
	void GetLife();
	void GetDamage();
	void GetPosition();
	//Setters
	int SetLife();
	int SetDamage();
	float SetPosition();

	//Fonctions utiles
	void Move();
	void Shoot();
	void Kill();
};

