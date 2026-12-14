#include "Entity.h"

Entity::Entity()
{
	std::cout << "Entity construite\n";
}

//Getters
int Entity::GetLife()
{
	return life;
}

int Entity::GetDamage()
{
	return bullet.Damage();
}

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


void Entity::SetDamage(int hurt)
{
	hurt = bullet.Damage();
}

void Entity::SetPosition(float coordx, float coordy, float coordw, float coordh)
{
	x = coordx;
	y = coordy;
	w = coordw;
	h = coordh;
}

//Fonction de Déplacement Commune TEMPORAIRE
void Entity::Move(double secondes, int dx, int dy)
{
	const double norme = std::hypot(dx, dy);
	//Si aucune touche
	if (norme == 0) return; 

	constexpr double vitesse = 300.0; // pixels par seconde

	// On divise par la norme pour ne pas aller plus vite en diagonale (obtenu après test)
	x += static_cast<float>(dx / norme * vitesse * secondes);
	y += static_cast<float>(dy / norme * vitesse * secondes);

	// On reste dans l'ecran
	x = std::clamp(x, 0.0f, largeur - w);
	y = std::clamp(y, 0.0f, hauteur - h);
}

//Fonction de Tir Commun TEMPORAIRE
void Entity::Shoot(Projectile& bullet)
{
	GetDamage();
}


//Peut être utilisé pour remove les ennemis de la map
bool Entity::Kill()
{
	if (life <= 0)
	{
		alive = false;
		return alive;
	}
	return alive;
}

static bool doesOverlap(SDL_FRect target)
{
	Entity entity;
	return entity.GetPosition(0) + entity.GetPosition(2) > target.x
		&& entity.GetPosition(0) < target.x + target.w
		&& entity.GetPosition(1) + entity.GetPosition(3) > target.y
		&& entity.GetPosition(1) < target.y + target.h;
}

bool Entity::Collision(Projectile& bullet, Entity& entity)
{

	if (doesOverlap(bullet.rect))
	{
		entity.life = 0;
		return entity.Kill();
	}
	return false;
}





//Sprite
SDL_Texture* Entity::SetTexture(SDL_Renderer* rendu, const char* fichier)
{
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
