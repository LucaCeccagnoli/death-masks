#ifndef HEADER
#define HEADER

#include <assert.h>

#include "raylib.h"

typedef enum {
    TITLE = 0,
    NEW_MASK = 1,
    GAMEPLAY = 2,
    SCORE = 3
} Scene;

enum {
    MASK_TYPE_COUNT = 4,
    MAX_EVIL_MASKS = 4,
    MAX_TOTAL_MASKS = 16,
};

typedef struct {
    Texture2D leftHalf;
    Texture2D rightHalf;
} MaskData;

typedef struct {
    Texture2D healthIcon;
    Texture2D nailIcon;
    Texture2D timeIcon;
} IconData;

typedef struct {
    MaskData maskTypes[MASK_TYPE_COUNT];
    Texture2D deathMask;
    IconData icons;
} Database;

Database CreateDatabase();

typedef struct {
    int leftId;
    int rightId;
    bool isEvil;
} MaskInstance;

typedef struct {
    int maxTime;
    int curTime;
    int nails;
    int evilMaskCount;
    int totalMaskCount;

    MaskInstance masks[MAX_TOTAL_MASKS];
} RoundContext;

typedef struct {
    int health;
    int roundsWon;
    RoundContext roundCtx;
} GameContext;

void LoadTitleScene();
void LoadNewMaskScene(int level, GameContext *gameCtx);
void LoadGameplayScene();
void LoadScoreScene();

#endif