#include "Ennemies.h"

Ennemies::Ennemies()
{
	std::cout << "Ennemies construite\n";
}

void Ennemies::MoveEnnemies()
{
	Move();
}

void Ennemies::ShootEnnemies(Projectile& bullet)
{
	Shoot(bullet);
}
