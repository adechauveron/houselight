#include "Player.h"

Player::Player()
{
	SetPosition(60, 60, 60, 60);
	std::cout << "Player construite\n";
}

//Déjà une arme ce sera bien
void Player::ChangeWeapon()
{
}


//Utilise la fonction commune mais le dx et le dy viennent des touches du clavier
void Player::MovePlayer(float secondes, int index, int dx, int dy)
{
	SDL_FRect carre{ 368.0f, 268.0f, 64.0f, 64.0f };
	double reserve = 0;
	constexpr double pas = 1.0 / 120.0;
	const Uint64 maintenant = SDL_GetTicksNS();
	Uint64 precedent = SDL_GetTicksNS();


	reserve += std::min((maintenant - precedent) / 1.0e9, 0.1);
	precedent = maintenant;

	

	while (reserve >= pas) {
		Move(carre,index,pas, dx, dy);
		reserve -= pas;
	}
}


//Utilise la fonction commune/ Cooldown ?/Touche d'activation ?
/*
void Player::ShootPlayer(Projectile& bullet)
{
	Shoot(bullet);
}
*/