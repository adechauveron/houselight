#pragma once
#include "Entity.h"
#include "Ennemies.h"
#include "Projectile.h"

class Player:public Entity
{
	Tirs tirs;
	int score =0;

	// Pour l'animation du joueur (spritesheet)
	SDL_Texture* sheet = nullptr;
	static constexpr float LARGEUR_FRAME = 256.f;
	static constexpr float HAUTEUR_FRAME = 256.f;
	static constexpr int NB_FRAMES = 6;
	static constexpr double DELAI_FRAME = 0.08; // En secondes cette fois ci
	int imageActuelle = 0;
	double chronoImage = 0;
	SDL_FRect source{ 0, 0, LARGEUR_FRAME, HAUTEUR_FRAME };
	void Animer(double secondes);

public:
	Player();
	virtual ~Player();

	static constexpr float HITBOX_X = 60.f;
	static constexpr float HITBOX_Y = 120.f;
	static constexpr float HITBOX_W = 165.f;
	static constexpr float HITBOX_H = 130.f;

	bool LoadAnimation(SDL_Renderer* rendu);
	SDL_Texture* GetTexture() const override;
	const SDL_FRect* GetSourceRect() const override { return &source; }
	SDL_FRect GetHitbox() const override
	{
		const float ex = w / LARGEUR_FRAME;
		const float ey = h / HAUTEUR_FRAME;
		return { x + HITBOX_X * ex, y + HITBOX_Y * ey, HITBOX_W * ex, HITBOX_H * ey };
	}

	//Fonctions Utiles
	void ChangeWeapon();
	void MovePlayer(double secondes, int dx, int dy);
	SDL_FRect GetRect() const override;
	//Tirs du joueurs
	void ShootPlayer();
	//POUR L'INSTANT UPDATE LES TIRS
	void UpdatePlayer(double secondes);

	const Tirs& GetTirs() const 
	{ 
		return tirs; 
	}

	Tirs& ObtainTirs()
	{
		return tirs;
	}
};