#pragma once
#include "Utility.h"

class EntityTemplate;
class Game;

class Reader {
    public:
        void setPathBase();
        bool readGameData(Game& game) const;
        bool readMapData(Game& game, int map) const;
    
    private:
        std::string PATHBASE = "";
};
