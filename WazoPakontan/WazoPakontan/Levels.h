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
