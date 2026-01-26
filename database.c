#include "header.h"

Database CreateDatabase()
{
    return (Database){
        .maskTypes = {
            (MaskData){ 
                LoadTexture("assets/mask_left_1.png"),
                LoadTexture("assets/mask_left_1.png")
            },
            (MaskData){ 
                LoadTexture("assets/mask_left_2.png"),
                LoadTexture("assets/mask_left_2.png")
            },
            (MaskData){ 
                LoadTexture("assets/mask_left_3.png"),
                LoadTexture("assets/mask_left_3.png")
            },
            (MaskData){ 
                LoadTexture("assets/mask_left_4.png"),
                LoadTexture("assets/mask_left_4.png")
            }
        },
        .deathMask = LoadTexture("assets/death_mask.png"),
        .icons = (IconData){
            .healthIcon = LoadTexture("assets/health_icon.png"),
            .nailIcon = LoadTexture("assets/nail_icon.png"),
            .timeIcon = LoadTexture("assets/time_icon.png"),
        }
    };
}



