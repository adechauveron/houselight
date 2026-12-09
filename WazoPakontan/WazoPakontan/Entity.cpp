#include "Entity.h"

Entity::Entity()
{
	std::cout << "Entity construite\n";
	SetTexture(nullptr, "Pigeon_MainChr/Pigeon idle.png");
}

//Getters
int Entity::GetLife()
{
	return life;
}

/*int Entity::GetDamage()
{
	return bullet.damage;
}
*/
float Entity::GetPosition(int index)
{
	float pos[4] = { x, y, w, h };
	return pos[index];
}

//Setters
void Entity::SetLife(int health)
{
	life = health;
}

/*
void Entity::SetDamage(int hurt)
{
	bullet.damage = hurt;
}
*/
void Entity::SetPosition(float coordx, float coordy, float coordw, float coordh)
{
	x = coordx;
	y = coordy;
	w = coordw;
	h = coordh;
}

//Fonction de Déplacement Commune TEMPORAIRE
void Entity::Move(SDL_FRect carre, int index,double secondes, int dx, int dy)
{
	GetPosition(index);
	const double norme = std::hypot(dx, dy);
	if (norme > 0) {
		x = x * 190.0f * secondes;
		y = y * 190.0f * secondes;
	}
}

//Fonction de Tir Commun TEMPORAIRE
/*void Entity::Shoot(Projectile& bullet)
{
	GetDamage();
}
*/

//Peut être utilisé pour remove les ennemis de la map
bool Entity::Kill()
{
	return life < 0;
}

//Sprite
SDL_Texture* Entity::SetTexture(SDL_Renderer* rendu, const char* fichier)
{
	// Deja chargee avec ce fichier : on la reutilise
	if (sprite.texture && std::string(sprite.fichier) == fichier)
		return sprite.texture;

	const char* base = SDL_GetBasePath();
	if (!base) {
		SDL_Log("Dossier du jeu : %s", SDL_GetError());
		return nullptr;
	}

	const std::string chemin = std::string(base) + "assets/" + fichier;
	SDL_Texture* texture = IMG_LoadTexture(rendu, chemin.c_str());
	if (!texture) {
		SDL_Log("Chargement de %s : %s", chemin.c_str(), SDL_GetError());
		return nullptr;
	}

	// On libere l'ancien sprite si on en change
	if (sprite.texture)
		SDL_DestroyTexture(sprite.texture);

	sprite.fichier = fichier;
	sprite.texture = texture;
	return texture;
}

SDL_Texture* Entity::GetTexture() const
{
	return sprite.texture;
}
