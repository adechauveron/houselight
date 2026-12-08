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
void Entity::Move(double secondes, int dx, int dy)
{
	GetPosition();
	const double norme = std::hypot(dx, dy);
	if (norme > 0) {
		x = x * 190 * secondes;
		y = y * 190 * secondes;
	}
}

<<<<<<< Updated upstream
void Entity::Shoot()
=======

void Entity::Shoot(Projectile& bullet)
>>>>>>> Stashed changes
{
	GetDamage();
}

bool Entity::Kill()
{
	return life < 0;
}
