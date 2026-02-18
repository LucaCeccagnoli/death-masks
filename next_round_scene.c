#include "header.h"

static MaskId previousMaskQueue[MAX_EVIL_MASKS];

static Timer sceneTimer;
static Timer moveMaskTimer;
static Timer showNewMaskTimer;

static bool MaskIdUninitialized(MaskId *maskId){
    return maskId->leftId == -1 || maskId->rightId == -1;
}

static void AssertNoDuplicateMaskIds(MaskId queue[], int count)
{
    for(int i = 0; i < count; i++){
        for(int j=0; j< count; j++){

            // uninitialized values do not count toward duplication
            if( MaskIdUninitialized(&queue[i]) || MaskIdUninitialized(&queue[j]) ) continue;
            if(i != j) assert( !MaskIdEquals(&queue[i], &queue[j]) );
        };
    }
}

static MaskId GetNonDuplicateMaskId(const MaskId queue[], const int count)
{
    MaskId newEvilMaskId;
    bool duplicateFound;
    do {
        newEvilMaskId = (MaskId){
            .leftId = GetRandomValue(0, MAX_EVIL_MASKS-1),
            .rightId = GetRandomValue(0, MAX_EVIL_MASKS-1)
        };

        // check if the new evil mask is a duplicate of an old one
        // if so, try again
        duplicateFound = false;
        for(int i = 0; i < count; i++){
            duplicateFound = MaskIdEquals(&newEvilMaskId, &queue[i]);
            if(duplicateFound) break;
        }
    } while( duplicateFound );

    return newEvilMaskId;
}

/**
 * Push a MaskId to the tail of a MaskId queue array, saving the previous state.
 * If a count lower then the previous one is passed, old elements that exceed it remain dirty.
 * Assume elements >= count to not be correct
 */
static void PushEvilMaskQueue(MaskId queue[], const int count, MaskId prevSnapshot[], const MaskId newMask)
{
    if (count <= 0) return;

    // Save snapshot of the queue before the push (elements 0..count-2)
    for (int i = 0; i < count; i++) {
        prevSnapshot[i] = queue[i];
    }

    // If there's only one slot, simply replace it with the new mask
    if (count == 1) {
        queue[0] = newMask;
        return;
    }

    // Shift older elements to the front (index 0 becomes former index 1).
    // If the count has increased since the last round, this will push an uninitialized mask towards the head.
    // so skip this step in that case.
    for (int i = 0; i < count - 1; i++) {
        if( MaskIdUninitialized( &queue[count - 1] )) break;
        queue[i] = queue[i + 1];
    }

    // Push new mask on the tail
    queue[count - 1] = newMask;

}

static void InitRoundMasks(GameContext *gameCtx)
{
    RoundContext *round = &gameCtx->roundCtx;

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

        // create evil form the ones in the evil mask queue
        MaskInstance evilMask;
        do {
            evilMask = (MaskInstance){
                .leftId = gameCtx->evilMaskQueue[round->evilMaskCount -i - 1].leftId,
                .rightId = gameCtx->evilMaskQueue[round->evilMaskCount -i - 1].rightId,
                .isEvil = true,
                .isNailed = false,
                .openedTime = 0
            };
        }while ( !IsMaskInstanceValid( &evilMask, round->masks, round->totalMaskCount, evilMaskSlot ) );   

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
        } while ( !IsMaskInstanceValid(&emptyMask, round->masks, round->totalMaskCount, i) );
    
        round->masks[i] = emptyMask;
    }
}

