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

    // debug loop
    for(int j = 0; j < 1000; j++){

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
}

void DrawNewMaskScene()
{
    
}