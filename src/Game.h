#pragma once
#include "Utility.h"

class Reader;
class Entity;
struct EntityTemplate;

class Game {
    public:
        /* Initial game variables */
        /* Paths */
        std::vector<std::string> TILEPATHS;
        std::vector<std::string> ICONPATHS;
        std::vector<std::string> MUSICPATHS;
        std::vector<std::string> AUDIOPATHS;
        /* Screen */
        float SCREENWIDTH;
        float SCREENHEIGHT;
        std::string FONTPATH;
        float FONTSIZE;
        float FONTSPEED;
        float ANIMATIONSPEED;
        bool SHOWBOXES;
        /* Entities */
        std::vector<EntityTemplate> ENTITYTEMPLATES;
        /* Map */
        int MAXENTITIES;
        int MAPWIDTH;
        int MAPHEIGHT;
        int TILEWIDTH;
        int TILEHEIGHT;
        Vector MAPOFFSET;
        std::vector<std::string> MAPSET;
        std::vector<std::string> TILESET;
        std::unordered_map<std::string, int> TILEIDS;
        std::vector<std::vector<int>> TILEMAP;
        std::vector<std::string> NPCSET;
        std::unordered_map<std::string, int> NPCIDS;
        std::vector<std::vector<int>> NPCMAP;
        std::vector<std::vector<std::string>> DIALOGUE;

        /* Gameloop variables */
        std::vector<SDL_Texture*> mapTileList;
        std::vector<SDL_Texture*> iconList;
        Uint64 ticks;
        float delta;
        bool interacting;
        int map;

        std::unordered_map<std::string, Entity> existingEntities;
        std::vector<Entity*> entityOrder;

        void setMap(const Reader& reader, int map);
        int orderEntity(Entity *entity);
        bool isInView(SDL_FRect rect) const;
        bool isOnMap(const Entity& entity) const;
        void highlight(SDL_Renderer *renderer, SDL_FRect drect);
        void quit();
};
