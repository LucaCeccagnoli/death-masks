#include "header.h"

typedef enum {
    HIDDEN,
    ENABLED,
    HOVERED,
    PRESSED,
    DISABLED
} ButtonState;

typedef struct {
    Rectangle skipButtonBox;
    ButtonState skipButtonState;

    Rectangle playAgainbutton;
    ButtonState playAgainButtonState;

    Rectangle mainMenuButton;
    ButtonState mainMenuButtonState;
} GameplayUiContext;
static GameplayUiContext uiCtx;

static Timer timeBeforeOpeningMasks;
static Timer timeBeforeScoreCalculation;
static Timer timeBeforeDealingDamage;
static Timer timeBeforeRoundEnd;
static Timer damageAnimationTimer;

static void PrintRoundMasks(RoundContext *round)
{
    TraceLog(LOG_INFO, TextFormat("Printing current round masks:"));
    TraceLog(LOG_INFO, TextFormat("number\t| Left\t| Right\t| Evil"));
    for(int i = 0; i < round->totalMaskCount; i++){
        MaskInstance *mask = &round->masks[i];
        TraceLog(LOG_INFO, TextFormat("%d\t\t| %d\t| %d\t| %s\t", i, mask->leftId, mask->rightId, mask->isEvil ? "true" : "false"));
    }
}

bool IsMaskInstanceValid(MaskInstance *mask, MaskInstance *maskArray, int maskCount, int maskIndex){
    for(int i = 0; i < maskCount; i++) {
        MaskInstance *currentMask = &maskArray[i];

        if(i == maskIndex) continue;    // don't compare with self

        if(currentMask->isEvil == false )continue; // non-evil masks can be duplicates

        if(mask->leftId == currentMask->leftId && mask->rightId == currentMask->rightId){
            return false;
        }
    }
    return true;
}

static void ValidateRoundContext(RoundContext *round)
{
    // debug function
    PrintRoundMasks(round);

    // Count evil masks
    int evilCount = 0;
    for (int i = 0; i < round->totalMaskCount; i++) {
        if (round->masks[i].isEvil) {
            evilCount++;
        }
    }
    assert(evilCount == round->evilMaskCount);

    // Check mask IDs are within bounds
    for (int i = 0; i < round->totalMaskCount; i++) {
        assert(round->masks[i].leftId < MASK_TYPE_COUNT);
        assert(round->masks[i].rightId < MASK_TYPE_COUNT);
    }

    // check for mask duplicates
    for (int i = 0; i < round->totalMaskCount; i++) {
        MaskInstance *mask = &round->masks[i];
        assert(IsMaskInstanceValid(mask, round->masks, round->totalMaskCount, i));
    }
}

static void ComputeMaskOrigins(Vector2 *origins, int count, float maskWidth, float maskHeight)
{
    assert(0 <= count);
    assert(MAX_TOTAL_MASKS >= count);
    if (count < 1 || count > MAX_TOTAL_MASKS) return; // safety

    // Get the layout matrix for this count
    const bool (*matrix)[5] = maskLayoutTable[count - 1];

    // Calculate padding in pixels
    float padX = MASK_PADDING_FACTOR * SCREEN_WIDTH;
    float padY = MASK_PADDING_FACTOR * SCREEN_HEIGHT;

    // First, collect all "true" cells
    Vector2 cellPositions[25]; // max 25
    int cellCount = 0;

    for (int row = 0; row < 5; row++)
    {
        for (int col = 0; col < 5; col++)
        {
            if (matrix[row][col])
            {
                cellPositions[cellCount].x = col * (maskWidth  + padX);
                cellPositions[cellCount].y = row * (maskHeight + padY);
                cellCount++;
            }
        }
    }

    // Compute bounding box of active cells
    if (cellCount != count) {
        TraceLog(LOG_ERROR, "layout matrix does not contain the same number of cells as the generated masks. Check that the matrix has number of 1's equal to its count (index + 1)");
        abort(); // safety check
    }

    float layoutWidth  = 0;
    float layoutHeight = 0;

    // Find max extents
    for (int i = 0; i < cellCount; i++)
    {
        float xMax = cellPositions[i].x + maskWidth;
        float yMax = cellPositions[i].y + maskHeight;
        if (xMax > layoutWidth) layoutWidth = xMax;
        if (yMax > layoutHeight) layoutHeight = yMax;
    }

    // Screen center
    float centerX = SCREEN_WIDTH / 2.0f;
    float centerY = SCREEN_HEIGHT / 2.0f;


    // Offset to center layout
    float offsetX = centerX - layoutWidth / 2.0f;
    float offsetY = centerY - layoutHeight / 2.0f;

    // Populate origins
    for (int i = 0; i < cellCount; i++)
    {
        origins[i].x = cellPositions[i].x + offsetX;
        origins[i].y = cellPositions[i].y + offsetY;
    }
}

