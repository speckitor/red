#include "raylib.h"

int main(void)
{
    InitWindow(800, 600, "Red");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RED);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
