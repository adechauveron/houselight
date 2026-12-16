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
	bool alive = true;
	Calque sprite;
	Projectile bullet;
	
public:
	//Constructeurs et Destructeurs
	Entity();
	virtual ~Entity() { std::cout << "Entity detruite\n"; }

	//Getters
	int GetLife();
	int GetDamage();
	float GetPosition(int index);
	virtual SDL_FRect GetRect() const { return { x, y, w, h }; }
	virtual SDL_FRect GetHitbox() const { return GetRect(); } // histoire de fix la hitbox du joueur

	SDL_Texture* SetTexture(SDL_Renderer* rendu, const char* fichier);
	virtual SDL_Texture* GetTexture() const;
	// Le rectangle ou on dessine la texture
	virtual const SDL_FRect* GetSourceRect() const { return nullptr; }

	//Setters
	void SetLife(int health);
	void SetDamage(int hurt);
	void SetPosition(float coordx, float coordy, float coordw, float coordh);

	//Fonctions utiles
	void Move(double secondes, int dx, int dy);
	void Shoot(Projectile& bullet);
	bool Kill();
	bool Collision(Projectile& bullet, Entity& entity);


};
