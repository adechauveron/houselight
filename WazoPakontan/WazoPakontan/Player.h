#pragma once
#include "Entity.h"
#include "Ennemies.h"
#include "Projectile.h"

class Player:public Entity
{
	Tirs tirs;
	int score =0;

public:
	Player();
	virtual ~Player() { std::cout << "Player detruite\n"; }
	//Fonctions Utiles
	void ChangeWeapon();
	void MovePlayer(double secondes, int dx, int dy);
	
	//Tirs du joueurs
	void ShootPlayer();
	//POUR L4INSTANT UPDATE LES TIRS
	void UpdatePlayer(double secondes);

	const Tirs& GetTirs() const 
	{ 
		return tirs; 
	}

	Tirs& ObtainTirs()
	{
		return tirs;
	}
//protected:
//	// Flight animation test
//	IMG_Animation Flight = { 
//		128,
//		128,
//		6,
//		{"Pigeon_MainChr/Pigeon_fly_1.png",
//		"Pigeon_MainChr/Pigeon_fly_2.png",
//		"Pigeon_MainChr/Pigeon_fly_3.png", AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA
//		"Pigeon_MainChr/Pigeon_fly_4.png",
//		"Pigeon_MainChr/Pigeon_fly_5.png",
//		"Pigeon_MainChr/Pigeon_fly_6.png"},
//		25
//	}
};							  


