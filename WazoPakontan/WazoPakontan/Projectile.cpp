#include "Projectile.h"

int Projectile::Damage()
{
	return damage;
}

static bool estInactif(const Projectile& baguette)
{
	return !baguette.actif;
}

void Tirs::MettreAJour(double secondes)
{
	for (auto& baguette : projectiles)
		baguette.MettreAJour(secondes);

	// On retire ceux qui sont sortis de l'ecran == estInactif 
	projectiles.erase(std::remove_if(projectiles.begin(), projectiles.end(), estInactif),projectiles.end());
}

void Projectile::Lancer(float x, float y, float dir)
{
	direction = dir;
	// vers la gauche, le projectile part du bord gauche de l'ennemi
	rect.x = (dir < 0.0f) ? x - rect.w : x;
	rect.y = y - rect.h / 2.0f;
	actif = true;
}

void Projectile::MettreAJour(double secondes)
{
	if (!actif) return;
	rect.x += static_cast<float>(vitesse * direction * secondes);
	if (rect.x > largeur || rect.x + rect.w < 0.0f)
		actif = false;
}

void Tirs::Tirer(float x, float y, float direction)
{
	Projectile baguette;
	baguette.Lancer(x, y, direction);
	projectiles.push_back(baguette);
}

bool Tirs::DessinerProjectile(SDL_Renderer* rendu, Uint8 r, Uint8 g, Uint8 b) const
{
	if (projectiles.empty()) return true;

	SDL_SetRenderDrawColor(rendu, r, g, b, 255);
	for (const auto& baguette : projectiles)
	{
		if (!SDL_RenderFillRect(rendu, &baguette.rect)) return false;
	}
	return true;
}