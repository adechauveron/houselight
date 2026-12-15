#include "Levels.h"

Levels::Levels()
{
}

void Levels::SpawnEnnemies()
{
	if (current_level != 3)
	{
		for (int i = 0; i < enmnb - 1; i++)
		{
			//Societe[i];
		}
	}
	else
	{
		//Societe[enmnb];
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

std::vector<MobType> mobWave;

bool ChargerNiveau(int numero)
{
	const std::string chemin = "ID_Levels/Level_" + std::to_string(numero) + ".txt";
	std::ifstream f(chemin);

	if (!f.is_open()) {
		std::cerr << "Erreur : impossible d'ouvrir " << chemin << '\n';
		return false;
	}

	std::vector<MobType> nouveaux_mobs;
	char c;

	while (f >> c) {
		// c - '0' reviens a faire l'ascii de c - 48
		// pour c = 1 on a 49 - 48
		switch (c - '0') {
		case 1:
			nouveaux_mobs.push_back(MobType::Mob1);
			break;
		case 2:
			nouveaux_mobs.push_back(MobType::Mob2);
			break;
		case 3:
			nouveaux_mobs.push_back(MobType::Mob3);
			break;
		case 4:
			nouveaux_mobs.push_back(MobType::Boss);
			break;
		default:
			std::cerr << "Erreur : caractere invalide '" << c << "' dans " << chemin << '\n';
			return false;
		}
	}

	mobWave = nouveaux_mobs;
	return true;
}