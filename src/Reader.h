#pragma once
#include "Utility.h"

class EntityTemplate;
class Game;

class Reader {
    public:
        const std::string DATAPATHBASE = "../../data/";
        const std::string ASSETPATHBASE = "../../";

        bool readGameData(Game& game);
        bool readMapData(Game& game, int map);
};
