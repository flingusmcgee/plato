#pragma once
#include "Utility.h"

class Entity;
struct EntityTemplate;
struct Effect;

class Game {
    public:
        /* Initial game variables */
        /* Paths */
        std::string PATHBASE;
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
        std::vector<std::string> EFFECTSET;
        std::unordered_map<std::string, Effect> EFFECTS;
        float FRICTION;
        float HITCOOLDOWN;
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

        std::unordered_map<std::string, Entity> existingEntities; /* Contains all entities that have ever been initialized */
        std::vector<Entity*> entityOrder; /* Maintained as a y-ordered list used for rendering */

        void setPathBase();
        void setMap(int map);
        int orderEntity(Entity *entity);
        bool isInView(SDL_FRect rect) const;
        bool isOnMap(const Entity& entity) const;
        void highlight(SDL_Renderer *renderer, SDL_FRect drect) const;
        float getProgress(float reftick, float exponent, float multiplier) const;
        void quit();
};
