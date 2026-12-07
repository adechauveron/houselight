#include "Entity.h"

Entity::Entity()
{
	std::cout << "Entity construite\n";
}
int Entity::GetLife()
{
	return life;
}

int Entity::GetDamage()
{
	return damage;
}

float Entity::GetPosition()
{
	return x, y, w, h;
}

void Entity::SetLife(int health)
{
	life = health;
}

void Entity::SetDamage(int hurt)
{
	damage = hurt;
}

void Entity::SetPosition(float coordx, float coordy, float coordw, float coordh)
{
	x = coordx;
	y = coordy;
	w = coordw;
	h = coordh;
}

void Entity::Move()
{
	GetPosition();
}

void Entity::Shoot()
{
	GetDamage();
}

bool Entity::Kill()
{
	return life < 0;
}
