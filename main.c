#include "./include/raylib.h"

#define SCREEN_WIDTH 400
#define SCREEN_HEIGHT 600

int main(void){

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Santa Bird");
    SetTargetFPS(60);

    Texture2D santaBirdTexture = LoadTexture("assets/bird1.png");
    Vector2 santaBirdPosition = { 80, SCREEN_HEIGHT / 2.0f};
    float santaBirdVelocity = 0;

    while (!WindowShouldClose()){
        
        float deltaTime = GetFrameTime();

        if(IsKeyPressed(KEY_SPACE)){
            santaBirdVelocity = -300.0f;
        }

        santaBirdVelocity += 900 * deltaTime;
        santaBirdPosition.y += santaBirdVelocity * deltaTime;

        BeginDrawing();
            ClearBackground(SKYBLUE);

            Rectangle source = {0, 0, santaBirdTexture.width, santaBirdTexture.height};
            Rectangle dest = {santaBirdPosition.x, santaBirdPosition.y, 48, 30};
            DrawTexturePro(santaBirdTexture, source, dest, (Vector2){0, 0}, 0, WHITE);
        EndDrawing();
    }
    UnloadTexture(santaBirdTexture);
    CloseWindow();
    return 0;
} 
