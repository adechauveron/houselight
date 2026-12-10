#include "Ennemies.h"

Ennemies::Ennemies()
{
	std::cout << "Ennemies construite\n";
}


//Utilise la fonction commune mais le dx et le dy seront random
void mob::MoveEnnemies(double secondes, int dx, int dy)
{
	Move(secondes, dx, dy);
}

//Utilise la fonction commune

void Ennemies::ShootEnnemies(Projectile& bullet)
{
	Shoot(bullet);
}

//Si Ennemis tués ou en bord de map TEMPORAIRE
void Ennemies::UpdateEnnemies(mob badguy)
{
	Kill();

	if (badguy.x == 0.0f || badguy.y == 0.0f)
	{
		badguy.life = 0;
		Kill();
	}
}

void mob2::MoveEnnemies(double secondes, int dx, int dy)
{
	Move(secondes, dx, dy);
}
