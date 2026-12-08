#pragma once
#include "Ennemies.h"
#include "Player.h"
#include "Utilities.h"
#include "Affichage.h"


class Levels
{
	int current_level = 1;
	static const int lvlnb = 3;
	static const int enmnb = 4;
	Player pigeon;
	std::array <Ennemies, enmnb> Société = {};
	std::string id;
	std::array<std::string, lvlnb> levels = {};

public:
	Levels();
	virtual ~Levels() { std::cout << "Player detruite\n"; }

	void SpawnEnnemies();
	void Wave();
	void SpawnPlayer();
	void LoadLevels();
	void NextLevel();
};

