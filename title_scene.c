#include "header.h"

typedef struct {
    Rectangle titleBox;
    Rectangle hoveringBox;

    Rectangle buttonLayout;
    Rectangle playButtonBox;
    Rectangle instructionsButtonBox;
    Rectangle exitButtonBox;
    Rectangle backButtonBox;

    Texture2D playMaskLeft;
    Texture2D playMaskRight;
    Texture2D instructionsMaskRight;
    Texture2D instructionsMaskLeft;
    Texture2D exitMaskRight;
    Texture2D exitMaskLeft;

    bool playButtonHovered;
    bool instructionsButtonHovered;
    bool exitButtonHovered;
    bool backButtonHovered;

    bool showInstructions;
} TitleUiContext;

static TitleUiContext ctx;

void LoadTitleScene()
{
    int titleWidth = SCREEN_WIDTH / 2;
    int titleHeight = SCREEN_HEIGHT / 16; 

    ctx = (TitleUiContext){0};
    ctx.titleBox = (Rectangle){
        .x = titleWidth/2,
        .y = titleHeight + config.uiTopPadding,
        .width = titleWidth,
        .height = titleHeight
    };

    int maskWidth = TEX_MASK_WIDTH * 3;
    int maskHeight = TEX_MASK_WIDTH * 3;
    int maskPadding = SCREEN_WIDTH / 20;
    int layoutWidth = ((3 * maskWidth ) + ( (3-1) * maskPadding));

    MaskId randomMaskId;

    Rectangle buttonLayout = (Rectangle){
        .x = SCREEN_WIDTH/2 - layoutWidth/2,
        .y = SCREEN_HEIGHT/2 - maskHeight / 2,
        .width = layoutWidth,
        .height = maskHeight
    };
    ctx.buttonLayout = buttonLayout;


    ctx.playButtonBox = (Rectangle){
        .x = buttonLayout.x + (maskWidth + maskPadding) * 0,
        .y = buttonLayout.y,
        .width = maskWidth,
        .height = maskHeight
    };
    
    randomMaskId = (MaskId){
        .leftId = GetRandomValue(0, MAX_EVIL_MASKS-1),
        .rightId = GetRandomValue(0, MAX_EVIL_MASKS-1)
    };

    ctx.playMaskLeft = database.maskTypes[randomMaskId.leftId];
    ctx.playMaskRight = database.maskTypes[randomMaskId.rightId];

    ctx.instructionsButtonBox = (Rectangle){
        .x = buttonLayout.x + (maskWidth + maskPadding) * 1,
        .y = buttonLayout.y,
        .width = maskWidth,
        .height = maskHeight
    };

    randomMaskId = (MaskId){
        .leftId = GetRandomValue(0, MAX_EVIL_MASKS-1),
        .rightId = GetRandomValue(0, MAX_EVIL_MASKS-1)
    };

    ctx.instructionsMaskLeft = database.maskTypes[randomMaskId.leftId];
    ctx.instructionsMaskRight = database.maskTypes[randomMaskId.rightId];


    ctx.exitButtonBox = (Rectangle){
        .x = buttonLayout.x + (maskWidth + maskPadding) * 2,
        .y = buttonLayout.y,
        .width = maskWidth,
        .height = maskHeight
    };

    randomMaskId = (MaskId){
        .leftId = GetRandomValue(0, MAX_EVIL_MASKS-1),
        .rightId = GetRandomValue(0, MAX_EVIL_MASKS-1)
    };

    ctx.exitMaskLeft = database.maskTypes[randomMaskId.leftId];
    ctx.exitMaskRight = database.maskTypes[randomMaskId.rightId];

    int hoveringBoxWidth = SCREEN_WIDTH / 4;
    int hoveringBoxHeight = (SCREEN_HEIGHT / 16);
    ctx.hoveringBox = (Rectangle){
        .x = SCREEN_WIDTH/2 - hoveringBoxWidth/2,
        .y = buttonLayout.y + buttonLayout.height + config.uiTopPadding,
        .width = hoveringBoxWidth,
        .height = hoveringBoxHeight
    };

    int backButtonWidth = SCREEN_WIDTH / 8;
    int backButtonHeight = ctx.titleBox.height * 2;
    ctx.backButtonBox = (Rectangle) {
        .x = (SCREEN_WIDTH / 8) - backButtonWidth/2
        ,
        .y = ctx.titleBox.y + config.uiTopPadding - backButtonHeight/2,
        .width = backButtonWidth,
        .height = backButtonHeight
    };
}

