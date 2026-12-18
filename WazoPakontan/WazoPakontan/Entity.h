#pragma once
#include "Utilities.h"
#include "Projectile.h"

class Entity
{
protected:
	//Data des Entities 
	int life = 1;
	float x = 0;
	float y = 0;
	float w = 0;
	float h = 0;
	Calque sprite;
	
public:
	//Constructeurs et Destructeurs
	Entity();
	virtual ~Entity() { std::cout << "Entity detruite\n"; }

	//Getters
	int GetLife();
	float GetPosition(int index);
	virtual SDL_FRect GetRect() const { return { x, y, w, h }; }

	SDL_Texture* SetTexture(SDL_Renderer* rendu, const char* fichier);
	virtual SDL_Texture* GetTexture() const;

	//Setters
	void SetLife(int health);
	void SetPosition(float coordx, float coordy, float coordw, float coordh);

	//Fonctions utiles
	void Move(double secondes, int dx, int dy);
};
