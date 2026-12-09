#include "Levels.h"

Levels::Levels()
{
}

void Levels::SpawnEnnemies()
{
	if (current_level != 3)
	{
		for (int i = 0; i < enmnb-1; i++)
		{
			//Société[i];
		}
	}
	else
	{
		//Société[enmnb];
	}
}

void Levels::Wave()
{
	SpawnEnnemies();
}

void Levels::SpawnPlayer()
{
	pigeon;
}

void Levels::LoadLevels(std::string id)
{
	for (int i = 0; i < lvlnb; i++)
	{
		levels[i] = id;
	}
}

void Levels::NextLevel(std::string id, int current_level)
{
	LoadLevels(id);
	current_level += 1;
}