void CheckMouseCollisions()
{
    Vector2 mousePosition = GetMousePosition();
    bool mouseClicked = IsMouseButtonReleased(MOUSE_BUTTON_LEFT);

    if(ctx.showInstructions){
        ctx.backButtonHovered = CheckCollisionPointRec(mousePosition, ctx.backButtonBox);
        if (mouseClicked) {
            if(ctx.backButtonHovered){
                ctx.showInstructions = false;
            } 
        };
    } else {
        ctx.playButtonHovered = CheckCollisionPointRec(mousePosition, ctx.playButtonBox);
        ctx.instructionsButtonHovered = CheckCollisionPointRec(mousePosition, ctx.instructionsButtonBox);
        ctx.exitButtonHovered = CheckCollisionPointRec(mousePosition, ctx.exitButtonBox);

        if(mouseClicked){
            if(ctx.playButtonHovered){
                SetNextScene(NEXT_ROUND);
            }
            else if(ctx.instructionsButtonHovered){
                ctx.showInstructions = true;
            }
            else if(ctx.exitButtonHovered){
                SetNextScene(CLOSE_GAME); 
            }
        }
    }
}

void UpdateTitleScene()
{
    CheckMouseCollisions();
}


void DrawParagraph(const char *text, int yOffset)
{
    Rectangle rect = (Rectangle) {
        .x = config.uiLeftPadding,
        .y = yOffset,
        .width = SCREEN_WIDTH - config.uiLeftPadding * 2,
        .height = SCREEN_HEIGHT / 16
    };

    DrawTextCentered(rect, 20, WHITE, text);
}

void DrawTitleScene()
{    
    DrawTextCentered(ctx.titleBox, 60, WHITE, "Death Masks");

    if(ctx.showInstructions){

        DrawRectangleRoundedLinesEx(ctx.backButtonBox, 0.2f, 4, 2, ctx.backButtonHovered ? RED: WHITE );
        DrawTextCentered(ctx.backButtonBox, 30, ctx.backButtonHovered ? RED: WHITE, "BACK");

        Rectangle subtitleRect = (Rectangle){ 
            .x = ctx.titleBox.x,
            .y = ctx.titleBox.y + SCREEN_HEIGHT * 0.15,
            .width = ctx.titleBox.width,
            .height = ctx.titleBox.height
        }; 

        // DrawTextCentered(subtitleRect, 30, WHITE, "How to play");

        const char *paragraphs[8] = {
            "At the start of each round, an evil mask will be shown",
            "At the end of each round, all masks will open.",
            "Click on a mask to nail it, preventing it from opening.",
            "If an evil mask opens, bad thigs will happen...",
            "On later rounds, the mask from the previous round will start to follow you,",
            "Make sure you remember which one it was.",
            "Use the SKIP button if you have nails to spare,",
            "You may need them in the future..."
        };

        DrawParagraph(paragraphs[0], ctx.titleBox.y + 70);
        DrawParagraph(paragraphs[1], ctx.titleBox.y + 70 + 35 * 1);
        DrawParagraph(paragraphs[2], ctx.titleBox.y + 70 + 35 * 2);
        DrawParagraph(paragraphs[3], ctx.titleBox.y + 70 + 35 * 3);

        DrawParagraph(paragraphs[4], ctx.titleBox.y + 70 + 35 * 5);
        DrawParagraph(paragraphs[5], ctx.titleBox.y + 70 + 35 * 6);

        DrawParagraph(paragraphs[6], ctx.titleBox.y + 70 + 35 * 8);
        DrawParagraph(paragraphs[7], ctx.titleBox.y + 70 + 35 * 9);
       
        
    } else {
        DrawQueueMask(
            ctx.playMaskLeft, 
            ctx.playMaskRight, 
            (Vector2){
                ctx.playButtonBox.x,
                ctx.playButtonBox.y - ( ctx.playButtonHovered ? 10 : 0)
            },
            ctx.playButtonBox.width,
            ctx.playButtonBox.height
        );

        DrawQueueMask(
            ctx.instructionsMaskLeft, 
            ctx.instructionsMaskRight, 
            (Vector2){
                ctx.instructionsButtonBox.x,
                ctx.instructionsButtonBox.y - ( ctx.instructionsButtonHovered ? 10 : 0)
            },
            ctx.instructionsButtonBox.width,
            ctx.instructionsButtonBox.height
        );

        DrawQueueMask(
            ctx.exitMaskLeft, 
            ctx.exitMaskRight, 
            (Vector2){
                ctx.exitButtonBox.x,
                ctx.exitButtonBox.y - ( ctx.exitButtonHovered ? 10 : 0)
            },
            ctx.exitButtonBox.width,
            ctx.exitButtonBox.height
        );

        if(ctx.playButtonHovered){
            DrawTextCentered(ctx.hoveringBox, 30, WHITE, "Start Game");
        }
        else if(ctx.instructionsButtonHovered){
            DrawTextCentered(ctx.hoveringBox, 30, WHITE, "How to play");
        }
        else if(ctx.exitButtonHovered){
            DrawTextCentered(ctx.hoveringBox, 30, WHITE, "Quit");
        }

        // DrawRectangleLines(
        //     ctx.buttonLayout.x,
        //     ctx.buttonLayout.y,
        //     ctx.buttonLayout.width,
        //     ctx.buttonLayout.height,
        //     GREEN
        // );
    }
}