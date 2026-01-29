#ifndef HEADER
#define HEADER

#include <stdlib.h>
#include <assert.h>
#include <math.h>
#include <float.h>

#include "raylib.h"

#define SCREEN_WIDTH 800 * 1.5
#define SCREEN_HEIGHT 450 * 1.5
#define MASK_SCALE 2 // needs to be an integer to avoid scaling artifacts
#define ICON_SCALE 2
#define MASK_PADDING_FACTOR 0.005
#define HEALTH_ICON_PADDING 6
#define NAIL_ICON_PADDING 4

#define MASK_OPENING_SPEED 200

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
    // logic fields
    int leftId;
    int rightId;
    bool isEvil;
    bool isNailed;

    // drawing fields
    double openedTime;
} MaskInstance;

typedef struct {
    double endTime; // time from StartDrawing() at which the timer is supposed to end
    bool isRunning; 
} Timer;

typedef enum {
    CHOOSE_NEW_MASK,
    NAILING,
    CHECKING,
    DAMAGE,
} RoundState;

typedef struct {
    int nails;
    int evilMaskCount;
    int totalMaskCount;

    int roundDuration;
    int secondsTaken;   // how much it took to end the round

    RoundState roundState;
    Timer roundTimer;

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

void UpdateNewMaskScene(GameContext *ctx);
void DrawNewMaskScene(GameContext *gameCtx);

void DrawTextCentered(const Rectangle bounds, int fontSize, Color color, const char *text);
void DrawTextRight(const Rectangle bounds, int fontSize, Color color, const char *text);

// timer
Timer CreateTimer();
void StartTimer(Timer *timer, double duration);
void StopTimer(Timer *timer);
bool IsTimerElapsed(Timer *timer);
bool IsTimerRunning(Timer *timer);
double TimerTimeLeft(Timer *timer);

#endif