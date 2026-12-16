#pragma once
#include "Entity.h"
#include "Projectile.h"

class Ennemies :public Entity
{
protected:
	int scoreEnnemis = 1;
	float directionX = -1.0f;
	float directionY = 0.0f;
	float vitesse = 150.0f;

	float delaiTir = 2.0f;   // secondes entre deux tirs
	float chronoTir = 0.0f;

	void MoveStraightLine(double secondes);


public:
	Ennemies();
	virtual ~Ennemies() { std::cout << "Ennemies detruite\n"; }

	virtual void MoveEnnemies(SDL_Renderer* rendu, double secondes) = 0;
	SDL_FRect GetRect() const override;
	// Tire vers la gauche selon le cooldown
	void ShootEnnemies(Tirs& tirsEnnemis, double secondes);

	void UpdateEnnemies(Tirs& tirs, int& score);
};


//Subclasse d'Ennemies

//TEMPORAIRE
inline constexpr float tailleMob = 64.0f;

class mob :public Ennemies
{
public:
	mob(SDL_Renderer* rendu, float departX, float departY);
	float courbe = SDL_rand(2.0f)+1.0f;
	virtual void MoveEnnemies(SDL_Renderer* rendu, double secondes) override;
};

class mob2 :public Ennemies
{
public:
	mob2(SDL_Renderer* rendu, float departX, float departY);
	virtual void MoveEnnemies(SDL_Renderer* rendu, double secondes) override;
};

class mob3 :public Ennemies
{
public:
	mob3(SDL_Renderer* rendu, float departX, float departY);
	virtual void MoveEnnemies(SDL_Renderer* rendu, double secondes) override;
	void MoveMacaron(double secondes);
	float max = 300.0f;
	float stop = 1000.0f + SDL_rand(max);
};

class Boss :public Ennemies
{
	float chronoChangement = 0.0f; // temps restant avant le prochain "tirage" de direction

public:
	Projectile projectile;
	Boss(SDL_Renderer* rendu, float departX, float departY);
	virtual void MoveEnnemies(SDL_Renderer* rendu, double secondes) override;
	void MovementBoss(SDL_Renderer* rendu, double secondes);
	void UpdateBoss(SDL_Renderer* rendu, int phase);
};