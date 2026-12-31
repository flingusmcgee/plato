#pragma once
#include "Utility.h"
#include "Entity.h"

class Game;
class Camera;
class Entity;
struct Effect;

struct WeaponTemplate {
    std::string name;
    std::vector<std::string> texturePaths;
    SDL_FRect rect;
    std::vector<Vector> points;
    float damage;
    int pierce;
    float knockback;
    std::string effect;
    float travelSpeed;
};

class Weapon {
    public:
        Weapon(SDL_Renderer *renderer, const std::unordered_map<std::string, Effect>& effects, WeaponTemplate base);

        void startSwing(const Game& game, float dir);
        void doSwing(SDL_Renderer *renderer, const Game& game, const Camera& camera, SDL_FRect prect);
        bool isSwinging() const;
        std::vector<Vector> getHitPoints() const;
        void free();
    
    private:
        std::string name;
        std::vector<SDL_Texture*> textures;
        SDL_FRect rect;
        std::vector<Vector> points;
        float damage;
        int pierce;
        float knockback;
        Effect effect = { };
        float travelSpeed = 0.2f;

        Vector anchor;
        std::vector<Vector> hitpoints;
        bool swinging;
        float reftick;
        float progress;
        float baseDir;
        float dir;

        void tryDamage(const std::vector<Entity*>& order);
};