static void ResetAllTimers(void)
{
    timeBeforeOpeningMasks = CreateTimer();
    timeBeforeScoreCalculation = CreateTimer();
    timeBeforeDealingDamage = CreateTimer();
    timeBeforeRoundEnd = CreateTimer();
    damageAnimationTimer = CreateTimer();
}

void LoadGameplayScene(GameContext *gameCtx)
{
    uiCtx = (GameplayUiContext){
        .skipButtonState = ENABLED,
        .mainMenuButtonState = HIDDEN,
        .playAgainButtonState = HIDDEN
    };
    
    int buttonWidth = config.finalIconWidth;
    int buttonHeight = config.finalIconHeight;
    int buttonPadding = buttonWidth / 2;

    uiCtx.skipButtonBox = (Rectangle){
        .x = SCREEN_WIDTH - config.uiRightPadding * 2 - buttonWidth,
        .y = SCREEN_HEIGHT - config.uiBottomPadding * 4 - config.finalMaskHeight,
        .width = buttonWidth,
        .height = buttonHeight
    };

    uiCtx.playAgainbutton = (Rectangle){
        .x = SCREEN_WIDTH / 4 - buttonWidth * 1.5f,
        .y = SCREEN_HEIGHT / 2,
        .width = buttonWidth * 3,
        .height = buttonHeight * 2
    };

    uiCtx.mainMenuButton = (Rectangle){
        .x = SCREEN_WIDTH * 0.75f - buttonWidth * 1.5f,
        .y = SCREEN_HEIGHT / 2,
        .width = buttonWidth * 3,
        .height = buttonHeight * 2
    }; 

    ResetAllTimers();

    RoundContext *round = &gameCtx->roundCtx; 

    ValidateRoundContext(round);    
    ComputeMaskOrigins(round->maskOrigins, round->totalMaskCount, config.finalMaskWidth, config.finalMaskHeight);

    // start the round
    StartTimer(&round->roundTimer, round->roundDuration);

    TraceLog(LOG_INFO, "starting round Hp: ", gameCtx->health);
}

// --------------------------------------------------------------------------------------------------
// DRAWING
// --------------------------------------------------------------------------------------------------

Rectangle GetMaskBounds(Vector2 *maskOrigin)
{
    return (Rectangle){ 
        .x = maskOrigin->x,
        .y = maskOrigin->y,
        .width = config.finalMaskWidth,
        .height = config.finalMaskHeight
    };
}

