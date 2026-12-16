#include "./include/raylib.h"

#define SCREEN_WIDTH 400
#define SCREEN_HEIGHT 600

//passarin
#define SANTA_BIRD_WIDTH 48
#define SANTA_BIRD_HEIGHT 36
#define SANTA_GRAVITY 1500.0f
#define SANTA_JUMP_FORCE -420.0f

//cano
#define SANTA_PIPE_WIDTH 70
#define SANTA_PIPE_HEIGHT 500
#define SANTA_PIPE_GAP 160
#define SANTA_PIPE_SPEED 180.0f
#define SANTA_PIPE_SPACING 220
#define SANTA_PIPE_COUNT 3
 
typedef struct SantaPipe{
    float santaPipeX;
    int santaGapY;
} SantaPipe;

static int RandomSantaGapY(void){
    return GetRandomValue(80, SCREEN_HEIGHT - SANTA_PIPE_GAP - 80);
}

int main(void){

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Santa Bird");
    SetTargetFPS(60);

    Texture2D santaBirdTexture = LoadTexture("assets/bird1.png");    
    Texture2D santaPipeTexture = LoadTexture("assets/pipe.png");
    Vector2 santaBirdPosition = { 80, SCREEN_HEIGHT / 2.0f};
    float santaBirdVelocity = 0;

    SantaPipe santaPipes[SANTA_PIPE_SPACING];
    for(int i = 0; i < SANTA_PIPE_COUNT; i++){
        santaPipes[i].santaPipeX = SCREEN_WIDTH + i * SANTA_PIPE_SPACING; 
        santaPipes[i].santaGapY = RandomSantaGapY();
    }
    
    while (!WindowShouldClose()){
        
        float deltaTime = GetFrameTime();
        
        if(IsKeyPressed(KEY_SPACE)){
            santaBirdVelocity = SANTA_JUMP_FORCE;
        }

        santaBirdVelocity += SANTA_GRAVITY * deltaTime;
        santaBirdPosition.y += santaBirdVelocity * deltaTime;

        for(int i = 0; i < SANTA_PIPE_COUNT; i++){
            santaPipes[i].santaPipeX -= SANTA_PIPE_SPEED * deltaTime;

            if(santaPipes[i].santaPipeX < -SANTA_PIPE_WIDTH){
                santaPipes[i].santaPipeX += SANTA_PIPE_COUNT * SANTA_PIPE_SPACING;
                santaPipes[i].santaGapY = RandomSantaGapY();
            }
        }    

        BeginDrawing();
            ClearBackground(SKYBLUE);

            Rectangle santaPipeSource = {0, 0, santaPipeTexture.width, santaPipeTexture.height};
            Rectangle santaFlippedSource = {0, 0, santaPipeTexture.width, -santaPipeTexture.height};

            for(int i = 0; i < SANTA_PIPE_COUNT; i++){
                Rectangle santaTopPipe = {santaPipes[i].santaPipeX, santaPipes[i].santaGapY - SANTA_PIPE_HEIGHT, SANTA_PIPE_WIDTH, SANTA_PIPE_HEIGHT};
                Rectangle santaBottomPipe = {santaPipes[i].santaPipeX, santaPipes[i].santaGapY + SANTA_PIPE_GAP, SANTA_PIPE_WIDTH, SANTA_PIPE_HEIGHT};
                            
                DrawTexturePro(santaPipeTexture, santaFlippedSource, santaTopPipe, (Vector2){0, 0}, 0, WHITE);
                DrawTexturePro(santaPipeTexture, santaPipeSource, santaBottomPipe, (Vector2){0, 0}, 0, WHITE);
            }

            Rectangle source = {0, 0, santaBirdTexture.width, santaBirdTexture.height};
            Rectangle dest = {santaBirdPosition.x, santaBirdPosition.y, SANTA_BIRD_WIDTH, SANTA_BIRD_HEIGHT};
            DrawTexturePro(santaBirdTexture, source, dest, (Vector2){0, 0}, 0, WHITE);
        EndDrawing();
    }
    UnloadTexture(santaPipeTexture);
    UnloadTexture(santaBirdTexture);
    CloseWindow();
    return 0;
} 

