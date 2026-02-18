#ifndef HEADER
#define HEADER

#include <stdlib.h>
#include <assert.h>
#include <math.h>
#include <float.h>

#include "raylib.h"

#define SCREEN_WIDTH 800 * 1.2
#define SCREEN_HEIGHT 450 * 1.2
#define MASK_SCALE 2.2 // needs to be an integer to avoid scaling artifacts
#define ICON_SCALE 2
#define MASK_PADDING_FACTOR 0.005
#define HEALTH_ICON_PADDING 20
#define NAIL_ICON_PADDING 4

#define MASK_OPENING_SPEED 500

#define TIME_FONT_SIZE 40


typedef enum {
    NO_SCENE,
    TITLE,
    GAMEPLAY,
    NEXT_ROUND,
    CLOSE_GAME
} Scene;

enum {
    // gameplay
    MASK_TYPE_COUNT = 4,
    MAX_EVIL_MASKS = 4,
    MAX_TOTAL_MASKS = 14,
    MAX_ROUNDS = 20,
    MAX_HEALTH = 5,
    MAX_NAILS = 10,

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
    Texture2D hiddenMask;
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
} MaskId;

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
    ROUND_STATE_NAIL_MASKS,
    ROUND_STATE_OPEN_MASKS,
    ROUND_STATE_GAME_OVER,
    ROUND_STATE_ROUND_END,
} RoundState;

typedef struct {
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
    int nails;
    int roundsWon;
    int score;
    MaskId evilMaskQueue[MAX_EVIL_MASKS];
    RoundContext roundCtx;
} GameContext;

typedef struct {
    int evilMaskCount;
    int nails;
    int duration;
    int totalMaskCount;
} RoundConfig;

extern Database database;
extern Config config;
extern const bool maskLayoutTable[MAX_TOTAL_MASKS][5][5];
extern const RoundConfig roundTable[MAX_ROUNDS];

void SetNextScene(Scene scene);

void LoadTitleScene(void);
void UpdateTitleScene(void);
void DrawTitleScene(void);

void LoadNextRoundScene(GameContext *gameCtx);
void DrawNextRoundScene(GameContext *gameCtx);
void UpdateNextRoundScene(GameContext *gameCtx);

void LoadGameplayScene(GameContext *gameCtx);
void UpdateGameplayScene(GameContext *ctx);
void CheckGameplaySceneMouseCollision(GameContext *gameCtx);
void DrawGameplayScene(GameContext *gameCtx);

void DrawTextCentered(const Rectangle bounds, int fontSize, Color color, const char *text);
void DrawTextRight(const Rectangle bounds, int fontSize, Color color, const char *text);

// masks
bool MaskIdEquals(const MaskId *a, const MaskId *b);
Rectangle GetMaskBounds(Vector2 *maskOrigin);
void DrawEvilMask(MaskInstance *mask, Vector2 origin, float maskWidth, float maskHeight);
void DrawMask(MaskInstance *mask, Vector2 origin, float maskWidth, float maskHeight);
void DrawQueueMask(Texture2D leftSprite, Texture2D rightSprite, Vector2 origin, int maskWidth, int maskHeight);
bool IsMaskInstanceValid(MaskInstance *mask, MaskInstance *maskArray, int maskCount, int maskIndex);

// icons
void DrawIcon(Texture2D sprite, Vector2 origin, float scale);


// timer
Timer CreateTimer();
void StartTimer(Timer *timer, double duration);
void StopTimer(Timer *timer);
bool IsTimerElapsed(Timer *timer);
bool IsTimerRunning(Timer *timer);
double TimerTimeLeft(Timer *timer);

#endif