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
void Player::MovePlayer(double secondes, int dx, int dy)
{
	Move(secondes, dx, dy);
}


//Utilise la fonction commune/ Cooldown ?/Touche d'activation ?
/*
void Player::ShootPlayer(Projectile& bullet)
{
	Shoot(bullet);
}
*/