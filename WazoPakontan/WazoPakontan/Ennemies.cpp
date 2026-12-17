#include "Ennemies.h"

void Ennemies::MoveStraightLine(double secondes)
{
	x += static_cast<float>(directionX * vitesse * secondes);
	y += static_cast<float>(directionY * vitesse * secondes);
}



void Boss::UpdateBoss(SDL_Renderer* rendu, int phase)
{
	if (phase == 1) {
		SetTexture(rendu, "Enemy/boulangerMid.png");
		vitesse = 115.0f;
		delaiTir = 0.65f;
	}
	else if (phase == 2) {
		SetTexture(rendu, "Enemy/boulangerMad.png");
		vitesse = 200.0f;
		delaiTir = 0.40f;
	}
	return;
}

void Boss::MovementBoss(SDL_Renderer * rendu, double secondes)
{
	
	if (life < 25)
	{
		UpdateBoss(rendu, 2);
	}
	else if (life < 50)
	{
		UpdateBoss(rendu, 1);
	}


	chronoChangement -= static_cast<float>(secondes);
	if (chronoChangement <= 0.0f)
	{
		if (SDL_randf() < 0.5f)
			directionY = -directionY;
		chronoChangement = 0.3f + SDL_randf() * 1.2f;
	}
	y += directionY * vitesse * static_cast<float>(secondes);

	if (y <= 0.0f)
	{
		y = 0.0f;
		directionY = 1.0f;
	}
	else if (y >= hauteur - h)
	{
		y = hauteur - h;
		directionY = -1.0f;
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
	directionY = courbe;
	vitesse = 150.0f;
	life = 1;
	scoreEnnemis = 100;
	delaiTir = 0.75f;
}

//Utilise la fonction commune mais le dx et le dy seront random
void mob::MoveEnnemies(SDL_Renderer* rendu, double secondes)
{
	MoveStraightLine(secondes);
}

SDL_FRect Ennemies::GetRect() const
{
	constexpr float ratio = 0.7f;

	float hitboxw = w * ratio;
	float hitboxh = h * ratio;

	return { x + (w - hitboxw) / 2.0f,y + (h - hitboxh) / 2.0f, hitboxw, hitboxh };
}

mob2::mob2(SDL_Renderer* rendu, float departX, float departY)
{
	SetTexture(rendu, "Enemy/Croissant.png");
	SetPosition(departX, departY, tailleMob, tailleMob);
	directionX = -1.0f;
	directionY = 0.0f;
	vitesse = 200.0f;
	scoreEnnemis = 25;
	delaiTir = 2.5f;
	life = 3;
}
void mob2::MoveEnnemies(SDL_Renderer* rendu, double secondes)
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
	delaiTir = 1.8f;
	life = 5;
	scoreEnnemis = 50;
	
}

void mob3::MoveEnnemies(SDL_Renderer* rendu, double secondes)
{
	MoveMacaron(secondes);
}

void mob3::MoveMacaron(double secondes)
{
	if (x <= stop)
	{
		delaiTir = 1.1f;
		return;
	}
	else
	{
		x += static_cast<float>(directionX * vitesse * secondes);
	}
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
	life = 75;
	SetTexture(rendu, "Enemy/boulanger.png");
	scoreEnnemis = 1000;
	vitesse = 75.0f;
	delaiTir = 1.5f;
	directionY = 1.0f;
	SetPosition(departX, departY, tailleMob * 2, tailleMob * 2);
}

void Boss::MoveEnnemies(SDL_Renderer* rendu,double secondes)
{
	MovementBoss(rendu,secondes);
}

