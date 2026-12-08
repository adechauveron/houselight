#include "Ennemies.h"

Ennemies::Ennemies()
{
	std::cout << "Ennemies construite\n";
}

void Ennemies::MoveEnnemies(double secondes, int dx, int dy)
{
	Move(secondes, dx, dy);
}

void Ennemies::ShootEnnemies(Projectile& bullet)
{
	Shoot(bullet);
}
