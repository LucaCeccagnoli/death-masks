#include "header.h"

Database database;
Scene currentScene;
Scene nextScene;

void DrawTextCentered(const char* message, Vector2 origin, int fontSize, Color color){
    Vector2 textSize = MeasureTextEx(GetFontDefault(), message, fontSize, 2);
    Vector2 textCenter = { origin.x - textSize.x/2, origin.y - textSize.y/2 };
    DrawText(message, textCenter.x,  textCenter.y, fontSize,  color);
}

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------
    const int targetFPS = 60;
    const int screenWidth = 800;
    const int screenHeight = 450;
    const short fontSize = 30;


    Color bgColor = (struct Color){ 0, 0, 0, 255 };

    database = CreateDatabase();
    currentScene = NEW_MASK;

    GameContext gameContext = {0};

    InitWindow(screenWidth, screenHeight, "ggj2026 - project death mask");

    SetTargetFPS(targetFPS);               // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        // Update
        if(currentScene != nextScene){
            switch(nextScene){
                case TITLE:
                    //LoadTitleScene();
                case NEW_MASK:
                    LoadNewMaskScene(1, &gameContext);
                    currentScene = nextScene;
                case GAMEPLAY:
                    LoadGameplayScene();
                case SCORE:
                    //LoadScoreScene();
            }
        }

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(bgColor);

            //DrawTextCentered(message, (Vector2){textOrigin.x, textOrigin.y}, fontSize, invertColor(bgColor));

            // change background and text color


            // draw frame and timeframe values
            DrawText("time:", 3, 0, 20, bgColor);
            DrawText( TextFormat("%.3f", GetTime()), 120, 0, 20, bgColor);

            // frame time (delta time) is an inverse of fps
            DrawText("time frame:", 3, 20, 20, bgColor);
            DrawText( TextFormat("%.9f", GetFrameTime()), 120, 20, 20, bgColor);

            DrawText("FPS:", 3, 40, 20, bgColor);
            DrawFPS(120, 40);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}

void DrawMaskSelectionScene()
{

}

void DrawGamplayScene()
{

}