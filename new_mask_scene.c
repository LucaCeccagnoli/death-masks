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
                .isEvil = true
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
                .isEvil = false
            }; 
        } while ( !IsMaskValid(&emptyMask, round->masks, round->totalMaskCount, i) );
    
        round->masks[i] = emptyMask;
    }
}

void LoadNewMaskScene(int level, GameContext *gameCtx)
{
    // set difficulty according to level
    int evilMasks = 2;
    int nails = 3;
    int totalMasks = 8;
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
}

// --------------------------------------------------------------------------------------------------
// DRAW
// --------------------------------------------------------------------------------------------------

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

void DrawMask(int leftMaskId, int rightMaskId, Vector2 origin, float maskWidth, float maskHeight)
{
    Texture2D leftSprite = database.maskTypes[leftMaskId];
    Texture2D rightSprite = database.maskTypes[rightMaskId];

    int halfWidth = maskWidth / 2; // always rounded down?
    
    Rectangle leftDrawRect = (Rectangle){
        .x = origin.x,
        .y = origin.y,
        .width = halfWidth,
        .height = maskHeight
    };

    Rectangle rightDrawRect = (Rectangle) {
        .x = origin.x + (int)( halfWidth),
        .y = origin.y,
        .width = halfWidth,
        .height = maskHeight
    };

    // left half
    DrawTexturePro(
        leftSprite,
        (Rectangle){0, 0, halfWidth, TEX_MASK_HEIGHT } ,
        leftDrawRect,
        (Vector2){0},
        0.0f,
        WHITE
    );

    // right half
    DrawTexturePro(
        rightSprite,
        (Rectangle){halfWidth + 2, 0, halfWidth, TEX_MASK_HEIGHT } ,
        rightDrawRect,
        (Vector2){0},
        0.0f,
        WHITE
    );

    DrawRectangleLines(leftDrawRect.x, leftDrawRect.y, leftDrawRect.width, leftDrawRect.height, RED);
    DrawRectangleLines(rightDrawRect.x, rightDrawRect.y, rightDrawRect.width, rightDrawRect.height, GREEN);
}

void DrawNewMaskScene(GameContext *gameCtx)
{
    RoundContext *round = &gameCtx->roundCtx;
    Vector2 origins[round->totalMaskCount];

    float maskWidth = (TEX_MASK_LENGTH - 2) * MASK_SCALE;
    float maskHeight = (TEX_MASK_LENGTH - 2) * MASK_SCALE;

    ComputeMaskOrigins(origins, round->totalMaskCount, maskWidth, maskHeight);

    for(int i = 0; i < round->totalMaskCount; i++){
        DrawMask( 
            round->masks[i].leftId, 
            round->masks[i].rightId, 
            origins[i], 
            maskWidth,
            maskHeight
        );
    }
}