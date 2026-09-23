#include "raylib.h"
#include <vector>

const double WAIT_SECONDS = 0.1;
const int SIM_HEIGHT = 1000;
const int SETTINGS_HEIGHT = 50;
const int SCREEN_HEIGHT = SETTINGS_HEIGHT + SIM_HEIGHT;
const int SCREEN_WIDTH = 1500;
const int TILE_SIZE = 50;
const int GRID_WIDTH = (SCREEN_WIDTH/TILE_SIZE);
const int GRID_HEIGHT = (SIM_HEIGHT/TILE_SIZE);
std::vector<std::vector<bool>> alive(GRID_HEIGHT, std::vector<bool>(GRID_WIDTH, 0));

bool checkStatus(Vector2 pos) {
    const int SURVIVE_LOWER_BOUND = 2;
    const int SURVIVE_UPPER_BOUND = 3;
    const int BIRTH_LOWER_BOUND = 3;
    const int BIRTH_UPPER_BOUND = 3;
    const int dy[8] = {1, 1, 1, 0, 0, -1, -1, -1};
    const int dx[8] = {-1, 0, 1, -1, 1, -1, 0, 1};
    int aliveNeighbors = 0;
    for (int i = 0; i < 8; i++) {
        int checkY = pos.y + dy[i];
        int checkX = pos.x + dx[i];
        if (checkY < GRID_HEIGHT && checkY >= 0 && checkX < GRID_WIDTH && checkX >= 0 && alive[checkY][checkX]) {
            aliveNeighbors++;
        }
    }
    if (alive[pos.y][pos.x]) return (aliveNeighbors >= SURVIVE_LOWER_BOUND && aliveNeighbors <= SURVIVE_UPPER_BOUND);
    else return (aliveNeighbors >= BIRTH_LOWER_BOUND && aliveNeighbors <= BIRTH_UPPER_BOUND);
}

int main() {
    bool ACTIVE = false;
    const int PAUSE_SIZE = 30;
    const int PAUSE_Y = SIM_HEIGHT + (SETTINGS_HEIGHT - PAUSE_SIZE)/2;
    const int PAUSE_X = PAUSE_Y - SIM_HEIGHT;

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Sim");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);

        if (ACTIVE) {
            DrawRectangle(PAUSE_X, PAUSE_Y, PAUSE_SIZE, PAUSE_SIZE, WHITE);
            std::vector<std::vector<bool>> next(GRID_HEIGHT, std::vector<bool>(GRID_WIDTH, 0));

            for (int row = 0; row < GRID_HEIGHT; row++) {
                for (int col = 0; col < GRID_WIDTH; col++) {
                    next[row][col] = checkStatus(Vector2{col, row});
                }
            }
            alive = next;
            WaitTime(WAIT_SECONDS);
        } else {
            DrawTriangle({PAUSE_X, PAUSE_Y}, {PAUSE_X, PAUSE_Y + PAUSE_SIZE}, {PAUSE_X + PAUSE_SIZE, PAUSE_Y + PAUSE_SIZE/2}, WHITE);
        }

        for (int row = 0; row < SIM_HEIGHT; row += TILE_SIZE) {
            for (int col = 0; col < SCREEN_WIDTH; col += TILE_SIZE) {
                if (alive[(row/TILE_SIZE)][(col/TILE_SIZE)]) {
                    DrawRectangle(col, row, TILE_SIZE, TILE_SIZE, WHITE);
                } else {
                    DrawRectangleLines(col, row, TILE_SIZE, TILE_SIZE, WHITE);
                }
            }
        }

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 mousePos = GetMousePosition();
            const int gridX = (mousePos.x/TILE_SIZE);
            const int gridY = (mousePos.y/TILE_SIZE);
            if (mousePos.y > SIM_HEIGHT) ACTIVE = !ACTIVE;
            else if (!ACTIVE) alive[gridY][gridX].flip();
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}