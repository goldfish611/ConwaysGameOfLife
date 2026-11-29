#include "raylib.h"
#include "Icons.h"
#include <vector>

const double WAIT_SECONDS = 0.1;
const int TILE_SIZE = 25;
const int GRID_WIDTH = (Icons::SCREEN_WIDTH/TILE_SIZE);
const int GRID_HEIGHT = (Icons::SIM_HEIGHT/TILE_SIZE);
std::vector<std::vector<bool>> alive(GRID_HEIGHT, std::vector<bool>(GRID_WIDTH, 0));
std::vector<std::vector<Vector3>> temperature(GRID_HEIGHT, std::vector<Vector3>(GRID_WIDTH, {250, 0, 250}));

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
    bool DRAW = false;
    bool START = false;

    InitWindow(Icons::SCREEN_WIDTH, Icons::SCREEN_HEIGHT, "Sim");
    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        if (!START) {
            BeginDrawing();
            ClearBackground(BLACK);
            Icons::drawTitle();
            Icons::drawStart();
            START = Icons::isStartPressed();
            EndDrawing();
        } else {
            BeginDrawing();
            ClearBackground(BLACK);
            if (ACTIVE) {
                Icons::drawPause();
                std::vector<std::vector<bool>> next(GRID_HEIGHT, std::vector<bool>(GRID_WIDTH, 0));

                for (int row = 0; row < GRID_HEIGHT; row++) {
                    for (int col = 0; col < GRID_WIDTH; col++) {
                        next[row][col] = checkStatus(Vector2{col, row});
                    }
                }
                alive = next;
                WaitTime(WAIT_SECONDS);
            } else {
                Icons::drawPlay();
            }

            Icons::drawPen(DRAW);

            for (int row = 0; row < Icons::SIM_HEIGHT; row += TILE_SIZE) {
                for (int col = 0; col < Icons::SCREEN_WIDTH; col += TILE_SIZE) {
                    if (alive[(row/TILE_SIZE)][(col/TILE_SIZE)]) {
                        int tile_R = temperature[(row/TILE_SIZE)][(col/TILE_SIZE)].x;
                        int tile_G = temperature[(row/TILE_SIZE)][(col/TILE_SIZE)].y;
                        int tile_B = temperature[(row/TILE_SIZE)][(col/TILE_SIZE)].z;

                        if (tile_R == 250 && tile_B == 250) {
                            temperature[(row/TILE_SIZE)][(col/TILE_SIZE)].z = 0;
                            tile_B = 0;
                        }

                        if (ACTIVE) {
                            if (tile_R > 0) {
                                temperature[(row/TILE_SIZE)][(col/TILE_SIZE)].x -= 10;
                                tile_R -= 10;
                            }
                            if (tile_B < 250) {
                                temperature[(row/TILE_SIZE)][(col/TILE_SIZE)].z += 10;
                                tile_B += 10;
                            }
                        }

                        Color tileTemperature = {tile_R, tile_G, tile_B, 255};
                        DrawRectangle(col, row, TILE_SIZE, TILE_SIZE, tileTemperature);
                    } else {
                        int tile_R = temperature[(row/TILE_SIZE)][(col/TILE_SIZE)].x;
                        int tile_B = temperature[(row/TILE_SIZE)][(col/TILE_SIZE)].z;
                        if (!(tile_R == 250 && tile_B == 250)) {
                            temperature[(row/TILE_SIZE)][(col/TILE_SIZE)].x = 250;
                            temperature[(row/TILE_SIZE)][(col/TILE_SIZE)].z = 250;
                        }
                        DrawRectangleLines(col, row, TILE_SIZE, TILE_SIZE, WHITE);
                    }
                }
            }

            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                Vector2 mousePos = GetMousePosition();
                const int gridX = (mousePos.x/TILE_SIZE);
                const int gridY = (mousePos.y/TILE_SIZE);
                if (!ACTIVE && mousePos.y <= Icons::SIM_HEIGHT && DRAW) alive[gridY][gridX] = 1;
                else if (!ACTIVE && mousePos.y <= Icons::SIM_HEIGHT && !DRAW) alive[gridY][gridX] = 0;
            }

            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                if (Icons::isPlayPressed()) ACTIVE = !ACTIVE;
                else if (Icons::isPenPressed()) DRAW = !DRAW;
            }
            EndDrawing();
        }
    }

    CloseWindow();
    return 0;
}