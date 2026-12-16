#include "./include/raylib.h"

int main(void){

    InitWindow(400, 600, "Santa Bird");
    SetTargetFPS(60);

    while (!WindowShouldClose()){
        BeginDrawing();
            ClearBackground(SKYBLUE);
        EndDrawing();
    }
    
    CloseWindow();
    return 0;
}