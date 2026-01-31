#include "header.h"

bool MaskIdEquals(const MaskId *a, const MaskId *b)
{
    return a->leftId == b->leftId && a->rightId == b->rightId;
}

void DrawEvilMask(MaskInstance *mask, Vector2 origin, float maskWidth, float maskHeight)
{
    // draw creeper behind the main mask
    Texture2D evilMask = database.evilMask;
    int halfSourceWidth = (TEX_MASK_WIDTH / 2) - 1;
    int halfDestWidth = maskWidth / 2;
    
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

    Rectangle evilDstLeft = (Rectangle) {
        .x = origin.x, 
        .y = origin.y,
        .width = halfDestWidth,
        .height = maskHeight
    };

    Rectangle evilDstRight = (Rectangle) {
        .x = origin.x + halfDestWidth, 
        .y = origin.y,
        .width = halfDestWidth,
        .height = maskHeight
    };

    // left half
    DrawTexturePro(
        evilMask,
        srcLeftRect,
        evilDstLeft,
        (Vector2){0},
        0.0f,
        WHITE
    );

    // right half
    DrawTexturePro(
        evilMask,
        srcRightRect,
        evilDstRight,
        (Vector2){0},
        0.0f,
        WHITE
    );
}

void DrawMask(MaskInstance *mask, Vector2 origin, float maskWidth, float maskHeight)
{
    Texture2D leftSprite = database.maskTypes[mask->leftId];
    Texture2D rightSprite = database.maskTypes[mask->rightId];

    int halfSourceWidth = (TEX_MASK_WIDTH / 2) - 1;
    int halfDestWidth = maskWidth / 2;
    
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

    float openedMaskDrift = mask->openedTime > 0.0f ? (GetTime() - mask->openedTime) : 0.0f;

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

    // animations

    // when opened, move towards left-bottom
    destLeftRect.x -= openedMaskDrift * MASK_OPENING_SPEED;
    destLeftRect.y += openedMaskDrift * MASK_OPENING_SPEED;

    // when opened, move toward right-bottom
    destRightRect.x += openedMaskDrift * MASK_OPENING_SPEED;
    destRightRect.y += openedMaskDrift * MASK_OPENING_SPEED;

    // opening animation changes origin
    float leftOpeningOffset = 0;
    float rightOpeningOffset = 0;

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
}

