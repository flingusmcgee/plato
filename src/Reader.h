#pragma once
#include "Utility.h"

class Game;
struct WeaponTemplate;

namespace Reader {
    bool readGameData(Game& game);
    bool readMapData(Game& game, int map);
    WeaponTemplate readWeaponData(const Game& game, std::string name);
};
