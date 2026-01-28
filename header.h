#ifndef HEADER
#define HEADER

#include <stdlib.h>
#include <assert.h>
#include <math.h>

#include "raylib.h"

#define SCREEN_WIDTH 800 * 1.5
#define SCREEN_HEIGHT 450 * 1.5
#define MASK_SCALE 2 // needs to be an integer to avoid scaling artifacts
#define ICON_SCALE 2
#define MASK_PADDING_FACTOR 0.005
#define HEALTH_ICON_PADDING 6
#define NAIL_ICON_PADDING 4
#define TIME_FONT_SIZE 40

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
    TEX_MASK_WIDTH = 32,
    TEX_MASK_HEIGHT = 32,
};

// database
typedef struct {
    Texture2D healthIcon;
    Texture2D nailIcon;
    Texture2D timeIcon;
} IconData;

typedef struct {
    Texture2D maskTypes[MASK_TYPE_COUNT];
    Texture2D evilMask;
    IconData icons;
} Database;

Database CreateDatabase();

// runtime config
typedef struct {
    float finalMaskWidth;
    float finalMaskHeight;
    float finalIconWidth;
    float finalIconHeight;
    float uiLeftPadding;
    float uiRightPadding;
    float uiTopPadding;
    float uiBottomPadding;
} Config;

Config CreateConfig();

// game objects

typedef struct {
    int leftId;
    int rightId;
    bool isEvil;
    bool isNailed;
} MaskInstance;

typedef struct {
    int maxTime;
    int curTime;
    int nails;
    int evilMaskCount;
    int totalMaskCount;

    MaskInstance masks[MAX_TOTAL_MASKS];
    Vector2 maskOrigins[MAX_TOTAL_MASKS];
} RoundContext;

typedef struct {
    int health;
    int roundsWon;
    int score;
    RoundContext roundCtx;
} GameContext;

extern Database database;
extern Config config;
extern const bool maskLayoutTable[MAX_TOTAL_MASKS][5][5];

void LoadTitleScene();
void LoadNewMaskScene(int level, GameContext *gameCtx);
void LoadGameplayScene();
void LoadScoreScene();

void CheckNewMaskSceneMouseCollisions(GameContext *gameCtx);

void DrawNewMaskScene(GameContext *gameCtx);

void DrawTextCentered(const Rectangle bounds, int fontSize, Color color, const char *text);
void DrawTextRight(const Rectangle bounds, int fontSize, Color color, const char *text);
#endif