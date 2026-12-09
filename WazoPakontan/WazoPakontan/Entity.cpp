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
