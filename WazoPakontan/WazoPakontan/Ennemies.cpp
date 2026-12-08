#include "Ennemies.h"

Ennemies::Ennemies()
{
	std::cout << "Ennemies construite\n";
}

void Ennemies::MoveEnnemies(SDL_FRect carre,double secondes, int dx, int dy)
{
	Move(carre,secondes, dx, dy);
}

void Ennemies::ShootEnnemies(Projectile& bullet)
{
	Shoot(bullet);
}
