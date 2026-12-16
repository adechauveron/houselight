#pragma once
#include "Ennemies.h"
#include "Player.h"
#include "Utilities.h"
#include "Affichage.h"


enum class MobType { Mob1, Mob2, Mob3, Boss};

// extern means it's defined somewhere else (level.cpp)
extern std::vector<MobType> mobWave;
extern std::vector<float> mobDelais;

bool ChargerNiveau(int numero);


class Levels
{
	int current_level = 1;
	static const int lvlnb = 3;
	static const int enmnb = 4;
	Player pigeon;
	std::vector<std::unique_ptr<Ennemies>> Societe;
	std::array<std::string, lvlnb> levels = {};

	struct Parser
	{
		std::string id;
	};

public:
	Levels();
	virtual ~Levels() { std::cout << "Player detruite\n"; }

	void SpawnEnnemies();
	void Wave();
	void SpawnPlayer();
	void LoadLevels(std::string id);
	void NextLevel(std::string id, int current_level);
};

