#include "raylib.h"
#include <stddef.h>
#include <string.h>
#include <math.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define MAX_INPUT_CHARS 256

#define FONT_SIZE 24

int main(void)
{
    InitWindow(800, 600, "Red");
    SetTargetFPS(60);

    char name[MAX_INPUT_CHARS + 1] = "\0";
    int letter_count = 0;

    while (!WindowShouldClose()) {
        int key = GetCharPressed();
        while(key > 0) {
            if(key >= 32 && key <= 126) {
                name[letter_count] = (char)key;
                name[letter_count + 1] = '\0';
                letter_count++;
            }
            key = GetCharPressed();
        }

        if(IsKeyPressed(KEY_BACKSPACE)) {
            letter_count--;
            if (letter_count < 0)
                letter_count = 0;
            name[letter_count] = '\0';
        }

        BeginDrawing();
        ClearBackground(BLACK);

        DrawText(name, 20, 20, FONT_SIZE, RAYWHITE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
