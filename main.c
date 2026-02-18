#include "header.h"


//#define PLATFORM_WEB
#if defined(PLATFORM_WEB)
    #include <emscripten/emscripten.h>
#endif

Database database;
Config config;

const int targetFPS = 60;
const short fontSize = 30;

Color bgColor = (struct Color){ 0, 0, 0, 255 };
GameContext gameContext = {0};

Scene currentScene = NO_SCENE;
Scene nextScene = NO_SCENE;
bool closeGame = false;

void SetNextScene(Scene scene)
{
    nextScene = scene;
}

void SceneSelectLoop(void)
{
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

}

void UpdateLoop(void)
{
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
}

void DrawLoop(void)
{
    BeginDrawing();

        ClearBackground(BLACK);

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
}

void GameLoop(void)
{
    SceneSelectLoop();
    UpdateLoop();
    DrawLoop();
}

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    // Initialization
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "ggj2026 - project death mask");
    
    database = CreateDatabase(); // must be called after initializing the window
    config = CreateConfig();
        
    SetNextScene(TITLE);
    //--------------------------------------------------------------------------------------

#if defined(PLATFORM_WEB)
    emscripten_set_main_loop(GameLoop, 0, 1);
#else 
    SetTargetFPS(targetFPS);               // Set our game to run at 60 frames-per-second

    // Main game loop
    while (!WindowShouldClose() && !closeGame)    // Detect window close button or ESC key
    {
        GameLoop();
    }
#endif
    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}