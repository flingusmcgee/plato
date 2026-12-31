#include "Weapon.h"
#include "Game.h"
#include "Camera.h"
#include "Entity.h"
#include "Asset.h"

Weapon::Weapon(SDL_Renderer *renderer, const std::unordered_map<std::string, Effect>& effects, WeaponTemplate base) {
    textures = Asset::loadTexturesFrom(renderer, base.texturePaths);
    rect = base.rect;
    points = base.points;
    damage = base.damage;
    pierce = base.pierce;
    knockback = base.knockback;
    if (effects.contains(base.effect)) {
        effect = effects.at(base.effect);
    }
    travelSpeed = base.travelSpeed;
}

void Weapon::startSwing(const Game& game, float dir) {
    if (!swinging) {
        swinging = true;
        reftick = game.ticks;
        baseDir = dir - SDL_PI_F / 2;
    }
}

void Weapon::doSwing(SDL_Renderer *renderer, const Game& game, const Camera& camera, SDL_FRect prect) {
    anchor = { prect.x, prect.y - prect.h / 2 };
    progress = game.getProgress(reftick, 2, game.ANIMATIONSPEED * travelSpeed);
    if (progress == 1) {
        swinging = false;
    }
    dir = progress * SDL_PI_F + baseDir;
    hitpoints.clear();
    for (Vector point : points) {
        float x = point.x * SDL_cosf(dir) - point.y * SDL_sinf(dir) + anchor.x;
        float y = point.x * SDL_sinf(dir) + point.y * SDL_cosf(dir) + anchor.y;
        hitpoints.push_back({ x, y });
    }
    if (!textures.empty()) {
        Vector textureAnchor = { 0, rect.h / 2 };
        SDL_FRect textureRect = camera.offsetToCamera(translate(rect, anchor - textureAnchor));
        SDL_RenderTextureRotated(renderer, textures[0], NULL, &textureRect, dir * 180 / SDL_PI_F, &textureAnchor, SDL_FLIP_NONE);
    }
    tryDamage(game.entityOrder);
}

void Weapon::tryDamage(const std::vector<Entity*>& order) {
    for (Entity *entity : order) {
        if (entity->group != "enemy") {
            continue;
        }
        if (!entity->canHit()) {
            continue;
        }
        for (Vector hitpoint : hitpoints) {
            if (isContained(hitpoint, entity->getHitbox())) {
                if (entity->canHit()) {
                    Vector targetVector = { entity->prect.x - anchor.x, entity->prect.y - anchor.y };
                    entity->inflictDamage(damage);
                    entity->setVelocity(normalize(targetVector) * knockback);
                    if (!effect.name.empty()) {
                        entity->inflictEffect(effect);
                    }
                }
                break;
            }
        }
    }
}

bool Weapon::isSwinging() const {
    return swinging;
}

std::vector<Vector> Weapon::getHitPoints() const {
    return hitpoints;
}

void Weapon::free() {
    for (SDL_Texture *texture : textures) {
        SDL_DestroyTexture(texture);
    }
}
