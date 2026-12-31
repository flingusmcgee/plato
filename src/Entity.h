#pragma once
#include "Utility.h"

class Game;
class Camera;
class Weapon;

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
    float health;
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
    using EntityList = std::unordered_map<std::string, Entity>;

    public:
        Entity() = default;
        Entity(const Game& game, int templateid, Vector spawnPos);

        int type;
        std::string group;

        SDL_FRect prect; /* Physics position */
        SDL_FRect drect; /* Rendering position */
        bool alive = true;
        bool ordered = false;
        int map;

        void updateEntity(const Camera& camera, float delta);
        void setDisplacement(Vector offset, const EntityList& allEntities);
        void setVelocity(Vector velocity);
        void applyVelocity(float acceleration, float delta, const EntityList& allEntities);
        void updateRenderPosition(const Camera& camera);
        void updateSprite();
        void inflictDamage(float amount);
        void inflictEffect(Effect effect);
        Entity* getClosestTarget(const std::vector<Entity*>& order, std::string group);
        Vector getChaseVectorTo(SDL_FRect target) const;
        SDL_Texture* getSprite() const;
        Hitbox getHitbox() const;
        float getSpeed() const;
        float getRange() const;
        float getDir() const;
        bool canHit() const;
        Weapon* getWeapon() const;
        void setWeapon(Weapon* weapon);
        void useWeapon(const Game& game) const;
        void updateWeapon(SDL_Renderer *renderer, const Game& game, const Camera& camera) const;
    
    private:
        std::vector<SDL_Texture*> textures;
        float speed;
        float range;
        float searchAngle;
        float maxHitCooldown;

        int texture = 0;
        Vector displacement = { 0, 0 };
        Vector velocity = { 0, 0 };
        Hitbox hitbox;
        float dir;
        std::vector<Entity*> inRange;
        std::vector<Effect> effects;
        float health;
        float hitCooldown;
        Weapon *weapon = nullptr;
};
