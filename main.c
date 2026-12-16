#include "./include/raylib.h"

#define SCREEN_WIDTH 400
#define SCREEN_HEIGHT 600

int main(void){

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Santa Bird");
    SetTargetFPS(60);

    Texture2D santaBirdTexture = LoadTexture("assets/bird1.png");
    Vector2 santaBirdPosition = { 80, SCREEN_HEIGHT / 2.0f};
    float santaBirdVelocity = 0;

    Texture2D santaPipeTexture = LoadTexture("assets/pipe.png");
    
    float santaPipeX = SCREEN_WIDTH;
    int gapSantaY = GetRandomValue(80, SCREEN_HEIGHT - 160 - 80);

    while (!WindowShouldClose()){
        
        float deltaTime = GetFrameTime();
        
        if(IsKeyPressed(KEY_SPACE)){
            santaBirdVelocity = -300.0f;
        }

        santaBirdVelocity += 900 * deltaTime;
        santaBirdPosition.y += santaBirdVelocity * deltaTime;

        santaPipeX -= 180.0f * deltaTime;
        if(santaPipeX < -70){
            santaPipeX = SCREEN_WIDTH;
            gapSantaY = GetRandomValue(80, SCREEN_HEIGHT - 160 - 80);
        }
    

        BeginDrawing();
            ClearBackground(SKYBLUE);

            Rectangle santaPipeSource = {0, 0, santaPipeTexture.width, santaPipeTexture.height};
            Rectangle santaFlippedSource = {0, 0, santaPipeTexture.width, -santaPipeTexture.height};

            Rectangle santaTopPipe = {santaPipeX, gapSantaY - 500, 180, 500};
            Rectangle santaBottomPipe = {santaPipeX, gapSantaY + 90, 180, 500};

            DrawTexturePro(santaPipeTexture, santaFlippedSource, santaTopPipe, (Vector2){0, 0}, 0, WHITE);
            DrawTexturePro(santaPipeTexture, santaPipeSource, santaBottomPipe, (Vector2){0, 0}, 0, WHITE);

            Rectangle source = {0, 0, santaBirdTexture.width, santaBirdTexture.height};
            Rectangle dest = {santaBirdPosition.x, santaBirdPosition.y, 48, 30};
            DrawTexturePro(santaBirdTexture, source, dest, (Vector2){0, 0}, 0, WHITE);
        EndDrawing();
    }
    UnloadTexture(santaPipeTexture);
    UnloadTexture(santaBirdTexture);
    CloseWindow();
    return 0;
} 
