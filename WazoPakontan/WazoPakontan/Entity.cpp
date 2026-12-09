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
	return bullet.damage;
}
float Entity::GetPosition()
{
	return x, y, w, h;
}

//Setters
void Entity::SetLife(int health)
{
	life = health;
}
void Entity::SetDamage(int hurt)
{
	bullet.damage = hurt;
}
void Entity::SetPosition(float coordx, float coordy, float coordw, float coordh)
{
	x = coordx;
	y = coordy;
	w = coordw;
	h = coordh;
}

//Fonction de Déplacement Commune TEMPORAIRE
void Entity::Move(SDL_FRect carre,double secondes, int dx, int dy)
{
	GetPosition();
	const double norme = std::hypot(dx, dy);
	if (norme > 0) {
		x = x * 190 * secondes;
		y = y * 190 * secondes;
	}
}

//Fonction de Tir Commun TEMPORAIRE
void Entity::Shoot(Projectile& bullet)
{
	GetDamage();
}

//Peut être utilisé pour remove les ennemis de la map
bool Entity::Kill()
{
	return life < 0;
}