void DrawGameplayScene(GameContext *gameCtx)
{
    RoundContext *round = &gameCtx->roundCtx;

    switch(uiCtx.skipButtonState){
        case ENABLED:
            DrawRectangleRoundedLines( uiCtx.skipButtonBox, 0.2f, 4, WHITE );
            DrawTextCentered(uiCtx.skipButtonBox, 20, WHITE, "SKIP");
            break;
        case HOVERED:
            DrawRectangleRoundedLines( uiCtx.skipButtonBox, 0.2f, 4, RED );
            DrawTextCentered(uiCtx.skipButtonBox, 20, RED, "SKIP");
            break;
        case PRESSED:
            break;
        case DISABLED:
            break;
    }


    for(int i = 0; i < round->totalMaskCount; i++){
        MaskInstance *mask = &round->masks[i];
        Vector2 *maskOrigin = &round->maskOrigins[i];

        if(mask->isEvil){
            DrawEvilMask(mask, *maskOrigin, config.finalMaskWidth, config.finalMaskHeight);
        }

        DrawMask( mask, *maskOrigin, config.finalMaskWidth, config.finalMaskHeight);

        // draw UI
        if(mask->isNailed)
        {
            DrawRectangleRoundedLines( GetMaskBounds(maskOrigin), 0.2f, 4, RED );
        }

        // hit points
        for(int i = 0; i < gameCtx->health; i++){
            DrawIcon(
                database.icons.healthIcon,
                (Vector2){
                    config.uiLeftPadding + i * (TEX_MASK_WIDTH + HEALTH_ICON_PADDING * ICON_SCALE),
                    config.uiTopPadding
                }, ICON_SCALE);
        }

        // nails
        for(int i = 0; i < round->nails; i++){
            DrawIcon(
                database.icons.nailIcon,
                (Vector2){
                    config.uiLeftPadding + i * (TEX_MASK_WIDTH + NAIL_ICON_PADDING * ICON_SCALE),
                    config.uiTopPadding + (TEX_MASK_HEIGHT * ICON_SCALE )
                }, ICON_SCALE); 
        }

        // time
        float timeRectWidth = SCREEN_WIDTH / 10;
        float timeRectHeight = SCREEN_HEIGHT / 16;
        Rectangle timeRect = (Rectangle){
            .x = SCREEN_WIDTH/2 - timeRectWidth/2 ,
            .y = SCREEN_HEIGHT - SCREEN_HEIGHT/10 - timeRectHeight - config.uiBottomPadding,
            .width = timeRectWidth,
            .height = timeRectHeight
        };

        
        // round timer
        static float timeValue;
        
        // stop updating when the timer stops
        if(IsTimerRunning(&round->roundTimer)){
            timeValue = TimerTimeLeft(&round->roundTimer);
        }

        //DrawRectangleLinesEx(timeRect, 2, GREEN);
        DrawTextCentered(timeRect, TIME_FONT_SIZE, WHITE, 
            TextFormat("%.0f", timeValue )
        );

        // score
        float scoreRectWidht = SCREEN_WIDTH / 4;
        float scoreRectHeight = SCREEN_HEIGHT / 16;
        Rectangle scoreRect = (Rectangle){
            .x = SCREEN_WIDTH - scoreRectWidht - config.uiRightPadding ,
            .y = config.uiTopPadding,
            .width = scoreRectWidht,
            .height = scoreRectHeight
        };
        //DrawRectangleLinesEx(scoreRect, 2, GREEN);
        DrawTextRight(scoreRect, TIME_FONT_SIZE, WHITE, TextFormat("%d", gameCtx->score));

        // damage animation
        if(!IsTimerElapsed(&damageAnimationTimer)){
            Color damageColor = (Color){.r = 200, .g = 0, .b = 0, .a = 100 };
            DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, damageColor);
        }
    }

    // show game over screen
    if(IsTimerElapsed(&damageAnimationTimer) && IsTimerRunning(&damageAnimationTimer)  && gameCtx->health <= 0 ){
        Color damageColor = (Color){.r = 200, .g = 0, .b = 0, .a = 150 };
        DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, damageColor);

        if(round->roundState == ROUND_STATE_GAME_OVER){

            Rectangle gameOverTextBox = (Rectangle){
                .x = SCREEN_WIDTH/2 - SCREEN_WIDTH/8,
                .y = SCREEN_HEIGHT/2 - SCREEN_HEIGHT/4,
                .width = SCREEN_WIDTH/4,
                .height = 0  
            };

            Rectangle scoreTextBox = (Rectangle){
                .x = SCREEN_WIDTH/2 - SCREEN_WIDTH/8,
                .y = SCREEN_HEIGHT/2 - SCREEN_HEIGHT/4 + SCREEN_WIDTH/16,
                .width = SCREEN_WIDTH/4,
                .height = 0  
            };

            DrawTextCentered(gameOverTextBox, 50, BLACK, "GAME OVER");
            DrawTextCentered(scoreTextBox, 30, BLACK, TextFormat("final score: %d", gameCtx->score));

            switch(uiCtx.playAgainButtonState){
                case ENABLED:
                    DrawRectangleRoundedLinesEx(uiCtx.playAgainbutton, 0.2f, 4, 3, BLACK);
                    break;
                case HOVERED:
                    DrawRectangleRoundedLinesEx(uiCtx.playAgainbutton, 0.2f, 4, 3, WHITE);
                    break;
            }

            switch(uiCtx.mainMenuButtonState){
                case ENABLED:
                    DrawRectangleRoundedLinesEx(uiCtx.mainMenuButton, 0.2f, 4, 3, BLACK);
                    break;
                case HOVERED:
                    DrawRectangleRoundedLinesEx(uiCtx.mainMenuButton, 0.2f, 4, 3, WHITE);
                    break;
            }

            DrawTextCentered((Rectangle){
                uiCtx.playAgainbutton.x,
                uiCtx.playAgainbutton.y - 15,
                uiCtx.playAgainbutton.width,
                uiCtx.playAgainbutton.height
            }, 30, BLACK, "PLAY");

            DrawTextCentered( (Rectangle){
                uiCtx.playAgainbutton.x,
                uiCtx.playAgainbutton.y + 15,
                uiCtx.playAgainbutton.width,
                uiCtx.playAgainbutton.height
            }, 30, BLACK, "AGAIN");
            
            DrawTextCentered((Rectangle){
                uiCtx.mainMenuButton.x,
                uiCtx.mainMenuButton.y - 15,
                uiCtx.mainMenuButton.width,
                uiCtx.mainMenuButton.height
            }, 30, BLACK, "MAIN");

            DrawTextCentered((Rectangle){
                uiCtx.mainMenuButton.x,
                uiCtx.mainMenuButton.y + 15,
                uiCtx.mainMenuButton.width,
                uiCtx.mainMenuButton.height
            }, 30, BLACK, "MENU");
        }
    }
}

