#include "Ennemies.h"

void Ennemies::MoveStraightLine(double secondes)
{
	x += static_cast<float>(directionX * vitesse * secondes);
	y += static_cast<float>(directionY * vitesse * secondes);
}

bool Boss::CheckCoords()
{
	if (100.0f <=y && y<=700.0f)
	{
		return true;
	}
	return false;
}


void Boss::MovementBossphase1(double secondes)
{
	float min = -10.0f;
	float max = 10.0f;
	if (Boss::CheckCoords())
	{
		directionY = min+SDL_rand(max -min +1.0f);
		y += static_cast<float>(directionY * vitesse * secondes);
	}
	else
	{
		y = SDL_rand(600.0f - 100.0f + 1.0f);
	}
}

Ennemies::Ennemies()
{
	std::cout << "Ennemies construite\n";
	chronoTir = SDL_randf() * delaiTir;
}


mob::mob(SDL_Renderer* rendu, float departX, float departY)
{
	SetTexture(rendu, "Enemy/Bread.png");
	SetPosition(departX, departY, tailleMob, tailleMob);
	directionX = -1.0f;
	directionY = 0.0f;
	vitesse = 150.0f;
	life = 3;
	scoreEnnemis = 50;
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
	scoreEnnemis = 10;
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
	life = 5;
	scoreEnnemis = 100;
}

void mob3::MoveEnnemies(double secondes)
{
	MoveStraightLine(secondes);
}

//Utilise la fonction commune

void Ennemies::ShootEnnemies(Tirs& tirsEnnemis, double secondes)
{
	// Pas de tir tant que le mob n'est pas entièrement à l'écran
	if (x + w > largeur || x < 0.0f) return;

	chronoTir += static_cast<float>(secondes);
	if (chronoTir < delaiTir) return;
	chronoTir = 0.0f;

	tirsEnnemis.Tirer(x, y + h / 2.0f, -1.0f);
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
			if (life <= 0)
			{
				score += scoreEnnemis;
			}
			baguette.actif = false;   
			break;
		}
	}
}

Boss::Boss(SDL_Renderer* rendu, float departX, float departY)
{
	life = 50;
	SetTexture(rendu, "wazo.jfif");
	scoreEnnemis = 1000;
	SetPosition(departX, departY, tailleMob, tailleMob);
	//le Boulanger
	//SetTexture(rendu, "Enemy/Boulanger.png");
}

void Boss::MoveEnnemies(double secondes)
{
	MovementBossphase1(secondes);
	vitesse = 75.0f;
	directionY = 1.0f;
}