static void InitNextRound(GameContext *gameCtx)
{
    const MaskId* evilMaskQueue = gameCtx->evilMaskQueue;

    // next round configuration
    int nextRoundIndex = gameCtx->roundsWon > MAX_ROUNDS - 1 ? MAX_ROUNDS - 1 : gameCtx->roundsWon;
    const RoundConfig* cfg = &roundTable[nextRoundIndex];

    // generate new evil mask and push it
    MaskId newEvilMaskId = GetNonDuplicateMaskId(evilMaskQueue, cfg->evilMaskCount);

    PushEvilMaskQueue(gameCtx->evilMaskQueue, cfg->evilMaskCount, previousMaskQueue, newEvilMaskId);  

    AssertNoDuplicateMaskIds(gameCtx->evilMaskQueue, cfg->evilMaskCount);
    AssertNoDuplicateMaskIds(previousMaskQueue, cfg->evilMaskCount);

    // Print table of evilMaskQueue and previousMaskQueue (for debugging)
    if (cfg->evilMaskCount > 0) {
        TraceLog(LOG_INFO, TextFormat("\nEvilMaskQueue vs PreviousMaskQueue (count=%d)\n", cfg->evilMaskCount));
        TraceLog( LOG_INFO, TextFormat("%-4s | %-15s | %-15s\n", "Idx", "Evil(L,R)", "Previous(L,R)"));
        TraceLog(LOG_INFO, TextFormat("-----------------------------------------------\n"));
        for (int i = 0; i < cfg->evilMaskCount; i++) {
             
            MaskId e = gameCtx->evilMaskQueue[i];
            
            // at this point there should be no uninitialized masks up to evilMaskCount;
            assert( !MaskIdUninitialized(&e) );

            if (i < cfg->evilMaskCount) {
                MaskId p = previousMaskQueue[i];
                TraceLog(LOG_INFO, TextFormat("%-4d | (%2d,%2d)         | (%2d,%2d)\n", i, e.leftId, e.rightId, p.leftId, p.rightId));
            } else {
                TraceLog(LOG_INFO, TextFormat("%-4d | (%2d,%2d)         | %s\n", i, e.leftId, e.rightId, "N/A"));
            }
        }
        TextFormat("\n");
    }

    // regenerate round context
    gameCtx->roundCtx = (RoundContext){
        .evilMaskCount = cfg->evilMaskCount,
        .totalMaskCount = cfg->totalMaskCount,
        .roundDuration = cfg->duration,
        .secondsTaken = 0,

        .roundTimer = (Timer){.isRunning = false, .endTime = 0},
        .masks = {0},
        .maskOrigins = {0},

        .roundState = ROUND_STATE_NAIL_MASKS
    };

    // you keep nails from the last round
    gameCtx->nails += cfg->nails;
    if(gameCtx->nails >= MAX_NAILS) gameCtx->nails = MAX_NAILS;

    InitRoundMasks(gameCtx);
}

static void InitNewGame(GameContext *gameCtx)
{
    // initialize mask queues
    for(int i = 0; i < MAX_EVIL_MASKS; i++){
        gameCtx->evilMaskQueue[i] = (MaskId){.leftId = -1, .rightId = -1};
        previousMaskQueue[i] = (MaskId){.leftId = -1, .rightId = -1};
    }
    gameCtx->health = 5;
    gameCtx->score = 0;
}

void LoadNextRoundScene(GameContext *gameCtx)
{
    // initialize queues to -1 as a NULL value
    if(gameCtx->roundsWon == 0){
        InitNewGame(gameCtx);
    }

    // for(int i = 0; i < 15; i++){
    //     gameCtx->roundsWon++;
    //     InitNextRound(gameCtx);
    // }

    InitNextRound(gameCtx);

    sceneTimer = CreateTimer();
    moveMaskTimer = CreateTimer();
    showNewMaskTimer = CreateTimer();

    StartTimer(&sceneTimer, 2);
    // if( gameCtx->roundCtx.evilMaskCount == 1 )
    // {
    //     StartTimer(&showNewMaskTimer, 3);
    // } else {
    //     StartTimer(&moveMaskTimer, 1);
    // }
}

void UpdateNextRoundScene(GameContext *gameCtx)
{
    if(IsTimerElapsed(&sceneTimer) && IsTimerRunning(&sceneTimer)){
        StopTimer(&moveMaskTimer);
        SetNextScene(GAMEPLAY);
    } 
}

