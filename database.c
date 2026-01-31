#include "header.h"

#define ASSET_PATH "./assets/"

Database CreateDatabase()
{
    return (Database){
        .maskTypes = {
            LoadTexture("./assets/mask1.png"),
            LoadTexture("./assets/mask2.png"),
            LoadTexture("./assets/mask3.png"),
            LoadTexture("./assets/mask4.png")
        },
        .evilMask = LoadTexture("./assets/maskEvil.png"),
        .hiddenMask = LoadTexture("./assets/mask_hidden.png"),
        .icons = (IconData){
            .healthIcon = LoadTexture("./assets/health_icon.png"),
            .nailIcon = LoadTexture("./assets/nail_icon.png"),
            .timeIcon = LoadTexture("./assets/time_icon.png"),
        }
    };

    for(int i = 0; i < MASK_TYPE_COUNT; i++){
        SetTextureFilter(database.maskTypes[i], TEXTURE_FILTER_ANISOTROPIC_16X);
    }
    SetTextureFilter(database.evilMask, TEXTURE_FILTER_ANISOTROPIC_16X);
    SetTextureFilter(database.icons.healthIcon, TEXTURE_FILTER_ANISOTROPIC_16X);
    SetTextureFilter(database.icons.nailIcon, TEXTURE_FILTER_ANISOTROPIC_16X);
    SetTextureFilter(database.icons.timeIcon, TEXTURE_FILTER_ANISOTROPIC_16X);
}



