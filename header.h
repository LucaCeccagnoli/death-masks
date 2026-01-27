#ifndef HEADER
#define HEADER

#include <stdlib.h>
#include <assert.h>
#include <math.h>

#include "raylib.h"

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 450
#define MASK_SCALE 3 // needs to be an integer to avoid scaling artifacts
#define MASK_PADDING_FACTOR 0.005

typedef enum {
    TITLE = 0,
    NEW_MASK = 1,
    GAMEPLAY = 2,
    SCORE = 3
} Scene;

enum {
    // gameplay
    MASK_TYPE_COUNT = 4,
    MAX_EVIL_MASKS = 4,
    MAX_TOTAL_MASKS = 16,

    // drawing
    TEX_MASK_LENGTH = 32,
    TEX_MASK_HEIGHT = 32,
};

typedef struct {
    Texture2D healthIcon;
    Texture2D nailIcon;
    Texture2D timeIcon;
} IconData;

typedef struct {
    Texture2D maskTypes[MASK_TYPE_COUNT];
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

extern Database database;
extern const bool maskLayoutTable[MAX_TOTAL_MASKS][5][5];

void LoadTitleScene();
void LoadNewMaskScene(int level, GameContext *gameCtx);
void LoadGameplayScene();
void LoadScoreScene();

void DrawNewMaskScene(GameContext *gameCtx);
#endif