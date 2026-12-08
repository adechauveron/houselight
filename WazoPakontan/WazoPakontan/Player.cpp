#include "Player.h"

Player::Player()
{
	std::cout << "Player construite\n";
}

void Player::ChangeWeapon()
{
}

void Player::MovePlayer(float secondes, int dx, int dy)
{
	double reserve = 0;
	constexpr double pas = 1.0 / 120.0;
	const Uint64 maintenant = SDL_GetTicksNS();
	Uint64 precedent = SDL_GetTicksNS();


	reserve += std::min((maintenant - precedent) / 1.0e9, 0.1);
	precedent = maintenant;

	

	while (reserve >= pas) {
		Move(pas, dx, dy);
		reserve -= pas;
	}
}

void Player::ShootPlayer(Projectile& bullet)
{
	Shoot(bullet);
}