// --------------------------------------------------------------------------------------------------
// DRAWING
// --------------------------------------------------------------------------------------------------
void DrawQueueMask(Texture2D leftSprite, Texture2D rightSprite, Vector2 origin, int maskWidth, int maskHeight)
{        
        int halfSourceWidth = (TEX_MASK_WIDTH / 2) - 1;
        int halfDestWidth = maskWidth / 2;

        DrawTexturePro(
            leftSprite,
            (Rectangle){.x = 0, .y = 0, .width = halfSourceWidth, .height=TEX_MASK_HEIGHT},
            (Rectangle){
                .x = origin.x,
                .y = origin.y,
                .width = halfDestWidth,
                .height = maskHeight
            },
            (Vector2){0}, 0.0f, WHITE
        );

        DrawTexturePro(
            rightSprite,
            (Rectangle){.x = (TEX_MASK_WIDTH / 2) + 1, .y = 0, .width = halfSourceWidth, .height=TEX_MASK_HEIGHT},
            (Rectangle){
                .x = origin.x + halfDestWidth,
                .y = origin.y,
                .width = halfDestWidth,
                .height = maskHeight
            },
            (Vector2){0}, 0.0f, WHITE
        );
}

void DrawNextRoundScene(GameContext *gameCtx)
{
    DrawTextCentered(
        (Rectangle){SCREEN_WIDTH / 2 - SCREEN_WIDTH/6, SCREEN_HEIGHT /10 + SCREEN_HEIGHT/16 , SCREEN_WIDTH/3, SCREEN_HEIGHT/10},
        30, WHITE,
        TextFormat( gameCtx->roundCtx.evilMaskCount <= 1
            ? "Nail this mask.."
            : "Nail these %d masks...", gameCtx->roundCtx.evilMaskCount)
    );

    DrawTextCentered(
        (Rectangle){SCREEN_WIDTH / 2 - SCREEN_WIDTH/6, SCREEN_HEIGHT /10 + (SCREEN_HEIGHT/16) * 2, SCREEN_WIDTH/3, SCREEN_HEIGHT/10},
        20, WHITE,
        TextFormat( "If you wish to live...")
    );

    int evilMaskCount = gameCtx->roundCtx.evilMaskCount;
    int maskWidth = TEX_MASK_WIDTH * 3;
    int maskHeight = TEX_MASK_WIDTH * 3;
    int maskPadding = SCREEN_WIDTH / 20;
    int layoutWidth = ((evilMaskCount * maskWidth ) + ( (evilMaskCount - 1 ) * maskPadding));
    Rectangle maskLayout = (Rectangle){
        .x = SCREEN_WIDTH/2 - layoutWidth / 2,
        .y = SCREEN_HEIGHT/2 - maskHeight / 2,
        .width = layoutWidth,
        .height = maskHeight
    };

    // DrawRectangleLinesEx(maskLayout, 2, GREEN);
    
    for(int i = 0; i < gameCtx->roundCtx.evilMaskCount; i++){
        MaskId maskId = gameCtx->evilMaskQueue[i]; 
        Texture2D leftSprite = database.maskTypes[maskId.leftId];
        Texture2D rightSprite = database.maskTypes[maskId.rightId];
        
        Vector2 origin = (Vector2) {
            .x = maskLayout.x + (maskWidth + maskPadding) * i,
            .y = maskLayout.y
        };

        DrawQueueMask(leftSprite, rightSprite, origin, maskWidth, maskHeight);

        // hide every mask except the last one
        if(i != gameCtx->roundCtx.evilMaskCount - 1){
            leftSprite = database.hiddenMask;
            rightSprite = database.hiddenMask;
            DrawQueueMask(leftSprite, rightSprite, origin, maskWidth, maskHeight);
        }
    }
}