#include "header.h"

static void PrintRoundMasks(RoundContext *round)
{
    TraceLog(LOG_INFO, TextFormat("Printing current round masks:"));
    TraceLog(LOG_INFO, TextFormat("number\t| Left\t| Right\t| Evil"));
    for(int i = 0; i < round->totalMaskCount; i++){
        MaskInstance *mask = &round->masks[i];
        TraceLog(LOG_INFO, TextFormat("%d\t\t| %d\t| %d\t| %s\t", i, mask->leftId, mask->rightId, mask->isEvil ? "true" : "false"));
    }
}

bool IsMaskValid(MaskInstance *mask, MaskInstance *maskArray, int maskCount, int maskIndex){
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

void ValidateRoundContext(RoundContext *round)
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
        assert(IsMaskValid(mask, round->masks, round->totalMaskCount, i));
    }
}

void InitRoundMasks(RoundContext *round)
{
    // tracks which slots already have a mask
    bool usedSlots[MAX_TOTAL_MASKS] = {0};
 
    // Insert evil masks first
    for (int i = 0; i < round->evilMaskCount; i++) {
        // pick a position to insert the evil mask
        // if insertion happens in an occupied slot, retry
        int evilMaskSlot;
        do { 
            evilMaskSlot = GetRandomValue(0, round->totalMaskCount - 1); 
        } while( usedSlots[evilMaskSlot] );

        usedSlots[evilMaskSlot] = true;

        // create evil masks
        // if a duplicate evil mask is created, retry
        MaskInstance evilMask;
        do {
            evilMask = (MaskInstance){
                .leftId = GetRandomValue(0, MASK_TYPE_COUNT - 1),
                .rightId = GetRandomValue(0, MASK_TYPE_COUNT - 1),
                .isEvil = true,
                .isNailed = false
            };
        }while ( !IsMaskValid( &evilMask, round->masks, round->totalMaskCount, evilMaskSlot ) );   

        // insert the mask
        round->masks[evilMaskSlot] = evilMask;
    }

    // generate the rest of the masks
    for(int i = 0; i < round->totalMaskCount; i++){
        // if the position already has a mask, skip it
        if(usedSlots[i]) continue; 

        // create an empty mask
        // if the generated mask is a duplicate to an evil one, retry
        MaskInstance emptyMask;
        do {
            emptyMask = (MaskInstance){
                .leftId = GetRandomValue(0, MASK_TYPE_COUNT - 1),
                .rightId = GetRandomValue(0, MASK_TYPE_COUNT - 1),
                .isEvil = false,
                .isNailed = false
            }; 
        } while ( !IsMaskValid(&emptyMask, round->masks, round->totalMaskCount, i) );
    
        round->masks[i] = emptyMask;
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

void LoadNewMaskScene(int level, GameContext *gameCtx)
{
    // set difficulty according to level
    int evilMasks = 2;
    int nails = 3;
    int totalMasks = 16;
    int time = 30;

    // regenerate round context
    RoundContext *round = &gameCtx->roundCtx; 
    *round = (RoundContext){
        .curTime = time,
        .maxTime = time,
        .nails = nails,
        .evilMaskCount = evilMasks,
        .totalMaskCount = totalMasks,
        .masks = {0}
    };

    // generate total masks
    // random, except for the ones that were picked 
    InitRoundMasks(round);
    ValidateRoundContext(round);
    
    ComputeMaskOrigins(round->maskOrigins, round->totalMaskCount, config.finalMaskWidth, config.finalMaskHeight);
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

void DrawIcon(Texture2D sprite, Vector2 origin, float scale)
{
    Rectangle srcRect = (Rectangle){
        .x = 0,
        .y = 0,
        .width = TEX_MASK_WIDTH,
        .height = TEX_MASK_HEIGHT
    };

    Rectangle dstRect = (Rectangle){
        .x = origin.x,
        .y = origin.y,
        .width = TEX_MASK_WIDTH * scale,
        .height = TEX_MASK_HEIGHT * scale
    };

    DrawTexturePro(
        sprite,
        srcRect,
        dstRect,
        (Vector2){0},
        0.0f,
        WHITE
    );

}

void DrawMask(Texture2D leftSprite, Texture2D rightSprite, Vector2 origin, float maskWidth, float maskHeight)
{
    int halfSourceWidth = (TEX_MASK_WIDTH / 2) - 1;
    int halfDestWidth = maskWidth / 2; // always rounded down?
    
    Rectangle srcLeftRect = (Rectangle){
        .x = 0, 
        .y = 0, 
        .width = halfSourceWidth,
        .height = TEX_MASK_HEIGHT 
    };
    
    Rectangle srcRightRect = (Rectangle){
        .x = halfSourceWidth + 2, 
        .y = 0, 
        .width = halfSourceWidth, 
        .height = TEX_MASK_HEIGHT 
    };

    Rectangle destLeftRect = (Rectangle){
        .x = origin.x,
        .y = origin.y,
        .width = halfDestWidth,
        .height = maskHeight
    };

    Rectangle destRightRect = (Rectangle) {
        .x = origin.x + halfDestWidth,
        .y = origin.y,
        .width = halfDestWidth,
        .height = maskHeight
    };

    // left half
    DrawTexturePro(
        leftSprite,
        srcLeftRect,
        destLeftRect,
        (Vector2){0},
        0.0f,
        WHITE
    );

    // right half
    DrawTexturePro(
        rightSprite,
        srcRightRect,
        destRightRect,
        (Vector2){0},
        0.0f,
        WHITE
    );

    // DrawRectangleLines(destLeftRect.x, destLeftRect.y, destLeftRect.width, destLeftRect.height, RED);
    // DrawRectangleLines(destRightRect.x, destRightRect.y, destRightRect.width, destRightRect.height, GREEN);
}



void DrawNewMaskScene(GameContext *gameCtx)
{
    RoundContext *round = &gameCtx->roundCtx;

    for(int i = 0; i < round->totalMaskCount; i++){
        MaskInstance *mask = &round->masks[i];
        Vector2 *maskOrigin = &round->maskOrigins[i];

        // draw masks
        if(mask->isEvil){
            // draw creeper behind mask
            DrawMask( 
                database.evilMask, 
                database.evilMask, 
                *maskOrigin, 
                config.finalMaskWidth,
                config.finalMaskHeight
            );
        }

        DrawMask( 
            database.maskTypes[mask->leftId],
            database.maskTypes[mask->rightId], 
            *maskOrigin, 
            config.finalMaskWidth,
            config.finalMaskHeight
        );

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
        //DrawRectangleLinesEx(timeRect, 2, GREEN);
        DrawTextCentered(timeRect, TIME_FONT_SIZE, WHITE, TextFormat("%d", round->curTime));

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
    }
}


void CheckNewMaskSceneMouseCollisions(GameContext *gameCtx)
{
    RoundContext *round = &gameCtx->roundCtx;
    Vector2 mousePosition = GetMousePosition();

    for(int i = 0; i < round->totalMaskCount; i++)
    {
        MaskInstance *mask = &round->masks[i];
        Vector2 *maskOrigin = &round->maskOrigins[i];
        Rectangle maskBounds = GetMaskBounds(maskOrigin);

        bool mouseOver = CheckCollisionPointRec(mousePosition, maskBounds); 
        bool mouseClicked = IsMouseButtonReleased(MOUSE_BUTTON_LEFT); 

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
}