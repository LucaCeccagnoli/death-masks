#include "header.h"

Database database;
Config config;
Scene currentScene;
Scene nextScene;

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------
    const int targetFPS = 60;
    const short fontSize = 30;


    Color bgColor = (struct Color){ 0, 0, 0, 255 };

    nextScene = NEW_MASK;

    GameContext gameContext = {0};
    gameContext.health = 3;
    gameContext.score = 9999;

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "ggj2026 - project death mask");
    database = CreateDatabase(); // must be called after initializing the window
    config = CreateConfig();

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
                    break;
                case NEW_MASK:
                    LoadNewMaskScene(1, &gameContext);
                    currentScene = nextScene;
                    break;
                case GAMEPLAY:
                    LoadGameplayScene();
                    break;
                case SCORE:
                    break;
            }
        }

        // Check Input
        //----------------------------------------------------------------------------------
        switch(currentScene){
            case TITLE:
                break;
            case NEW_MASK:
                CheckNewMaskSceneMouseCollisions(&gameContext);
                break;
            case GAMEPLAY:
                break;
            case SCORE:
                break;
        }


        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(bgColor);

            switch(currentScene){
                case TITLE:
                    break;
                case NEW_MASK:
                    DrawNewMaskScene(&gameContext);
                    break;
                case GAMEPLAY:
                    break;
                case SCORE:
                    break;
            }

            // draw frame and timeframe values
            // DrawText("time:", 3, 0, 20, bgColor);
            // DrawText( TextFormat("%.3f", GetTime()), 120, 0, 20, bgColor);

            // // frame time (delta time) is an inverse of fps
            // DrawText("time frame:", 3, 20, 20, bgColor);
            // DrawText( TextFormat("%.9f", GetFrameTime()), 120, 20, 20, bgColor);

            // DrawText("FPS:", 3, 40, 20, bgColor);
            // DrawFPS(120, 40);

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