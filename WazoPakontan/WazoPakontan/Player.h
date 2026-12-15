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

	bool LoadAnimation(SDL_Renderer* rendu);
	SDL_Texture* GetTexture() const override;
	const SDL_FRect* GetSourceRect() const override { return &source; }
	//Fonctions Utiles
	void ChangeWeapon();
	void MovePlayer(double secondes, int dx, int dy);
	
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