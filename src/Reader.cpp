#include "Reader.h"
#include "Game.h"
#include "Entity.h"
#include <json/json.h>
#include <iostream>
#include <fstream>

#if defined(__x86_64__) || defined(_M_X64)
    #define architecture "x86_64"
#elif defined(__aarch64__) || defined(_M_ARM64)
    #define architecture "ARM64"
#else
    #define architecture "UNKNOWN"
#endif

void Reader::setPathBase() {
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

/* Access external memory and confirm initialization */
bool Reader::readGameData(Game& game) const {
    std::printf(">> ARCHITECTURE: %s\n\n", architecture);
    std::printf(">> LOADING\n");

    std::ifstream file(PATHBASE + "data/data.json", std::ifstream::binary);
    if (!file.is_open()) {
        SDL_SetError("\"data.json\" could not be opened.");
        return false;
    }
    Json::Value data;
    file >> data;

    /* Paths */
    for (Json::Value string : data["map"]["texture"]) {
        game.TILEPATHS.push_back(PATHBASE + string.asString());
    }
    for (Json::Value string : data["game"]["icons"]) {
        game.ICONPATHS.push_back(PATHBASE + string.asString());
    }
    /* Screen */
    game.SCREENWIDTH = data["game"]["screenwidth"].asFloat();
    game.SCREENHEIGHT = data["game"]["screenheight"].asFloat();
    game.FONTPATH = PATHBASE + data["game"]["font"]["path"].asString();
    game.FONTSIZE = data["game"]["font"]["size"].asFloat();
    game.FONTSPEED = data["game"]["font"]["speed"].asFloat();
    game.ANIMATIONSPEED = data["game"]["animation"]["speed"].asFloat();
    game.SHOWBOXES = data["game"]["showboxes"].asBool();
    /* Map */
    game.MAXENTITIES = data["map"]["maxentities"].asInt();
    game.TILEWIDTH = data["map"]["tilewidth"].asInt();
    game.TILEHEIGHT = data["map"]["tileheight"].asInt();

    for (int i = 0; i < data["mapids"].size(); ++i) {
        game.MAPSET.push_back(data["mapids"][i].asString());
    }

    /* Obtain tileset identifiers */
    for (int i = 0; i < data["map"]["tileids"].size(); ++i) {
        game.TILESET.push_back(data["map"]["tileids"][i].asString());
        game.TILEIDS[data["map"]["tileids"][i].asString()] = i;
    }

    /* Obtain entity identifiers */
    for (int i = 0; i < data["entityids"].size(); ++i) {
        game.NPCSET.push_back(data["entityids"][i].asString());
        game.NPCIDS[data["entityids"][i].asString()] = i;
    }

    /* Capture dialogue */
    file.close();
    file.open(PATHBASE + "data/dialogue.json", std::ifstream::binary);
    if (!file.is_open()) {
        SDL_SetError("\"dialogue.json\" could not be opened.");
        return false;
    }
    file >> data;

    std::vector<std::string> lines = { };
    for (auto entityid : game.NPCSET) {
        for (auto line : data[entityid]) {
            lines.push_back(line.asString());
        }
        game.DIALOGUE.push_back(lines);
        lines = { };
    }

    /* Convert entity data into templates */
    file.close();
    file.open(PATHBASE + "data/entity.json", std::ifstream::binary);
    if (!file.is_open()) {
        SDL_SetError("\"entity.json\" could not be opened.");
        return false;
    }
    file >> data;

    for (auto entityid : game.NPCSET) {
        EntityTemplate entityTemplate;
        int type = game.NPCIDS[entityid];
        entityTemplate.type = type;
        if (type > 0) {
            Json::Value entity = data[entityid];
            entityTemplate.group = entity["group"].asString();
            for (auto path : entity["texture"]["paths"]) {
                entityTemplate.texturePaths.push_back(PATHBASE + path.asString());
            }
            entityTemplate.rect = { 0, 0, entity["texture"]["width"].asFloat(), entity["texture"]["height"].asFloat() };
            entityTemplate.hitbox = { 0, 0, entity["hitbox"]["width"].asFloat(), entity["hitbox"]["height"].asFloat(), entity["hitbox"]["layer"].asInt() };
            entityTemplate.speed = entity["speed"].asFloat();
            entityTemplate.range = entity["range"].asFloat();
            entityTemplate.searchAngle = entity["searchangle"].asFloat();
        }
        game.ENTITYTEMPLATES.push_back(entityTemplate);
    }

    file.close();

    std::printf(">> SUCCESS\n");
    std::printf(">> CONFIRM\n\n");

    std::printf(">> TILEPATHS\n");
    for (std::string string : game.TILEPATHS) {
        std::printf("%s\n", (!string.empty()) ? string.c_str() : "[NULL]");
    }
    std::printf(">> ICONPATHS\n");
    for (std::string string : game.ICONPATHS) {
        std::printf("%s\n", (!string.empty()) ? string.c_str() : "[NULL]");
    }

    std::printf("\n>> SCREEN\n");
    std::printf("SCREENWIDTH: %.1f\n", game.SCREENWIDTH);
    std::printf("SCREENHEIGHT: %.1f\n", game.SCREENHEIGHT);
    std::printf("FONTPATH: %s\n", game.FONTPATH.c_str());
    std::printf("FONTSIZE: %.1f\n", game.FONTSIZE);
    std::printf("FONTSPEED: %.1f\n", game.FONTSPEED);
    std::printf("ANIMATIONSPEED: %.1f\n", game.ANIMATIONSPEED);
    std::printf("SHOWBOXES: %s\n", game.SHOWBOXES ? "TRUE" : "FALSE");

    std::printf("\n>> ENTITIES\n");
    for (auto entity : game.ENTITYTEMPLATES) {
        std::printf("%s: %d\n", game.NPCSET[entity.type].c_str(), entity.type);
        if (entity.type > 0) {
            std::printf("  GROUP: %s\n", entity.group.c_str());
            std::printf("  TEXTURES: \n");
            for (auto path : entity.texturePaths) {
                std::printf("    %s\n", path.c_str());
            }
            std::printf("  RECT: %.1f x %.1f\n", entity.rect.w, entity.rect.h);
            std::printf("  HITBOX: %.1f x %.1f\n", entity.hitbox.w, entity.hitbox.h);
            std::printf("  SPEED: %.1f\n", entity.speed);
            if (entity.range) {
                std::printf("  RANGE: %.1f\n", entity.range);
                std::printf("  SEARCHANGLE: %.1f\n", entity.searchAngle);
            }
        }
    }

    std::printf("\n>> MAP\n");
    std::printf("MAXENTITIES: %d\n", game.MAXENTITIES);
    std::printf("TILEWIDTH: %d\n", game.TILEWIDTH);
    std::printf("TILEHEIGHT: %d\n", game.TILEHEIGHT);
    std::printf("AVAILABLE MAPS:\n");
    for (std::string map : game.MAPSET) {
        std::printf("  %s\n", map.c_str());
    }
    std::printf("AVAILABLE TILES:\n");
    for (std::string tile : game.TILESET) {
        std::printf("  %s\n", tile.c_str());
    }
    std::printf("AVAILABLE ENTITIES:\n");
    for (std::string npc : game.NPCSET) {
        std::printf("  %s\n", npc.c_str());
    }

    std::printf("\n>> DIALOGUE\n");
    int dialogueidx = 0;
    for (auto entity : game.DIALOGUE) {
        std::printf("%s: ", game.NPCSET[dialogueidx].c_str());
        for (auto line : entity) {
            std::printf("\"%s\" ", line.c_str());
        }
        std::printf("\n");
        dialogueidx++;
    }

    std::printf("\n>> GAME DATA LOADED\n");
    std::printf("\n\n\n");

    return true;
}

bool Reader::readMapData(Game& game, int map) const {
    std::printf(">> LOADING MAP \"%s\"\n", game.MAPSET[map].c_str());

    std::ifstream file(PATHBASE + "data/world.json", std::ifstream::binary);
    if (!file.is_open()) {
        SDL_SetError("\"world.json\" could not be opened.");
        return false;
    }
    Json::Value data;
    file >> data;

    std::string pathToMap = data[game.MAPSET[map]]["data"].asString();
    game.MAPOFFSET.x = data[game.MAPSET[map]]["xoffset"].asFloat() * game.TILEWIDTH;
    game.MAPOFFSET.y = data[game.MAPSET[map]]["yoffset"].asFloat() * game.TILEHEIGHT;

    file.close();
    file.open(PATHBASE + pathToMap, std::ifstream::binary);
    if (!file.is_open()) {
        SDL_SetError("\"%s\" could not be opened.", pathToMap.c_str());
        return false;
    }
    file >> data;

    game.TILEMAP = { };
    game.NPCMAP  = { };
    game.MUSICPATHS = { };

    game.MAPWIDTH = data["mapwidth"].asInt();
    game.MAPHEIGHT = data["mapheight"].asInt();

    /* Convert identifiers to integers */
    std::vector<int> row = { };
    for (int i = 0; i < game.MAPHEIGHT; ++i) {
        for (int j = 0; j < game.MAPWIDTH; ++j) {
            row.push_back(game.TILEIDS[data["map"][j + i * game.MAPWIDTH].asString()]);
        }
        game.TILEMAP.push_back(row);
        row = { };
    }

    /* Convert identifiers to integers */
    row = { };
    for (int i = 0; i < game.MAPHEIGHT; ++i) {
        for (int j = 0; j < game.MAPWIDTH; ++j) {
            row.push_back(game.NPCIDS[data["npc"][j + i * game.MAPWIDTH].asString()]);
        }
        game.NPCMAP.push_back(row);
        row = { };
    }

    for (Json::Value string : data["music"]) {
        game.MUSICPATHS.push_back(PATHBASE + string.asString());
    }

    file.close();

    std::printf(">> SUCCESS\n");
    std::printf(">> CONFIRM\n\n");

    std::printf(">> MAP\n");
    std::printf("MAPWIDTH: %d\n", game.MAPWIDTH);
    std::printf("MAPHEIGHT: %d\n", game.MAPHEIGHT);

    std::printf("\n>> LAYOUT\n");
    for (auto [k, v] : game.TILEIDS) {
        std::printf("%d: %s\n", v, k.c_str());
    }
    for (std::vector<int> row : game.TILEMAP) {
        for (int num : row) {
            std::printf("%2d ", num);
        }
        std::printf("\n");
    }
    for (auto [k, v] : game.NPCIDS) {
        std::printf("%d: %s\n", v, k.c_str());
    }
    for (std::vector<int> row : game.NPCMAP) {
        for (int num : row) {
            std::printf("%2d ", num);
        }
        std::printf("\n");
    }

    std::printf("\n>> MUSICPATHS\n");
    for (std::string string : game.MUSICPATHS) {
        std::printf("%s\n", (!string.empty()) ? string.c_str() : "[NULL]");
    }

    std::printf("\n>> MAP DATA LOADED\n");

    return true;
}
