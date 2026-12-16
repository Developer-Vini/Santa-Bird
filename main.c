#include "./include/raylib.h"

#define SCREEN_WIDTH 400
#define SCREEN_HEIGHT 600

int main(void){

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Santa Bird");
    SetTargetFPS(60);

    while (!WindowShouldClose()){
        BeginDrawing();
            ClearBackground(SKYBLUE);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}