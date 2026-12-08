#include "Ennemies.h"

Ennemies::Ennemies()
{
	std::cout << "Ennemies construite\n";
}


//Utilise la fonction commune mais le dx et le dy seront random
void Ennemies::MoveEnnemies(SDL_FRect carre,double secondes, int dx, int dy)
{
	Move(carre,secondes, dx, dy);
}

//Utilise la fonction commune
void Ennemies::ShootEnnemies(Projectile& bullet)
{
	Shoot(bullet);
}