// --------------------------------------------------------------------------------------------------
// INPUT
// --------------------------------------------------------------------------------------------------

void CheckGameplaySceneMouseCollision(GameContext *gameCtx)
{
    RoundContext *round = &gameCtx->roundCtx;
    Vector2 mousePosition = GetMousePosition();

    bool mouseClicked = IsMouseButtonReleased(MOUSE_BUTTON_LEFT); 

    switch(round->roundState){
        // enable masks and skip button input only in the mask nailing state
        case ROUND_STATE_NAIL_MASKS:

            for(int i = 0; i < round->totalMaskCount; i++)
            {
                MaskInstance *mask = &round->masks[i];
                Vector2 *maskOrigin = &round->maskOrigins[i];
                Rectangle maskBounds = GetMaskBounds(maskOrigin);

                bool mouseOver = CheckCollisionPointRec(mousePosition, maskBounds); 

                // hovering over a mask
                if(mouseOver){
                    DrawRectangleRoundedLines( maskBounds, 0.2f, 4, WHITE );

                    // clicking a mask
                    if( mouseClicked)
                    {
                        // if mask is not nailed
                        if(mask->isNailed == false){
                            // try to nail the mask
                            if(round->nails > 0){
                                round->nails--;
                                mask->isNailed = true;

                                // play sound
                            }
                        // if mask is nailed
                        } else {
                            // take the nail back
                            round->nails++;
                            mask->isNailed = false;

                            // play sound
                        }
                    }
                }
            }

            uiCtx.skipButtonState = CheckCollisionPointRec(mousePosition, uiCtx.skipButtonBox)
            ? HOVERED
            : ENABLED;
            
            if(uiCtx.skipButtonState == HOVERED && mouseClicked){
                uiCtx.skipButtonState = PRESSED;
            }
            break;
        case ROUND_STATE_GAME_OVER:
            uiCtx.playAgainButtonState = CheckCollisionPointRec(mousePosition, uiCtx.playAgainbutton)
                ? HOVERED
                : ENABLED; 

            uiCtx.mainMenuButtonState = CheckCollisionPointRec(mousePosition, uiCtx.mainMenuButton)
                ? HOVERED
                : ENABLED; 

            if(uiCtx.playAgainButtonState == HOVERED && mouseClicked){
                gameCtx->roundsWon = 0;
                SetNextScene(NEXT_ROUND);
            }
            if(uiCtx.mainMenuButtonState == HOVERED && mouseClicked){
                gameCtx->roundsWon = 0;
                SetNextScene(TITLE);
            }
    }

}

// --------------------------------------------------------------------------------------------------
// UPDATE
// --------------------------------------------------------------------------------------------------

static int GetRoundScore(GameContext *ctx)
{
    RoundContext *round = &ctx->roundCtx;
    MaskInstance *masks = round->masks;
    int maskCount = round->totalMaskCount;

    int evilMasksNailed = 0;
    
    for(int i = 0; i < maskCount; i++){
        MaskInstance *mask = &masks[i];
        if( mask->isEvil && mask->isNailed ) evilMasksNailed++; // quadratic for every mask
    }

    // normalize difference between round duration and time taken
    int roundDuration = round->roundDuration;
    int secondstaken = round->secondsTaken;

    int timeDifferencePercent = 0;
    if (roundDuration > 0) {
        timeDifferencePercent = ((float)( roundDuration - secondstaken) / (float)roundDuration) * 100.0f;
        if (timeDifferencePercent < 0) timeDifferencePercent = 0;
        if (timeDifferencePercent > 100) timeDifferencePercent = 100;
    }

    int scoreBonus = (evilMasksNailed * evilMasksNailed) * timeDifferencePercent;
}

