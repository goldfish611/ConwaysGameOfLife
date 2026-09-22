#include "raylib.h"

int main() {
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "raylib C++ Test");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);
        DrawText("Congrats! raylib is working!", 190, 200, 20, PINK);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}