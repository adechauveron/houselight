#include "Ennemies.h"

void Ennemies::MoveStraightLine(double secondes)
{
	x += static_cast<float>(directionX * vitesse * secondes);
	y += static_cast<float>(directionY * vitesse * secondes);
}

Ennemies::Ennemies()
{
	std::cout << "Ennemies construite\n";
}


mob::mob(float departX, float departY, Calque mobsprite)
{
	SetPosition(departX, departY, tailleMob, tailleMob);
	directionX = -1.0f;
	directionY = 0.0f;
	vitesse = 150.0f;
	sprite = mobsprite;
}

//Utilise la fonction commune mais le dx et le dy seront random
void mob::MoveEnnemies(double secondes)
{
	MoveStraightLine(secondes);
}

mob2::mob2(float departX, float departY, Calque mobsprite)
{
	SetPosition(departX, departY, tailleMob, tailleMob);
	directionX = -1.0f;
	directionY = 0.0f;
	vitesse = 260.0f;
	sprite = mobsprite;
}
void mob2::MoveEnnemies(double secondes)
{
	MoveStraightLine(secondes);
}

mob3::mob3(float departX, float departY, Calque mobsprite)
{
	SetPosition(departX, departY, tailleMob, tailleMob);
	directionX = -1.0f;
	directionY = 0.0f;
	vitesse = 50.0f;
	sprite = mobsprite;
}

void mob3::MoveEnnemies(double secondes)
{
	MoveStraightLine(secondes);
}

//Utilise la fonction commune

void Ennemies::ShootEnnemies(Projectile& bullet)
{
	Shoot(bullet);
}

//Si Ennemis tués ou en bord de map TEMPORAIRE

void Ennemies::UpdateEnnemies(Tirs& tirs)
{
	if (x + w < 0.0f || x > largeur || y + h < 0.0f || y > hauteur)
		life = 0;

	const SDL_FRect corps{ x, y, w, h };
	for (auto& baguette : tirs.Liste())
	{
		if (baguette.actif && seRecouvrent(corps, baguette.rect))
		{
			life -= baguette.Damage();
			baguette.actif = false;   
			break;
		}
	}
}

