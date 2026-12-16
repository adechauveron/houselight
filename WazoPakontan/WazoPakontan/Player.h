#pragma once
#include "Entity.h"
#include "Ennemies.h"
#include "Projectile.h"

class Player:public Entity
{
	Tirs tirs;
	int score =0;

	// Pour l'animation du joueur
	IMG_Animation* vol = nullptr;
	std::vector<SDL_Texture*> texturesVol;
	int imageActuelle = 0;
	double chronoImage = 0; // temps entre les frames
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
	//Fonctions Utiles
	void ChangeWeapon();
	void MovePlayer(double secondes, int dx, int dy);
	SDL_FRect GetRect() const override;
	SDL_FRect GetHitbox() const override
	{
		const float ex = w / LARGEUR_FRAME;
		const float ey = h / HAUTEUR_FRAME;
		return { x + HITBOX_X * ex, y + HITBOX_Y * ey, HITBOX_W * ex, HITBOX_H * ey };
	}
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


