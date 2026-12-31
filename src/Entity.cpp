#include "Entity.h"
#include "Game.h"
#include "Camera.h"
#include "Weapon.h"

Entity::Entity(const Game& game, int templateid, Vector spawnPos) {
    EntityTemplate base = game.ENTITYTEMPLATES[templateid];
    type     = base.type;
    group    = base.group;
    textures = base.textures;
    range    = base.range;
    searchAngle = base.searchAngle;
    maxHitCooldown = game.HITCOOLDOWN;

    prect    = base.rect;
    hitbox   = base.hitbox;
    health   = base.health;
    speed    = base.speed;

    prect = translate(prect, spawnPos);
    map = game.map;
}

/* Displaces the entity */
void Entity::updateEntity(const Camera& camera, float delta) {
    prect = translate(prect, displacement);
    hitbox.x = prect.x - hitbox.w / 2;
    hitbox.y = prect.y - hitbox.h;
    displacement = { 0, 0 };
    updateRenderPosition(camera);

    if (hitCooldown > 0) {
        hitCooldown -= delta;
    }
}

/* Tests an offset against collisions and applies it to displacement. Note this method does not move the entity */
void Entity::setDisplacement(Vector offset, const EntityList& allEntities) {
    if (offset.x != 0 || offset.y != 0) {
        Hitbox testHitbox = hitbox;
        displacement = displacement + offset;
        
        testHitbox.x += displacement.x;
        for (auto& [_, entity] : allEntities) {
            if (!entity.alive) {
                continue;
            }
            if (this == &entity) {
                continue;
            }
            if (map != entity.map) {
                continue;
            }
            if (entity.hitbox.layer <= testHitbox.layer) {
                if (isColliding(testHitbox, entity.hitbox)) {
                    displacement.x -= offset.x;
                    testHitbox.x = hitbox.x;
                    break;
                }
            }
        }
        testHitbox.y += displacement.y;
        for (auto& [_, entity] : allEntities) {
            if (!entity.alive) {
                continue;
            }
            if (this == &entity) {
                continue;
            }
            if (map != entity.map) {
                continue;
            }
            if (entity.hitbox.layer <= testHitbox.layer) {
                if (isColliding(testHitbox, entity.hitbox)) {
                    displacement.y -= offset.y;
                    testHitbox.y = hitbox.y;
                    break;
                }
            }
        }
        
        dir = SDL_atan2f(offset.y, offset.x);
    }
}

void Entity::setVelocity(Vector velocity) {
    this->velocity = velocity;
}

/* Sets displacement using velocity that can change over time. Entities will come to a stop instead of accelerating backwards */
void Entity::applyVelocity(float acceleration, float delta, const EntityList& allEntities) {
    if (velocity.x != 0 || velocity.y != 0) {
        setDisplacement(velocity * delta, allEntities);
        velocity = velocity * SDL_max(1 + acceleration * delta / getDistance(velocity), 0);
    }
}

void Entity::updateRenderPosition(const Camera& camera) {
    drect = camera.offsetToCamera(getRenderAnchor(prect));
}

void Entity::updateSprite() {
    if (dir == 0) {
        texture = 1; /* East */
    }
    else if (dir == SDL_PI_F) {
        texture = 3; /* West */
    }
    else if (dir > 0) {
        texture = 2; /* South */
    }
    else {
        texture = 0; /* North */
    }
}

void Entity::inflictDamage(float amount) {
    health -= amount;
    if (health <= 0) {
        alive = false;
    }
    hitCooldown = maxHitCooldown;
}

void Entity::inflictEffect(Effect effect) {
    effects.push_back(effect);
}

/* Finds the entities within a circle around an entity and returns the closest. Can be configured to search only in a group. Requires a y-ordered list */
Entity* Entity::getClosestTarget(const std::vector<Entity*>& order, std::string group) {
    Entity* closest = nullptr;
    float closestDist;

    inRange = { };

    for (Entity* entity : order) {
        if (prect.y - entity->prect.y > range) {
            continue;
        }
        if (prect.y - entity->prect.y < -range) {
            break;
        }
        if (entity->group != group && !group.empty()) {
            continue;
        }
        if (entity == this) {
            continue;
        }
        Vector targetVector = { entity->prect.x - prect.x, entity->prect.y - prect.y };
        float distToTarget = getDistance(targetVector);
        float dirToTarget = getDirection(targetVector);
        if (distToTarget <= range) {
            inRange.push_back(entity);
            float dirDifference = abs(dirToTarget - dir);
            if (SDL_min(dirDifference, 2 * SDL_PI_F - dirDifference) < searchAngle && (!closest || distToTarget < closestDist)) {
                closest = entity;
                closestDist = distToTarget;
            }
        }
    }

    return closest;
}

Vector Entity::getChaseVectorTo(SDL_FRect target) const {
    const float APPROACHRANGE = 150.0f;
    Vector targetVector = { target.x - prect.x, target.y - prect.y };
    float speedScale = SDL_min(getDistance(targetVector) / APPROACHRANGE, 1); /* Move further objects faster */
    float angle = getDirection(targetVector);
    if (speedScale < 0.5) {
        speedScale = 0;
    }
    return getVector(angle, speedScale);
}

SDL_Texture* Entity::getSprite() const {
    return textures.at(texture);
}

Hitbox Entity::getHitbox() const {
    return hitbox;
}

float Entity::getSpeed() const {
    return speed;
}

float Entity::getRange() const {
    return range;
}

float Entity::getDir() const {
    return dir;
}

bool Entity::canHit() const {
    return hitCooldown <= 0;
}

Weapon* Entity::getWeapon() const {
    return weapon;
}

void Entity::setWeapon(Weapon* weapon) {
    this->weapon = weapon;
}

void Entity::useWeapon(const Game& game) const {
    weapon->startSwing(game, dir);
}

void Entity::updateWeapon(SDL_Renderer *renderer, const Game& game, const Camera& camera) const {
    if (weapon->isSwinging()) {
        weapon->doSwing(renderer, game, camera, prect);
    }
}
