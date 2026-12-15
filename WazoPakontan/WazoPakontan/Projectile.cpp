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

Tirs::~Tirs()
{
	if (texture)
		SDL_DestroyTexture(texture);
}

bool Tirs::LoadSprite(SDL_Renderer* rendu, const std::string& fichier)
{
	const char* base = SDL_GetBasePath();
	if (!base) {
		SDL_Log("Dossier du jeu : %s", SDL_GetError());
		return false;
	}

	const std::string chemin = std::string(base) + "assets/" + fichier;
	texture = IMG_LoadTexture(rendu, chemin.c_str());
	if (!texture) {
		SDL_Log("Chargement de %s : %s", chemin.c_str(), SDL_GetError());
		return false;
	}
	SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST); // pixels nets
	return true;
}

bool Tirs::DessinerProjectile(SDL_Renderer* rendu) const
{
	const SDL_FRect source{ 0.0f, 6.0f, 32.0f, 20.0f }; // 6.0f et 20.0f sont pour les parties vides du sprite
	for (const auto& baguette : projectiles)
	{
		if (!SDL_RenderTexture(rendu, texture, &source, &baguette.rect)) return false;
	}
	return true;
}