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


mob::mob(SDL_Renderer* rendu, float departX, float departY)
{
	SetTexture(rendu, "Enemy/Bread.png");
	SetPosition(departX, departY, tailleMob, tailleMob);
	directionX = -1.0f;
	directionY = 0.0f;
	vitesse = 150.0f;
}

//Utilise la fonction commune mais le dx et le dy seront random
void mob::MoveEnnemies(double secondes)
{
	MoveStraightLine(secondes);
}

mob2::mob2(SDL_Renderer* rendu, float departX, float departY)
{
	SetTexture(rendu, "Enemy/Croissant.png");
	SetPosition(departX, departY, tailleMob, tailleMob);
	directionX = -1.0f;
	directionY = 0.0f;
	vitesse = 260.0f;
}
void mob2::MoveEnnemies(double secondes)
{
	MoveStraightLine(secondes);
}

mob3::mob3(SDL_Renderer* rendu, float departX, float departY)
{
	SetTexture(rendu, "Enemy/Macaron.png");
	SetPosition(departX, departY, tailleMob, tailleMob);
	directionX = -1.0f;
	directionY = 0.0f;
	vitesse = 50.0f;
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

void Ennemies::UpdateEnnemies(Tirs& tirs,int& score)
{
	if (x + w < 0.0f || x > largeur || y + h < 0.0f || y > hauteur)
		life = 0;

	const SDL_FRect corps{ x, y, w, h };
	for (auto& baguette : tirs.Liste())
	{
		if (baguette.actif && seRecouvrent(corps, baguette.rect))
		{
			life -= baguette.Damage();
			score += 1;
			baguette.actif = false;   
			break;
		}
	}
}

