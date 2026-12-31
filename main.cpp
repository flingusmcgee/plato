#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include <SDL3/SDL_main.h>
#include "src/Asset.h"
#include "src/Audio.h"
#include "src/Camera.h"
#include "src/Entity.h"
#include "src/Game.h"
#include "src/Input.h"
#include "src/Interface.h"
#include "src/Reader.h"
#include "src/Render.h"
#include "src/Utility.h"
#include "src/Weapon.h"

static SDL_Window   *window   = nullptr;
static SDL_Renderer *renderer = nullptr;
static Game game;
static Audio audio;
static Input input;
static Interface interface;
static Entity *player = nullptr;

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]) {
    SDL_SetAppMetadata("plato game", "0.0", "com.plato.elmegacorp");

    game.setPathBase();

    /* Initialize with external data */
    if (!Reader::readGameData(game)) {
        SDL_Log("Couldn't load game data: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    if (!Reader::readMapData(game, 0)) {
        SDL_Log("Couldn't load map data: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMEPAD)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!MIX_Init()) {
        SDL_Log("Couldn't initialize SDL_mixer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!TTF_Init()) {
        SDL_Log("Couldn't initialize SDL_ttf: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_SetHint(SDL_HINT_RENDER_DRIVER, "OPENGL, VULKAN");

    if (!SDL_CreateWindowAndRenderer("Plato", game.SCREENWIDTH, game.SCREENHEIGHT, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_SetRenderLogicalPresentation(renderer, game.SCREENWIDTH, game.SCREENHEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX);

    /* Load assets into SDL_Texture lists */
    if (!isEmpty(game.ENTITYTEMPLATES, "Empty ENTITYTEMPLATES")) {
        for (auto& entity : game.ENTITYTEMPLATES) {
            if (entity.type > 0) {
                entity.textures = Asset::loadTexturesFrom(renderer, entity.texturePaths);
            }
        }
    }

    if (!isEmpty(game.TILEPATHS, "Empty TILEPATHS")) {
        game.mapTileList = Asset::loadTexturesFrom(renderer, game.TILEPATHS);
    }

    if (!isEmpty(game.ICONPATHS, "Empty ICONPATHS")) {
        game.iconList = Asset::loadTexturesFrom(renderer, game.ICONPATHS);
    }

    if (!isEmpty(game.MUSICPATHS, "Empty MUSICPATHS")) {
        audio.createMixer();
        audio.audioList = audio.loadAudiosFrom(game.MUSICPATHS);
        audio.trackList.push_back(audio.createTrack());
        audio.addAudio(audio.trackList[0], audio.getBGAudio());
        audio.playTrack(audio.trackList[0]);
    }

    if (!isEmpty(game.FONTPATH, "Empty FONTPATH")) {
        interface.setFont(Asset::loadFont(game.FONTPATH, game.FONTSIZE));
    }

    input.initKeyboard();

    SDL_Log("Initialization complete");

    return SDL_APP_CONTINUE;
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;
    }

    if (event->type == SDL_EVENT_KEY_DOWN) {
        if (event->key.key == SDLK_ESCAPE) {
            return SDL_APP_SUCCESS;
        }
    }

    if (event->type == SDL_EVENT_GAMEPAD_ADDED) {
        SDL_Log("Gamepad inserted: %u", event->gdevice.which);
        input.initGamepad(SDL_OpenGamepad(event->gdevice.which));
    }

    if (event->type == SDL_EVENT_GAMEPAD_REMOVED) {
        SDL_Log("Gamepad disconnected");
        input.clearGamepad();
    }

    return SDL_APP_CONTINUE;
}

/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void *appstate) {
    game.ticks = SDL_GetTicksNS();
    static Uint64 lastframe;
    game.delta = (float) (game.ticks - lastframe) / NSCOEFFICIENT;
    lastframe = game.ticks;

    SDL_SetRenderDrawColor(renderer, 249, 245, 236, SDL_ALPHA_OPAQUE);
    SDL_RenderClear(renderer);  

    /* Define the player and the camera */
    const Vector playerSpawn = { game.SCREENWIDTH / 2, game.SCREENHEIGHT / 2 };
    static Entity playerEntity(game, game.NPCIDS["TIMMY"], playerSpawn);
    player = &playerEntity;
    static Camera cam;
    cam.updateCamera(game, player->prect);
    
    if (game.map == 0 && player->prect.x > game.TILEWIDTH * game.MAPWIDTH) {
        game.setMap(1);
    }
    else if (game.map == 1 && player->prect.x < game.MAPOFFSET.x) {
        game.setMap(0);
    }
    player->map = game.map;

    /* Render the map tiles and initialize map-bound entities */
    int maptime = SDL_GetTicksNS();
    int renderedTiles = Render::renderMap(renderer, game, cam);
    maptime = SDL_GetTicksNS() - maptime;

    /* Process all entity characters */
    int entitytime = SDL_GetTicksNS();
    for (auto& [id, entity] : game.existingEntities) {
        if (game.isOnMap(entity) && entity.alive) {
            if (entity.group == "enemy") {
                entity.setDisplacement(entity.getChaseVectorTo(player->prect) * entity.getSpeed() * game.delta, game.existingEntities);
                entity.applyVelocity(game.FRICTION, game.delta, game.existingEntities);
                entity.updateEntity(cam, game.delta);
            }
            entity.updateRenderPosition(cam);
            if (game.isInView(entity.drect)) {
                game.orderEntity(&entity);
            }
            else {
                entity.ordered = false;
            }
        }
        else {
            entity.ordered = false;
        }
    }
    entitytime = SDL_GetTicksNS() - entitytime;

    /* Process the player */
    int playertime = SDL_GetTicksNS();
    static Weapon knife(renderer, game.EFFECTS, Reader::readWeaponData(game, "FLOSS"));
    player->setWeapon(&knife);
    if (!game.interacting) {
        player->setDisplacement(input.getMoveControls() * player->getSpeed() * game.delta, game.existingEntities);
        if (input.isKeyDown(SDL_SCANCODE_SPACE, false)) {
            player->useWeapon(game);
        }
    }
    player->updateSprite();
    player->updateEntity(cam, game.delta);
    player->updateWeapon(renderer, game, cam);
    game.orderEntity(player);
    Entity* closest = player->getClosestTarget(game.entityOrder, "npc");
    playertime = SDL_GetTicksNS() - playertime;

    /* Render the entities */
    int rendertime = SDL_GetTicksNS();
    for (auto it = game.entityOrder.begin(); it != game.entityOrder.end(); ) {
        if ((*it)->ordered) {
            SDL_RenderTexture(renderer, (*it)->getSprite(), NULL, &(*it)->drect);
            ++it;
        }
        else {
            it = game.entityOrder.erase(it);
        }
    }
    rendertime = SDL_GetTicksNS() - rendertime;

    /* Interactivity and narration */
    int dialoguetime = SDL_GetTicksNS();
    const float TEXTBOXHEIGHT = 120.0f;
    const float TEXTBOXMARGIN = 10.0f;
    if (closest) {
        if (!game.DIALOGUE[closest->type].empty()) {
            game.highlight(renderer, closest->drect);
            if (input.isKeyDown(SDL_SCANCODE_Z, false) || input.isButtonDown(SDL_GAMEPAD_BUTTON_SOUTH, false)) {
                interface.updateTextBox(renderer, game, closest, game.SCREENWIDTH - TEXTBOXMARGIN * 3);
            }
            if (game.interacting) {
                interface.renderTextBox(renderer, game, TEXTBOXHEIGHT, TEXTBOXMARGIN);
            }
        }
    }
    dialoguetime = SDL_GetTicksNS() - dialoguetime;

    /* Line so it's canon */
    SDL_SetRenderDrawColor(renderer, 0, 0, 255, SDL_ALPHA_OPAQUE);
    SDL_RenderLine(renderer, 0, 0, game.SCREENWIDTH, game.SCREENHEIGHT);

    /* Show boxes */
    int debugtime = SDL_GetTicksNS();
    if (game.SHOWBOXES) {
        Render::renderCircle(renderer, cam.offsetToCamera(player->prect).x, cam.offsetToCamera(player->prect).y, player->getRange());
        for (Entity* entity : game.entityOrder) {
            Render::renderBigPoint(renderer, cam.offsetToCamera(entity->prect).x, cam.offsetToCamera(entity->prect).y, 6);
            SDL_FRect hitbox = cam.offsetToCamera(entity->getHitbox());
            if (entity->getHitbox().layer == 1) {
                SDL_SetRenderDrawColor(renderer, 0, 255, 255, SDL_ALPHA_OPAQUE);
            }
            if (entity->getHitbox().layer == 2) {
                SDL_SetRenderDrawColor(renderer, 255, 0, 255, SDL_ALPHA_OPAQUE);
            }
            if (entity->getHitbox().layer == 3) {
                SDL_SetRenderDrawColor(renderer, 255, 255, 0, SDL_ALPHA_OPAQUE);
            }
            SDL_RenderRect(renderer, &hitbox);
            SDL_SetRenderDrawColor(renderer, 0, 0, 255, SDL_ALPHA_OPAQUE);
        }

        if (player->getWeapon()->isSwinging()) {
            for (Vector hitpoint : player->getWeapon()->getHitPoints()) {
                Render::renderBigPoint(renderer, hitpoint.x + cam.origin.x, hitpoint.y + cam.origin.y, 6);
            }
        }
    }

    /* Debug text */
    SDL_RenderDebugTextFormat(renderer, 10, 10, "fps: %.1f", (game.delta) ? 1.0f / game.delta : 0);
    SDL_RenderDebugTextFormat(renderer, 10, 20, "x: %.1f", player->prect.x);
    SDL_RenderDebugTextFormat(renderer, 10, 30, "y: %.1f", player->prect.y);
    SDL_RenderDebugTextFormat(renderer, 10, 40, "facing: %.1f", player->getDir() * 180 / SDL_PI_F);
    SDL_RenderDebugTextFormat(renderer, 10, 50, "cam x: %.1f", cam.origin.x);
    SDL_RenderDebugTextFormat(renderer, 10, 60, "cam y: %.1f", cam.origin.y);
    SDL_RenderDebugTextFormat(renderer, 10, 70, "rendered tiles / entities: %d / %zu", renderedTiles, game.entityOrder.size());
    SDL_RenderDebugTextFormat(renderer, 10, 80, "total entities: %zu", game.existingEntities.size() + 1);
    SDL_RenderDebugTextFormat(renderer, 10, 90, "input: %s", input.getGamepad() ? SDL_GetGamepadName(input.getGamepad()) : "keyboard");

    for (int i = 0; i < game.entityOrder.size(); ++i) {
        SDL_RenderDebugTextFormat(renderer, 10, game.SCREENHEIGHT - (game.entityOrder.size() - i) * 10, "%s %.1f %.1f",
            game.NPCSET.at(game.entityOrder[i]->type).c_str(),
            game.entityOrder[i]->prect.x, game.entityOrder[i]->prect.y
        );
    }
    debugtime = SDL_GetTicksNS() - debugtime;

    if (input.isKeyDown(SDL_SCANCODE_TAB, true)) {
        SDL_RenderDebugTextFormat(renderer, 10, 110, "maptime: %d", maptime);
        SDL_RenderDebugTextFormat(renderer, 10, 120, "entitytime: %d", entitytime);
        SDL_RenderDebugTextFormat(renderer, 10, 130, "playertime: %d", playertime);
        SDL_RenderDebugTextFormat(renderer, 10, 140, "rendertime: %d", rendertime);
        SDL_RenderDebugTextFormat(renderer, 10, 150, "dialoguetime: %d", dialoguetime);
        SDL_RenderDebugTextFormat(renderer, 10, 160, "debugtime: %d", debugtime);
    }

    /* Show time! */
    SDL_RenderPresent(renderer);

    return SDL_APP_CONTINUE;
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void *appstate, SDL_AppResult result) {
    player->getWeapon()->free();
    game.quit();
    audio.quit();
    input.clearGamepad();
    interface.quit();
    MIX_Quit();
    TTF_Quit();

    SDL_Log("\nGoodbye!");
    
    /* SDL will clean up the window/renderer for us. */
}
