#pragma once
#include "Utility.h"

struct Text;

namespace Asset {
    SDL_Texture* loadTexture(SDL_Renderer *renderer, std::string filePath);
    std::vector<SDL_Texture*> loadTexturesFrom(SDL_Renderer *renderer, const std::vector<std::string>& pathList);
    TTF_Font* loadFont(std::string fontPath, float fontSize);
    Text loadTextTexture(SDL_Renderer *renderer, TTF_Font* font, std::string text, SDL_Color color, int maxWidth);
};
