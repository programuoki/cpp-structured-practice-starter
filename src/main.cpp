// main.cpp - the game starts here.
//
// For now it opens a window and writes a name in it until you close it. In
// M1 the game moves into its own modules: game.h/game.cpp (the rules, plain
// C++, no raylib) and render.h/render.cpp (the drawing).
#include "raylib.h"

int main() {
    ChangeDirectory(GAME_DIR); // the project folder: levels/ will be there (M4)
    InitWindow(800, 600, "My game");
    SetTargetFPS(60);
    while (!WindowShouldClose()) { // Esc or the window's X
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("My game", 40, 40, 40, DARKGRAY);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
