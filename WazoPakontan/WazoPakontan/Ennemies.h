#pragma once
#include "Entity.h"
#include "Projectile.h"

class Ennemies:public Entity
{

public:
	//Constructeurs et Destructeurs
	Ennemies();
	virtual ~Ennemies() { std::cout << "Ennemies detruite\n"; }

	//Fonctions Utiles
	virtual void MoveEnnemies(double secondes, int dx, int dy) =0;

	void ShootEnnemies(Projectile& bullet);

	void UpdateEnnemies(mob badguy);
};

class mob :public Ennemies
{
public:
		virtual void MoveEnnemies(double secondes, int dx, int dy) override;
};

class mob2 :public Ennemies
{

};

class mob3 :public Ennemies
{

};