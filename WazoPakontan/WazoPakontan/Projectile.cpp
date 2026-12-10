#include "Projectile.h"

int Projectile::Damage()
{
	return damage;
}

void Projectile::Lancer(float x, float y)
{
	rect.x = x;
	rect.y = y - rect.h / 2.0f;
	actif = true;
}

void Projectile::MettreAJour(double secondes)
{
	if (!actif) return;
	rect.x += static_cast<float>(vitesse * secondes);
	if (rect.x >  largeur|| rect.x + rect.w < 0.0f)
		actif = false;
}



void Tirs::Tirer(float x, float y)
{
	Projectile baguette;
	baguette.Lancer(x, y);
	projectiles.push_back(baguette);
}

// Renvoie true si le projectile doit etre retire de la liste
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

bool Tirs::DessinerProjectile(SDL_Renderer* rendu) const
{
	if (projectiles.empty()) return true;

	SDL_SetRenderDrawColor(rendu, 255, 230, 0, 255); // jaune
	for (const auto& baguette : projectiles)
	{
		if (!SDL_RenderFillRect(rendu, &baguette.rect)) return false;
	}
	return true;
}

