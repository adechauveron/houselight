#pragma once
#include "Entity.h"
#include "Projectile.h"

class Player:public Entity
{
	Tirs tirs;

	// Pour l'animation du joueur
	IMG_Animation* vol = nullptr;
	std::vector<SDL_Texture*> texturesVol;
	int imageActuelle = 0;
	double chronoImage = 0; // temps entre les frames
	void Animer(double secondes);

public:
	Player();
	virtual ~Player();

	bool LoadAnimation(SDL_Renderer* rendu);
	SDL_Texture* GetTexture() const override;
	//Fonctions Utiles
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


