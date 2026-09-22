#include "raylib.h"
#include <vector>

int main() {
    const int SCREEN_WIDTH = 800;
    const int SCREEN_HEIGHT = 800;
    const int TILE_SIZE = 80;
    const int GRID_WIDTH = SCREEN_WIDTH/TILE_SIZE;
    const int GRID_HEIGHT = SCREEN_HEIGHT/TILE_SIZE;

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Sim");
    SetTargetFPS(60);
    std::vector<std::vector<bool>> alive(GRID_HEIGHT, std::vector<bool>(GRID_WIDTH, 0));

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);
        for (int row = 0; row < SCREEN_HEIGHT; row += TILE_SIZE) {
            for (int col = 0; col < SCREEN_WIDTH; col += TILE_SIZE) {
                if (alive[row/TILE_SIZE][col/TILE_SIZE]) {
                    DrawRectangle(col, row, TILE_SIZE, TILE_SIZE, WHITE);
                } else {
                    DrawRectangleLines(col, row, TILE_SIZE, TILE_SIZE, WHITE);
                }
            }
        }
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 mousePos = GetMousePosition();
            const int gridX = mousePos.x/TILE_SIZE;
            const int gridY = mousePos.y/TILE_SIZE;
            alive[gridY][gridX].flip();
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}