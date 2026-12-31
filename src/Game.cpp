#include "Game.h"
#include "Entity.h"
#include "Reader.h"

void Game::setPathBase() {
    PATHBASE = SDL_GetBasePath();
    if (!PATHBASE.empty()) {
        size_t idx = PATHBASE.find_last_of("\\/");
        for (int i = 0; i < 2; ++i) {
            PATHBASE = PATHBASE.substr(0, idx);
            idx = PATHBASE.find_last_of("\\/");
        }
        PATHBASE = PATHBASE.substr(0, idx + 1);
    }
}

/* Replaces the current map */
void Game::setMap(int map) {
    if (!Reader::readMapData(*this, map)) {
        SDL_Log("Couldn't load map data: %s", SDL_GetError());
        return;
    }
    this->map = map;
}

/* Adds entities to a y-ordered list for physics and rendering. Returns the index of the added entity */
int Game::orderEntity(Entity *entity) {
    if (entity->ordered) {
        auto it = std::find(entityOrder.begin(), entityOrder.end(), entity);
        if (it != entityOrder.end()) {
            entityOrder.erase(it);
        }
    }

    int idx = 0;
    if (entityOrder.empty()) {
        entityOrder.push_back(entity);
    }
    else {
        for (auto it = entityOrder.begin(); it != entityOrder.end(); ++it) {
            if (entity->prect.y <= (*it)->prect.y) {
                entityOrder.insert(it, entity);
                break;
            }
            ++idx;
        }
        if (entity->prect.y > entityOrder.back()->prect.y) {
            entityOrder.push_back(entity);
        }
    }

    entity->ordered = true;
    return idx;
}

/* Accepts the render rectangle `drect` of the target */
bool Game::isInView(SDL_FRect drect) const {
    return drect.x > -drect.w &&
        drect.x < SCREENWIDTH &&
        drect.y > -drect.h &&
        drect.y < SCREENHEIGHT;
}

bool Game::isOnMap(const Entity& entity) const {
    return entity.map == map;
}

void Game::highlight(SDL_Renderer *renderer, SDL_FRect drect) const {
    const float DISTANCE = 10;
    SDL_FRect highlighter = drect;
    highlighter.y += SDL_sinf((float) ticks / NSCOEFFICIENT * ANIMATIONSPEED) * DISTANCE;
    SDL_RenderTexture(renderer, iconList[0], NULL, &highlighter);
}

/* Returns a percentage used for animations over time */
float Game::getProgress(float reftick, float exponent, float multiplier) const {
    return SDL_min(SDL_powf((float) (ticks - reftick) / NSCOEFFICIENT, exponent) * multiplier, 1);
}

void Game::quit() {
    for (auto& entity : ENTITYTEMPLATES) {
        for (SDL_Texture *texture : entity.textures) {
            SDL_DestroyTexture(texture);
        }
    }
    for (SDL_Texture *mapTile : mapTileList) {
        SDL_DestroyTexture(mapTile);
    }
    for (SDL_Texture *icon : iconList) {
        SDL_DestroyTexture(icon);
    }
}
