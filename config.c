#include "header.h"

Config CreateConfig(void) {
    return (Config){
        .finalMaskWidth = (TEX_MASK_WIDTH - 2) * MASK_SCALE,
        .finalMaskHeight = TEX_MASK_HEIGHT * MASK_SCALE
    };
}