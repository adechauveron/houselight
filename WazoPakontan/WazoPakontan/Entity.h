#pragma once
#include <iostream>

class Entity
{
	int life = 1;
	int damage = 1;
	float x = 0;
	float y = 0;
	float w = 0;
	float h = 0;

public:
	Entity();
	virtual ~Entity() { std::cout << "Entity detruite\n"; }

	//Getters
	int GetLife();
	int GetDamage();
	float GetPosition();

	//Setters
	void SetLife(int health);
	void SetDamage(int hurt);
	void SetPosition(float coordx, float coordy, float coordw, float coordh);

	//Fonctions utiles
<<<<<<< Updated upstream
	void Move();
	void Shoot();
=======
	void Move(double secondes, int dx, int dy);
	void Shoot(Projectile& bullet);
>>>>>>> Stashed changes
	bool Kill();
};

