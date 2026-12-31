#pragma once
#include "Utility.h"

class Game;
class Entity;

struct Text {
    std::vector<SDL_Texture*> textures;
    std::vector<std::string> data;
    std::vector<float> w;
    float h;
    Uint64 reftick;
};

class Interface {
    public:
        void updateTextBox(SDL_Renderer *renderer, Game& game, Entity *entity, int maxWidth);
        void renderTextBox(SDL_Renderer *renderer, const Game& game, float height, float margin);
        void clearText();
        void setFont(TTF_Font* font);
        TTF_Font* getFont();
        void quit();
    
    private:
        TTF_Font *font;
        Text text;
        int line;
        int page;
        float progress;
};
