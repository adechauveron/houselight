#include "Ennemies.h"

Ennemies::Ennemies()
{
	std::cout << "Ennemies construite\n";
}


//Utilise la fonction commune mais le dx et le dy seront random
void Ennemies::MoveEnnemies(SDL_FRect carre,int index, double secondes, int dx, int dy)
{
	Move(carre,index,secondes, dx, dy);
}

//Utilise la fonction commune
/*
void Ennemies::ShootEnnemies(Projectile& bullet)
{
	Shoot(bullet);
}
*/
//Si Ennemis tués ou en bord de map TEMPORAIRE
void Ennemies::UpdateEnnemies(Ennemies ennemy)
{
	Kill();

	if (ennemy.x == 0.0f || ennemy.y == 0.0f)
	{
		ennemy.life = 0;
		Kill();
	}
}
