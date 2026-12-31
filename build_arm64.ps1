clang++ -std=c++23 main.cpp `
    src/Asset.cpp src/Audio.cpp src/Camera.cpp src/Entity.cpp src/Game.cpp src/Input.cpp src/Interface.cpp src/Reader.cpp src/Render.cpp src/Utility.cpp src/Weapon.cpp dist/jsoncpp.cpp `
    -o "builds\arm64\PLATO.exe" `
    -I "C:\Program Files\SDL3\aarch64-w64-mingw32\include" `
    -I "C:\Program Files\SDL3_image\aarch64-w64-mingw32\include" `
    -I "C:\Program Files\SDL3_mixer\aarch64-w64-mingw32\include" `
    -I "C:\Program Files\SDL3_ttf\aarch64-w64-mingw32\include" `
    -I "C:\Program Files\jsoncpp\include" `
    -Idist `
    -L "C:\Program Files\SDL3\aarch64-w64-mingw32\lib" `
    -L "C:\Program Files\SDL3_image\aarch64-w64-mingw32\lib" `
    -L "C:\Program Files\SDL3_mixer\aarch64-w64-mingw32\lib" `
    -L "C:\Program Files\SDL3_ttf\aarch64-w64-mingw32\lib" `
    -lSDL3 -lSDL3_image -lSDL3_mixer -lSDL3_ttf
