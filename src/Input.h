#pragma once
#include "Utility.h"

class Game;

class Input {
    public:
        void initKeyboard();
        void initGamepad(SDL_Gamepad *gamepadIn);
        bool isKeyDown(SDL_Scancode key, bool hold);
        bool isButtonDown(SDL_GamepadButton buttonIn, bool hold);
        Vector getMoveControls(const Game& game);
        SDL_Gamepad* getGamepad();
        void clearGamepad();
    
    private:
        SDL_Gamepad *gamepad;
        const bool *code;
        std::vector<bool> keyJustDown;
        std::vector<bool> buttonJustDown;

        short lx;
        short ly;
        short rx;
        short ry;

        void updateJoysticks();
};