/**
 * Returns the amount of damage the player should take this round
 */
static int GetRoundDamage(GameContext *ctx)
{
    MaskInstance *masks = ctx->roundCtx.masks;
    int maskCount = ctx->roundCtx.totalMaskCount;
    int damage = 0;

    for(int i = 0; i < maskCount; i++){
        MaskInstance *mask = &masks[i];
        if( mask->isEvil && !mask->isNailed ) damage++;
        if( damage >= ctx->health ) damage = ctx->health;
    }
    return damage;
}

static void OpenMasks(RoundContext *round)
{
    MaskInstance *masks = round->masks;
    int maskCount = round->totalMaskCount;

    // register which masks have not been nailed
    for(int i = 0; i < maskCount; i++)
    {
        // open masks that are not nailed
        if(!masks[i].isNailed){

            // value that controls mask opening animation
            masks[i].openedTime = GetTime();
        }
    }
}

static void StopRound(GameContext *ctx)
{
    RoundContext* round = &ctx->roundCtx;

    // register seconds taken during the round for calculating the score
    int secondsTaken = (int)(round->roundTimer.endTime - TimerTimeLeft(&round->roundTimer));
    if(secondsTaken <= 0) secondsTaken = 0;
    round->secondsTaken = secondsTaken;
}

void UpdateGameplayScene(GameContext *ctx)
{
    RoundContext* round = &ctx->roundCtx;
    switch(round->roundState){      
        case ROUND_STATE_NAIL_MASKS: 
            CheckGameplaySceneMouseCollision(ctx);

            if( ( TimerTimeLeft(&round->roundTimer) <= 0)
                || round->nails == 0
                || uiCtx.skipButtonState == PRESSED
            ){
                uiCtx.skipButtonState == PRESSED;
                StopRound(ctx);
                StopTimer(&round->roundTimer);

                // determine next round and set its duration time
                round->roundState = ROUND_STATE_OPEN_MASKS;
                StartTimer(&timeBeforeOpeningMasks, 1);
            }
            break;
        case ROUND_STATE_OPEN_MASKS:
            if(IsTimerElapsed(&timeBeforeOpeningMasks) && IsTimerRunning(&timeBeforeOpeningMasks)){
                StopTimer(&timeBeforeOpeningMasks); // prevents reentering the loop
                
                OpenMasks(round);
                
                double transitionTime = 1.0f;

                // start next timers
                // score after 1 second
                StartTimer(&timeBeforeScoreCalculation, transitionTime); 

                if(GetRoundDamage(ctx) > 0){     
                    // damage 1 second after score if any was taken
                    StartTimer(&timeBeforeDealingDamage, 1.0f);
                }

                // start transition to next round
                StartTimer(&timeBeforeRoundEnd, 2.0f);
            }

            if( IsTimerElapsed(&timeBeforeScoreCalculation) && IsTimerRunning(&timeBeforeScoreCalculation)){
                StopTimer(&timeBeforeScoreCalculation);

                ctx->score += GetRoundScore(ctx);
            }

            if( IsTimerElapsed(&timeBeforeDealingDamage) && IsTimerRunning(&timeBeforeDealingDamage)){
                StopTimer(&timeBeforeDealingDamage);
                
                ctx->health -= GetRoundDamage(ctx);

                StartTimer(&damageAnimationTimer, 0.15f);   // set damage animation trigger

                if(ctx->health <= 0){
                    StartTimer( &timeBeforeRoundEnd, 0.15f); // ends round as soon as damage animation stops playing
                }

                TraceLog(LOG_INFO, "damage taken: %d, new hp: %d", GetRoundDamage(ctx), ctx->health);
            }

            if( IsTimerElapsed(&timeBeforeRoundEnd) && IsTimerRunning(&timeBeforeRoundEnd)){
                StopTimer(&timeBeforeRoundEnd);
                
                if(ctx->health > 0){
                    round->roundState = ROUND_STATE_ROUND_END;
                } else {
                    round->roundState = ROUND_STATE_GAME_OVER;
                }
            }
            break;

        case ROUND_STATE_ROUND_END:
            ctx->roundsWon++;
            SetNextScene(NEXT_ROUND);                
            break;
        case ROUND_STATE_GAME_OVER:
            CheckGameplaySceneMouseCollision(ctx);
            break;
    }
}