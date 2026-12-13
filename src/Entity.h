#pragma once
#include "Utility.h"

class Game;
class Camera;

struct Hitbox : SDL_FRect {
    int layer;
};

struct EntityTemplate {
    int type;
    std::string group;
    std::vector<std::string> texturePaths;
    std::vector<SDL_Texture*> textures;
    SDL_FRect rect;
    Hitbox hitbox;
    float speed;
    float range;
    float searchAngle;
};

struct Effect {
    std::string name;
    int strength;
    float time;
};

/**
 * Represents a movable, interactable, and modifiable object in the world.
 * - Defined entities MUST be listed in `data.json`, and references to their creation MUST use their unique identifier.
 * - Entity attributes are almost entirely declared in `entity.json`, using their unique identifier.
 * - If applicable, the entity can be configured to speak upon interaction in `dialogue.json`, using their unique identifier.
 */
class Entity {
    public:
        Entity() = default;
        Entity(const Game& game, int templateid, Vector spawnpos);

        int type;
        std::string group;
        SDL_FRect prect; /* Physics position */
        SDL_FRect drect; /* Rendering position */
        float speed;
        bool ordered = false;
        int map;

        void updateEntity(const Camera& camera);
        void applyDisplacement(Vector offset, const std::unordered_map<std::string, Entity>& allEntities);
        void updateRenderPosition(const Camera& camera);
        void updateSprite();
        void inflictDamage(int amount);
        void inflictEffect(std::string effect, int duration);
        Entity* getClosestTarget(const std::vector<Entity*> order, std::string group);
        float getDistanceTo(SDL_FRect target) const;
        float getDirectionTo(SDL_FRect target) const;
        Vector getChaseVectorTo(Entity target) const;
        SDL_Texture* getSprite() const;
        Hitbox getHitbox() const;
        float getRange() const;
        float getDir() const;
    
    private:
        int texture = 0;
        std::vector<SDL_Texture*> textures;
        Vector displacement = { 0, 0 };
        Hitbox hitbox;
        float dir;
        float range;
        float searchAngle;
        std::vector<Entity*> inRange;
        std::vector<Effect> effects;
        float health;

        bool isColliding(SDL_FRect target) const;
};
