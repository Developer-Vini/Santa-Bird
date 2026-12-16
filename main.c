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
    bool passed;
} SantaPipe;

static int RandomSantaGapY(void){
    return GetRandomValue(80, SCREEN_HEIGHT - SANTA_PIPE_GAP - 80);
}

static void ResetGame(Vector2 *santaBirdPosition, float *santaBirdVelocity, SantaPipe santaPipes[]){
    *santaBirdPosition = (Vector2){80, SCREEN_HEIGHT / 2.0f};
    *santaBirdVelocity = 0;

    for (int i = 0; i < SANTA_PIPE_COUNT; i++){
        santaPipes[i].santaPipeX = SCREEN_WIDTH + i * SANTA_PIPE_SPACING;
        santaPipes[i].santaGapY = RandomSantaGapY();
        santaPipes[i].passed = false;
    }
} 

int main(void){

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Santa Bird");
    SetTargetFPS(60);

    Texture2D santaBirdTexture = LoadTexture("assets/bird1.png");    
    Texture2D santaPipeTexture = LoadTexture("assets/pipe.png");

    Vector2 santaBirdPosition;  
    float santaBirdVelocity;

    SantaPipe santaPipes[SANTA_PIPE_COUNT];
    bool gameOver = false;

    int score = 0;
    int highScore = 0;

    ResetGame(&santaBirdPosition, &santaBirdVelocity, santaPipes);

    while (!WindowShouldClose()){
        
        float deltaTime = GetFrameTime();
        
        if(!gameOver){
            if(IsKeyPressed(KEY_SPACE)){
                santaBirdVelocity = SANTA_JUMP_FORCE;
            }

            santaBirdVelocity += SANTA_GRAVITY * deltaTime;
            santaBirdPosition.y += santaBirdVelocity * deltaTime;

            Vector2 santaBirdCenter = {santaBirdPosition.x + SANTA_BIRD_WIDTH / 2.0f, santaBirdPosition.y + SANTA_BIRD_HEIGHT / 2.0f};
            float santaBirdRadius = SANTA_BIRD_HEIGHT / 2.0f - 3;

            if(santaBirdPosition.y < 0 || santaBirdPosition.y + SANTA_BIRD_HEIGHT > SCREEN_HEIGHT){
                gameOver = true;
            }

            for(int i = 0; i < SANTA_PIPE_COUNT; i++){
                santaPipes[i].santaPipeX -= SANTA_PIPE_SPEED * deltaTime;

                if(santaPipes[i].santaPipeX < -SANTA_PIPE_WIDTH){
                    santaPipes[i].santaPipeX += SANTA_PIPE_COUNT * SANTA_PIPE_SPACING;
                    santaPipes[i].santaGapY = RandomSantaGapY();
                    santaPipes[i].passed = false;
                }

                Rectangle santaTopPipe = {santaPipes[i].santaPipeX, santaPipes[i].santaGapY - SANTA_PIPE_HEIGHT, SANTA_PIPE_WIDTH, SANTA_PIPE_HEIGHT};
                Rectangle santaBottomPipe = {santaPipes[i].santaPipeX, santaPipes[i].santaGapY + SANTA_PIPE_GAP, SANTA_PIPE_WIDTH, SANTA_PIPE_HEIGHT};
                
                if(CheckCollisionCircleRec(santaBirdCenter, santaBirdRadius, santaTopPipe) || CheckCollisionCircleRec(santaBirdCenter, santaBirdRadius, santaBottomPipe)){
                    gameOver = true;
                }

                if(!santaPipes[i].passed && santaPipes[i].santaPipeX + SANTA_PIPE_WIDTH < santaBirdPosition.x){
                    santaPipes[i].passed = true;
                    score++;
                    if(score > highScore){
                        highScore = score;
                    }
                }
            }
        }else if(IsKeyPressed(KEY_SPACE)){
            ResetGame(&santaBirdPosition, &santaBirdVelocity, santaPipes);
            score = 0;
            gameOver = false; 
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
                            DrawText(TextFormat("%d", score), SCREEN_WIDTH /2 - 9, 40, 55, WHITE);
                DrawText(TextFormat("Record: %d", highScore), 9, 9, 20, WHITE);
            if(gameOver){
                DrawText("GAME OVER", 80, 245, 40, RED);
                DrawText("Space to restart", 85, 300, 20, WHITE);
            
                DrawText(TextFormat("%d", score), SCREEN_WIDTH /2 - 9, 40, 55, WHITE);
                DrawText(TextFormat("Record: %d", highScore), 9, 9, 20, WHITE);
            }

        EndDrawing();
    }
    UnloadTexture(santaPipeTexture);
    UnloadTexture(santaBirdTexture);
    CloseWindow();
    return 0;
} 


