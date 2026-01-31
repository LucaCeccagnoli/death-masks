#include "header.h"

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