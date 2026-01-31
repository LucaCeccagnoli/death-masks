#include "header.h"

Database database;
Config config;

Scene currentScene = NO_SCENE;
Scene nextScene = NO_SCENE;
bool closeGame = false;

void SetNextScene(Scene scene)
{
    nextScene = scene;
}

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

    GameContext gameContext = {0};

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "ggj2026 - project death mask");
    database = CreateDatabase(); // must be called after initializing the window
    config = CreateConfig();

    SetTargetFPS(targetFPS);               // Set our game to run at 60 frames-per-second

    SetNextScene(TITLE);
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose() && !closeGame)    // Detect window close button or ESC key
    {
        //scene change
        if(currentScene != nextScene){
            switch(nextScene){
                case TITLE:
                    LoadTitleScene();
                    break;
                case NEXT_ROUND:
                    LoadNextRoundScene(&gameContext);
                    break;
                case GAMEPLAY:
                    LoadGameplayScene(&gameContext);
                    break;
                case CLOSE_GAME:
                    closeGame = true;
                    break;
            }
            currentScene = nextScene;
        }

        // update
        switch(currentScene){
            case TITLE:
                UpdateTitleScene();
                break;
            case NEXT_ROUND:
                UpdateNextRoundScene(&gameContext);
                break;
            case GAMEPLAY:
                UpdateGameplayScene(&gameContext);
                break;
        }

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(bgColor);

            switch(currentScene){
                case TITLE:
                    DrawTitleScene();
                    break;
                case NEXT_ROUND:
                    DrawNextRoundScene(&gameContext);
                    break;
                case GAMEPLAY:
                    DrawGameplayScene(&gameContext);
                    break;
            }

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