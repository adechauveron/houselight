#pragma once
#include "Entity.h"
#include "Projectile.h"

class Ennemies:public Entity
{
protected:
	float directionX = -1.0f;
	float directionY = 0.0f;
	float vitesse = 150.0f;

	void MoveStraightLine(double secondes);

public:
	//Constructeurs et Destructeurs
	Ennemies();
	virtual ~Ennemies() { std::cout << "Ennemies detruite\n"; }

	//Fonctions Utiles
	virtual void MoveEnnemies(double secondes) =0;

	void ShootEnnemies(Projectile& bullet);

	void UpdateEnnemies(Tirs& tirs, int& score);
};


//Subclasse d'Ennemies

//TEMPORAIRE
inline constexpr float tailleMob = 64.0f;

class mob :public Ennemies
{
public:
	mob(SDL_Renderer* rendu, float departX, float departY);
	virtual void MoveEnnemies(double secondes) override;
};

class mob2 :public Ennemies
{
public:
	mob2(SDL_Renderer* rendu, float departX, float departY);
	virtual void MoveEnnemies(double secondes) override;
};

class mob3 :public Ennemies
{
public:
	mob3(SDL_Renderer* rendu, float departX, float departY);
	virtual void MoveEnnemies(double secondes) override;
};