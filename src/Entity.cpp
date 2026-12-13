#include "Entity.h"
#include "Game.h"
#include "Camera.h"

Entity::Entity(const Game& game, int templateid, Vector spawnpos) {
    EntityTemplate base = game.ENTITYTEMPLATES[templateid];
    type     = base.type;
    group    = base.group;
    textures = base.textures;
    prect    = base.rect;
    hitbox   = base.hitbox;
    speed    = base.speed;
    range    = base.range;
    searchAngle = base.searchAngle;

    prect = translate(prect, spawnpos);
    map = game.map;
}

/* Displaces the entity */
void Entity::updateEntity(const Camera& camera) {
    prect = translate(prect, displacement);
    hitbox.x = prect.x - hitbox.w / 2;
    hitbox.y = prect.y - hitbox.h;
    displacement = { 0, 0 };
    updateRenderPosition(camera);
}

/* Tests an offset against collisions and applies it to displacement */
void Entity::applyDisplacement(Vector offset, const std::unordered_map<std::string, Entity>& allEntities) {
    if (offset.x != 0 || offset.y != 0) {
        Hitbox originalHitbox = hitbox;
        displacement = displacement + offset;
        
        hitbox.x = prect.x - hitbox.w / 2 + displacement.x;
        for (auto& [_, entity] : allEntities) {
            if (this == &entity) {
                continue;
            }
            if (map != entity.map) {
                continue;
            }
            if (entity.hitbox.layer <= hitbox.layer) {
                if (isColliding(entity.hitbox)) {
                    displacement.x -= offset.x;
                    hitbox.x = originalHitbox.x;
                    break;
                }
            }
        }
        hitbox.y = prect.y - hitbox.h + displacement.y;
        for (auto& [_, entity] : allEntities) {
            if (this == &entity) {
                continue;
            }
            if (map != entity.map) {
                continue;
            }
            if (entity.hitbox.layer <= hitbox.layer) {
                if (isColliding(entity.hitbox)) {
                    displacement.y -= offset.y;
                    hitbox.y = originalHitbox.y;
                    break;
                }
            }
        }
        
        dir = SDL_atan2f(offset.y, offset.x);
        hitbox = originalHitbox;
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

/* Finds the entities within a circle around an entity and returns the closest. Can be configured to search only in a group */
Entity* Entity::getClosestTarget(const std::vector<Entity*> order, std::string group) {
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
        float distToTarget = getDistanceTo(entity->prect);
        float dirToTarget = getDirectionTo(entity->prect);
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

float Entity::getDistanceTo(SDL_FRect target) const {
    const float xdist = prect.x - target.x;
    const float ydist = prect.y - target.y;
    return SDL_sqrtf(xdist * xdist + ydist * ydist);
}

float Entity::getDirectionTo(SDL_FRect target) const {
    return SDL_atan2f(target.y - prect.y, target.x - prect.x);
}

Vector Entity::getChaseVectorTo(Entity target) const {
    const float APPROACHRANGE = 150.0f;
    float speedScale = SDL_min(getDistanceTo(target.prect) / APPROACHRANGE, 1); /* Move further objects faster */
    float angle = getDirectionTo(target.prect);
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

float Entity::getRange() const {
    return range;
}

float Entity::getDir() const {
    return dir;
}

bool Entity::isColliding(SDL_FRect target) const {
    const float SELFTOP = hitbox.y;
    const float SELFBOTTOM = hitbox.y + hitbox.h;
    const float SELFLEFT = hitbox.x;
    const float SELFRIGHT = hitbox.x + hitbox.w;
    const float TARGETTOP = target.y;
    const float TARGETBOTTOM = target.y + target.h;
    const float TARGETLEFT = target.x;
    const float TARGETRIGHT = target.x + target.w;

    return SELFTOP < TARGETBOTTOM && SELFBOTTOM > TARGETTOP && SELFRIGHT > TARGETLEFT && SELFLEFT < TARGETRIGHT;
}
