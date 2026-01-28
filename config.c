#include "header.h"

Config CreateConfig(void) {
    return (Config){
        .finalMaskWidth = (TEX_MASK_WIDTH - 2) * MASK_SCALE,
        .finalMaskHeight = TEX_MASK_HEIGHT * MASK_SCALE,
        .finalIconWidth = TEX_MASK_WIDTH * MASK_SCALE,
        .finalIconHeight = TEX_MASK_HEIGHT * MASK_SCALE,
        .uiLeftPadding = SCREEN_WIDTH / 25,
        .uiRightPadding = SCREEN_WIDTH / 25,
        .uiTopPadding = SCREEN_HEIGHT / 30,
        .uiBottomPadding = SCREEN_HEIGHT / 30
    };
}