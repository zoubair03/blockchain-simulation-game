#include "raylib.h"
#include "raymath.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

// --- Constants & Map Definitions ---
#define MAP_WIDTH 30
#define MAP_HEIGHT 15
#define TILE_SIZE 64
#define MAX_TRANSACTIONS 30
#define MAX_ENEMIES 10
#define MAX_LEVELS 5

// Tile IDs
#define TILE_AIR 0
#define TILE_TOP 1
#define TILE_CENTER 2
#define TILE_LEFT 3
#define TILE_RIGHT 4
#define TILE_COIN 5
#define TILE_SIDE_RIGHT 6
#define TILE_SIDE_LEFT 7
#define TILE_FLOATING 8
#define TILE_STATION 9

#define PLAYER_SCALE 4.0f
#define SPIDER_SCALE 3.0f

// Physics
#define GRAVITY 1800.0f
#define JUMP_FORCE -850.0f
#define MOVE_SPEED 350.0f

// Player Stats
#define PLAYER_MAX_HEALTH 100.0f
#define HIT_INVINCIBILITY 1.5f

// Hitbox Tuning
#define PLAYER_HITBOX_TOP_OFFSET  64.0f
#define PLAYER_HITBOX_BOTTOM_OFFSET 64.0f
#define PLAYER_HITBOX_HALF_WIDTH   26.0f

// Spider Hitbox
#define SPIDER_PHYS_WIDTH 40.0f
#define SPIDER_PHYS_HEIGHT 30.0f

// Colors
#define COL_NEON_GREEN (Color){ 57, 255, 20, 255 }
#define COL_CYBER_DARK (Color){ 10, 10, 20, 255 }
#define COL_ALERT_RED  (Color){ 230, 41, 55, 255 }
#define COL_GOLD       (Color){ 255, 203, 0, 255 }

typedef enum { TITLE, STORY, GAMEPLAY, PUZZLE, LEVEL_COMPLETE, ENDING, GAME_OVER } GameScreen;

typedef enum {
    ENEMY_PATROL,
    ENEMY_CHASER,
} EnemyType;

// --- THE ACTIVE MAP ---
int tilemap[MAP_HEIGHT][MAP_WIDTH];

// --- MAP DATABASE ---
int allMaps[MAX_LEVELS][MAP_HEIGHT][MAP_WIDTH] = {
    // LEVEL 1: Training Yard
    {
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,9,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8,8,8,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,8,8,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8,8,8,0,0,0,0},
        {0,0,0,0,0,0,0,0,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,8,8,8,0,0,0,0,0,0,0,0,0,0,8,8,8,8,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,1,1,3},
        {4,1,3,0,0,0,0,0,0,4,1,3,0,0,0,0,4,1,3,0,0,0,0,0,0,4,2,2,2,7},
        {6,2,2,1,1,1,1,1,1,2,2,2,1,1,1,1,2,2,2,1,1,1,1,1,1,2,2,2,2,7},
        {6,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,7},
        {6,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,7}
    },
    // LEVEL 2: The Pit
    {
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,9,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,8,8,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,8,8,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8,8,8,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {4,1,1,3,0,0,0,0,0,4,1,1,1,3,0,0,4,1,1,1,3,0,0,0,0,0,4,1,1,3},
        {6,2,2,7,0,0,0,0,0,6,2,2,2,7,0,0,6,2,2,2,7,0,0,0,0,0,6,2,2,7},
        {6,2,2,2,1,1,1,1,1,2,2,2,2,2,0,0,2,2,2,2,2,1,1,1,1,1,2,2,2,7},
        {6,2,2,2,2,2,2,2,2,2,2,2,2,2,0,0,2,2,2,2,2,2,2,2,2,2,2,2,2,7}
    },
    // LEVEL 3: The Staircase
    {
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,9},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8,8},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8,8,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8,8,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8,8,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8,8,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8,8,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8,8,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,8,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,8,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {4,1,3,0,0,0,0,0,0,4,1,1,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {6,2,7,0,0,0,0,0,0,6,2,2,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {6,2,2,1,1,1,1,1,1,2,2,2,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {6,2,2,2,2,2,2,2,2,2,2,2,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
    },
    // LEVEL 4: The Tunnel
    {
        {2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2},
        {2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2},
        {2,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,2},
        {2,2,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,6,2,2},
        {2,2,7,0,0,0,4,1,1,3,0,0,0,0,0,0,0,0,0,4,1,3,0,0,0,0,0,6,2,2},
        {2,2,7,0,0,0,6,2,2,7,0,0,8,0,8,0,0,0,0,6,2,7,0,0,0,0,0,6,2,2},
        {2,2,2,1,1,1,2,2,2,7,0,0,0,0,0,0,0,0,0,6,2,2,1,1,1,1,1,2,2,2},
        {2,2,2,2,2,2,2,2,2,7,0,0,0,9,0,0,0,0,0,6,2,2,2,2,2,2,2,2,2,2},
        {2,2,2,0,0,0,0,0,0,0,0,0,8,8,8,0,0,0,0,0,0,0,0,0,0,0,0,2,2,2},
        {2,2,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,6,2,2},
        {2,2,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,6,2,2},
        {2,2,2,1,1,3,0,0,0,4,1,1,1,3,0,0,4,1,1,1,1,3,0,0,0,4,1,2,2,2},
        {6,2,2,2,2,7,0,0,0,6,2,2,2,7,0,0,6,2,2,2,2,7,0,0,0,6,2,2,2,2},
        {6,2,2,2,2,2,1,1,1,2,2,2,2,2,1,1,2,2,2,2,2,2,1,1,1,2,2,2,2,2},
        {6,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2}
    },
    // LEVEL 5: Sky Islands
    {
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,9,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8,8,8,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8,8,8,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8,8,8,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,8,8,8,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {4,1,3,0,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {6,2,7,0,0,0,0,0,0,8,8,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {6,2,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {6,2,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
    }
};

// --- Structs ---
typedef struct {
    Texture2D spriteSheet;
    int columns;
    int rows;
    int frameWidth;
    int frameHeight;
    int currentFrame;
    int currentRow;
    float frameTime;
    float timer;
} Animation;

typedef struct {
    Vector2 position;
    Vector2 velocity;
    float speed;
    Animation anim;
    bool moving;
    bool facingLeft;
    bool isGrounded;
    int pendingTx;
    int blocksMined;
    int totalLevelTx;
    int currentLevel;
    float health;
    float maxHealth;
    float invincibilityTimer;

    // Puzzle
    float pCursorX;
    float pCursorSpeed;
    float pTargetStart;
    float pTargetWidth;
    bool pIsMining;
    bool pSuccess;
    char pStatusMsg[64];
    char currentHashStr[33];

    // Message Timer
    float showMsgTimer;
    char screenMessage[64];
} Player;

typedef struct {
    Vector2 position;
    bool active;
    float floatOffset;
} Transaction;

typedef struct {
    Vector2 position;
    Vector2 velocity;
    float moveSpeed;
    int direction;
    bool active;
    bool isGrounded;
    EnemyType type;
    int damage;
    int animRow;
} Enemy;

typedef struct {
    Texture2D top;
    Texture2D left;
    Texture2D right;
    Texture2D coinTile;
    Texture2D center;
    Texture2D side_left;
    Texture2D side_right;
    Texture2D floating;
    Texture2D station;
} TileSet;

// --- Function Prototypes ---
void UpdatePlayer(Player *player, float dt);
bool IsSolid(float x, float y);
void DrawTilemap(TileSet tiles);
void DrawPlayer(Player *player, bool debugMode);
void InitTransactions(Transaction txs[], int max);
void UpdateDrawTransactions(Transaction txs[], int max, Player *player, Texture2D txTexture, bool debugMode);
void UpdateStationLogic(Player *player, float dt);
void InitEnemies(Enemy enemies[], int max);
void SpawnEnemiesForLevel(Enemy enemies[], int max, int level);
void UpdateDrawEnemies(Enemy enemies[], int max, Player *player, Texture2D spiderTexture, float dt);
void ResetGame(Player *player, Transaction txs[], int maxTx, Enemy enemies[], int maxEnemies);
void GenerateRandomHash(char *buffer, int length);
void DrawCyberHUD(Player *player);
void DrawCyberBox(Rectangle rect, Color color, const char* text);

// --- Main ---
int main(void) {
    const int screenWidth = 1280;
    const int screenHeight = 720;

    InitWindow(screenWidth, screenHeight, "Protocol: Zero Trust");

    Camera2D camera = { 0 };
    camera.offset = (Vector2){ screenWidth / 2.0f, screenHeight / 2.0f };
    camera.rotation = 0.0f;
    camera.zoom = 1.2f;

    Player player = { 0 };

    TileSet tiles;
    player.anim.spriteSheet = LoadTexture("../assets/YellowMiner.png");
    Texture2D txTexture = LoadTexture("../assets/Card.png");
    Texture2D spiderTexture = LoadTexture("../assets/Cave Spider Spritesheet.png");
    Texture2D backgroundTexture = LoadTexture("../assets/factory_bg.png");

    tiles.top = LoadTexture("../assets/tiles/IndustrialTile_05.png");
    tiles.left   = LoadTexture("../assets/tiles/IndustrialTile_06.png");
    tiles.right  = LoadTexture("../assets/tiles/IndustrialTile_04.png");
    tiles.side_right = LoadTexture("../assets/tiles/IndustrialTile_13.png");
    tiles.side_left = LoadTexture("../assets/tiles/IndustrialTile_15.png");
    tiles.center = LoadTexture("../assets/tiles/IndustrialTile_14.png");
    tiles.floating = LoadTexture("../assets/tiles/IndustrialTile_18.png");
    tiles.station = LoadTexture("../assets/Screen2.png");
    tiles.coinTile = LoadTexture("../assets/Card.png");

    if (player.anim.spriteSheet.id != 0) {
        player.anim.columns = 4; player.anim.rows = 7;
        player.anim.frameWidth = player.anim.spriteSheet.width / player.anim.columns;
        player.anim.frameHeight = player.anim.spriteSheet.height / player.anim.rows;
    }
    player.anim.frameTime = 0.12f;

    Transaction transactions[MAX_TRANSACTIONS];
    Enemy enemies[MAX_ENEMIES];

    player.currentLevel = 1;
    ResetGame(&player, transactions, MAX_TRANSACTIONS, enemies, MAX_ENEMIES);

    bool debugMode = false;
    GameScreen currentScreen = TITLE;

    SetTargetFPS(60);

    // --- Game Loop ---
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        if (IsKeyPressed(KEY_H)) debugMode = !debugMode;

        switch(currentScreen) {
            case TITLE:
            {
                if (IsKeyPressed(KEY_ENTER)) {
                    player.currentLevel = 1;
                    ResetGame(&player, transactions, MAX_TRANSACTIONS, enemies, MAX_ENEMIES);
                    currentScreen = STORY;
                }
                BeginDrawing();
                 if (backgroundTexture.id != 0) {
                    DrawTexturePro(backgroundTexture, (Rectangle){0,0,backgroundTexture.width, backgroundTexture.height}, (Rectangle){0,0,screenWidth, screenHeight}, (Vector2){0,0}, 0.0f, DARKGRAY);
                } else {
                     ClearBackground(COL_CYBER_DARK);
                }

                // Pulsing Text Effect
                float alpha = (sinf(GetTime() * 3.0f) + 1.0f) / 2.0f;

                DrawText("PROTOCOL: ZERO TRUST", screenWidth/2 - MeasureText("PROTOCOL: ZERO TRUST", 50)/2, screenHeight/3, 50, COL_NEON_GREEN);
                DrawText("SECURE THE BLOCKCHAIN", screenWidth/2 - MeasureText("SECURE THE BLOCKCHAIN", 20)/2, screenHeight/3 + 60, 20, WHITE);

                Color flashColor = GREEN;
                flashColor.a = (unsigned char)(alpha * 255);
                DrawText("PRESS [ENTER] TO INITIALIZE", screenWidth/2 - MeasureText("PRESS [ENTER] TO INITIALIZE", 30)/2, screenHeight - 150, 30, flashColor);
                EndDrawing();
                break;
            }

            case STORY:
            {
                if (IsKeyPressed(KEY_ENTER)) {
                    currentScreen = GAMEPLAY;
                }
                BeginDrawing();
                 if (backgroundTexture.id != 0) {
                    DrawTexturePro(backgroundTexture, (Rectangle){0,0,backgroundTexture.width, backgroundTexture.height}, (Rectangle){0,0,screenWidth, screenHeight}, (Vector2){0,0}, 0.0f, DARKGRAY);
                } else {
                     ClearBackground(COL_CYBER_DARK);
                }

                // Story Box
                DrawRectangle(100, 100, screenWidth - 200, screenHeight - 200, (Color){0,0,0,200});
                DrawRectangleLines(100, 100, screenWidth - 200, screenHeight - 200, COL_NEON_GREEN);

                char levelTitle[50];
                sprintf(levelTitle, "MISSION: SECTOR %d", player.currentLevel);
                DrawText(levelTitle, screenWidth/2 - MeasureText(levelTitle, 40)/2, 150, 40, GOLD);

                const char* desc = "";
                const char* threat = "";
                if (player.currentLevel == 1) { desc = "Training Sector. Systems Normal."; threat = "Threats: Minimal."; }
                else if (player.currentLevel == 2) { desc = "The Pit. Gravity anomalies detected."; threat = "Threats: Cave Spiders Detected."; }
                else if (player.currentLevel == 3) { desc = "The Staircase. Verticality required."; threat = "Threats: Spiders on patrol."; }
                else if (player.currentLevel == 4) { desc = "The Tunnel. Claustrophobic conditions."; threat = "Threats: High Density."; }
                else { desc = "Sky Islands. Critical Data Center."; threat = "Threats: EXTREME."; }

                DrawText(desc, screenWidth/2 - MeasureText(desc, 25)/2, 250, 25, WHITE);
                DrawText(threat, screenWidth/2 - MeasureText(threat, 25)/2, 300, 25, COL_ALERT_RED);

                DrawText("OBJECTIVE: COLLECT ALL TRANSACTIONS PACKETS", screenWidth/2 - MeasureText("OBJECTIVE: COLLECT ALL TRANSACTIONS PACKETS", 20)/2, 400, 20, COL_NEON_GREEN);
                DrawText("PRESS [ENTER] TO DEPLOY", screenWidth/2 - MeasureText("PRESS [ENTER] TO DEPLOY", 25)/2, 550, 25, GREEN);
                EndDrawing();
                break;
            }

            case GAMEPLAY:
            {
                UpdatePlayer(&player, dt);
                UpdateStationLogic(&player, dt);

                if (player.health <= 0) currentScreen = GAME_OVER;

                if (player.pIsMining) {
                    currentScreen = PUZZLE;
                }

                camera.target.x += (player.position.x - camera.target.x) * 0.1f;
                camera.target.y += (player.position.y - camera.target.y) * 0.1f;
                if (camera.target.y > (MAP_HEIGHT * TILE_SIZE) - screenHeight/2)
                    camera.target.y = (MAP_HEIGHT * TILE_SIZE) - screenHeight/2;

                BeginDrawing();
                    ClearBackground((Color){25, 25, 40, 255});

                    if (backgroundTexture.id != 0) {
                        Rectangle sourceRec = {0.0f, 0.0f, (float)backgroundTexture.width, (float)backgroundTexture.height};
                        Rectangle destRec = {0.0f, 0.0f, (float)screenWidth, (float)screenHeight};
                        DrawTexturePro(backgroundTexture, sourceRec, destRec, (Vector2){0,0}, 0.0f, WHITE);
                    }

                    BeginMode2D(camera);
                        DrawTilemap(tiles);
                        UpdateDrawTransactions(transactions, MAX_TRANSACTIONS, &player, txTexture, debugMode);
                        UpdateDrawEnemies(enemies, MAX_ENEMIES, &player, spiderTexture, dt);
                        DrawPlayer(&player, debugMode);
                    EndMode2D();

                    DrawCyberHUD(&player);

                    if (debugMode) DrawText("DEBUG MODE", 20, 150, 20, RED);
                EndDrawing();
                break;
            }

            case PUZZLE:
            {
                if (player.pIsMining) {
                    player.pCursorX += player.pCursorSpeed * dt;
                    if (player.pCursorX >= 1.0f || player.pCursorX <= 0.0f) player.pCursorSpeed *= -1;
                    GenerateRandomHash(player.currentHashStr, 32);

                    if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER)) {
                        player.pIsMining = false;
                        if (player.pCursorX >= player.pTargetStart &&
                            player.pCursorX <= (player.pTargetStart + player.pTargetWidth)) {
                            player.pSuccess = true;
                            sprintf(player.pStatusMsg, "SUCCESS! BLOCK VALIDATED.");
                        } else {
                            player.pSuccess = false;
                            sprintf(player.pStatusMsg, "FAILED! REBOOTING HASH...");
                        }
                    }
                } else {
                    if (player.pSuccess) {
                        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) currentScreen = LEVEL_COMPLETE;
                    } else {
                        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
                            player.pCursorX = 0.0f;
                            player.pIsMining = true;
                        }
                    }
                }

                BeginDrawing();
                 if (backgroundTexture.id != 0) {
                    DrawTexturePro(backgroundTexture, (Rectangle){0,0,backgroundTexture.width, backgroundTexture.height}, (Rectangle){0,0,screenWidth, screenHeight}, (Vector2){0,0}, 0.0f, DARKGRAY);
                } else {
                     ClearBackground(COL_CYBER_DARK);
                }

                // Cyber Box for Puzzle
                int boxW = 800; int boxH = 400;
                DrawCyberBox((Rectangle){screenWidth/2 - boxW/2, screenHeight/2 - boxH/2, boxW, boxH}, COL_GOLD, "PROOF OF WORK: MINING");

                // Processing Effect
                if (player.pIsMining) {
                    DrawText("CALCULATING NONCE...", screenWidth/2 - MeasureText("CALCULATING NONCE...", 20)/2, screenHeight/2 - 120, 20, COL_NEON_GREEN);
                }

                // Bar drawing
                int barW = 600; int barH = 60;
                int barX = screenWidth/2 - barW/2; int barY = screenHeight/2 - 30;

                // Bar Container
                DrawRectangleLinesEx((Rectangle){barX-5, barY-5, barW+10, barH+10}, 2, WHITE);
                DrawRectangle(barX, barY, barW, barH, DARKGRAY);

                // Target Zone
                DrawRectangle(barX + (int)(player.pTargetStart * barW), barY, (int)(player.pTargetWidth * barW), barH, GREEN);

                // Cursor
                DrawRectangle(barX + (int)(player.pCursorX * barW) - 2, barY - 10, 4, barH + 20, RED);

                // Hash Text
                DrawText(player.currentHashStr, screenWidth/2 - MeasureText(player.currentHashStr, 25)/2, barY + 80, 25, LIGHTGRAY);

                // Status Text
                Color statusColor = WHITE;
                if (!player.pIsMining) statusColor = player.pSuccess ? GREEN : RED;
                DrawText(player.pStatusMsg, screenWidth/2 - MeasureText(player.pStatusMsg, 20)/2, barY + 120, 20, statusColor);

                if (!player.pIsMining && !player.pSuccess) {
                     DrawText("PRESS [SPACE] TO RETRY", screenWidth/2 - MeasureText("PRESS [SPACE] TO RETRY", 20)/2, barY + 150, 20, WHITE);
                } else if (!player.pIsMining && player.pSuccess) {
                     DrawText("PRESS [SPACE] TO CONTINUE", screenWidth/2 - MeasureText("PRESS [SPACE] TO CONTINUE", 20)/2, barY + 150, 20, WHITE);
                } else {
                     DrawText("PRESS [SPACE] TO LOCK", screenWidth/2 - MeasureText("PRESS [SPACE] TO LOCK", 20)/2, barY + 150, 20, WHITE);
                }

                EndDrawing();
                break;
            }

            case LEVEL_COMPLETE:
            {
                if (IsKeyPressed(KEY_ENTER)) {
                    player.currentLevel++;
                    if (player.currentLevel > MAX_LEVELS) currentScreen = ENDING;
                    else {
                        ResetGame(&player, transactions, MAX_TRANSACTIONS, enemies, MAX_ENEMIES);
                        currentScreen = STORY;
                    }
                }
                BeginDrawing();
                // Draw Green Tinted Background
                if (backgroundTexture.id != 0) {
                    DrawTexturePro(backgroundTexture, (Rectangle){0,0,backgroundTexture.width, backgroundTexture.height}, (Rectangle){0,0,screenWidth, screenHeight}, (Vector2){0,0}, 0.0f, GREEN);
                } else {
                    ClearBackground(DARKGREEN);
                }

                DrawRectangle(0, 0, screenWidth, screenHeight, (Color){0,0,0,200}); // Dim overlay

                // Success Box
                int boxW = 600; int boxH = 300;
                DrawCyberBox((Rectangle){screenWidth/2 - boxW/2, screenHeight/2 - boxH/2, boxW, boxH}, COL_NEON_GREEN, "SYSTEM UPDATE");

                DrawText("SECTOR CLEARED!", screenWidth/2 - MeasureText("SECTOR CLEARED!", 40)/2, screenHeight/2 - 80, 40, COL_NEON_GREEN);

                char hashMsg[60];
                sprintf(hashMsg, "HASH ACCEPTED: %s", "0x3A...F9"); // Simplified or use player hash
                DrawText(hashMsg, screenWidth/2 - MeasureText(hashMsg, 20)/2, screenHeight/2, 20, WHITE);

                // Blinking Text
                if ((int)(GetTime() * 2) % 2 == 0) {
                    DrawText("PRESS [ENTER] TO CONTINUE", screenWidth/2 - MeasureText("PRESS [ENTER] TO CONTINUE", 25)/2, screenHeight/2 + 80, 25, WHITE);
                }
                EndDrawing();
                break;
            }

            case GAME_OVER:
            {
                if (IsKeyPressed(KEY_ENTER)) {
                    player.currentLevel = 1;
                    ResetGame(&player, transactions, MAX_TRANSACTIONS, enemies, MAX_ENEMIES);
                    currentScreen = TITLE;
                }
                BeginDrawing();
                // Draw Red Tinted Background
                if (backgroundTexture.id != 0) {
                    DrawTexturePro(backgroundTexture, (Rectangle){0,0,backgroundTexture.width, backgroundTexture.height}, (Rectangle){0,0,screenWidth, screenHeight}, (Vector2){0,0}, 0.0f, RED);
                } else {
                    ClearBackground(MAROON);
                }
                DrawRectangle(0, 0, screenWidth, screenHeight, (Color){0,0,0,200}); // Dim overlay

                // Fail Box
                int boxW = 600; int boxH = 300;
                DrawCyberBox((Rectangle){screenWidth/2 - boxW/2, screenHeight/2 - boxH/2, boxW, boxH}, RED, "CRITICAL ERROR");

                DrawText("SYSTEM CRITICAL: AGENT LOST", screenWidth/2 - MeasureText("SYSTEM CRITICAL: AGENT LOST", 30)/2, screenHeight/2 - 50, 30, RED);

                if ((int)(GetTime() * 2) % 2 == 0) {
                    DrawText("PRESS [ENTER] TO RESTART", screenWidth/2 - MeasureText("PRESS [ENTER] TO RESTART", 20)/2, screenHeight/2 + 50, 20, WHITE);
                }
                EndDrawing();
                break;
            }

            case ENDING:
            {
                if (IsKeyPressed(KEY_ENTER)) currentScreen = TITLE;
                BeginDrawing();
                ClearBackground(BLACK);

                DrawText("NETWORK SECURED", screenWidth/2 - MeasureText("NETWORK SECURED", 40)/2, screenHeight/2 - 50, 40, GOLD);
                DrawText("ALL TRANSACTIONS VERIFIED", screenWidth/2 - MeasureText("ALL TRANSACTIONS VERIFIED", 20)/2, screenHeight/2 + 10, 20, WHITE);

                DrawText("PRESS [ENTER] TO RESTART", screenWidth/2 - MeasureText("PRESS [ENTER] TO RESTART", 20)/2, screenHeight - 100, 20, LIGHTGRAY);
                EndDrawing();
                break;
            }
        }
    }

    UnloadTexture(player.anim.spriteSheet);
    UnloadTexture(tiles.coinTile);
    UnloadTexture(tiles.center);
    UnloadTexture(tiles.station);
    UnloadTexture(txTexture);
    UnloadTexture(spiderTexture);
    UnloadTexture(backgroundTexture);
    CloseWindow();

    return 0;
}

// --- Helper Functions ---

// Draws a sleek Cyberpunk style box for UI elements
void DrawCyberBox(Rectangle rect, Color color, const char* text) {
    DrawRectangleRec(rect, (Color){0, 0, 0, 200}); // Semi-transparent black background
    DrawRectangleLinesEx(rect, 2, color); // Colored Border

    // Little decorative corners
    DrawRectangle(rect.x, rect.y, 5, 5, color);
    DrawRectangle(rect.x + rect.width - 5, rect.y + rect.height - 5, 5, 5, color);
    DrawRectangle(rect.x + rect.width - 5, rect.y, 5, 5, color);
    DrawRectangle(rect.x, rect.y + rect.height - 5, 5, 5, color);

    // Text inside
    if (text) {
        DrawText(text, rect.x + 10, rect.y + 10, 20, WHITE);
    }
}

void DrawCyberHUD(Player *player) {
    // 1. Health Bar Area
    Rectangle hpBox = {20, 20, 300, 50};
    DrawCyberBox(hpBox, (player->health < 30) ? RED : COL_NEON_GREEN, NULL);

    DrawText("INTEGRITY : ", 30, 35, 20, WHITE);

    // HP Bar Fill
    float healthPct = player->health / player->maxHealth;
    if (healthPct < 0) healthPct = 0;
    DrawRectangle(170, 35, (int)(120 * healthPct), 20, (player->health < 30) ? RED : COL_NEON_GREEN);

    // 2. Collection Status
    Rectangle statBox = {20, 80, 300, 50};
    DrawCyberBox(statBox, GOLD, NULL);
    char statText[50];
    int totalHeld = player->pendingTx + player->blocksMined;
    sprintf(statText, "TRANSACTIONS : %d / %d", totalHeld, player->totalLevelTx);
    DrawText(statText, 30, 95, 20, GOLD);

    // 3. Status Message Overlay (Center Screen)
    if (player->showMsgTimer > 0.0f) {
        player->showMsgTimer -= GetFrameTime();
        int textW = MeasureText(player->screenMessage, 30);
        DrawRectangle(GetScreenWidth()/2 - textW/2 - 10, GetScreenHeight()/2 - 100, textW + 20, 40, BLACK);
        DrawText(player->screenMessage, GetScreenWidth()/2 - textW/2, GetScreenHeight()/2 - 95, 30, RED);
    }
}

void GenerateRandomHash(char *buffer, int length) {
    const char hex[] = "0123456789ABCDEF";
    for(int i=0; i<length; i++) buffer[i] = hex[GetRandomValue(0, 15)];
    buffer[length] = '\0';
}

void ResetGame(Player *player, Transaction txs[], int maxTx, Enemy enemies[], int maxEnemies) {
    player->position = (Vector2){ 200.0f, 600.0f };
    player->velocity = (Vector2){ 0.0f, 0.0f };
    player->speed = MOVE_SPEED;
    player->isGrounded = false;
    player->pendingTx = 0;
    player->blocksMined = 0;
    player->facingLeft = false;
    player->maxHealth = PLAYER_MAX_HEALTH;
    player->health = PLAYER_MAX_HEALTH;
    player->invincibilityTimer = 0.0f;
    player->pIsMining = false;
    player->showMsgTimer = 0.0f;

    // --- LOAD MAP DATA ---
    int levelIndex = player->currentLevel - 1;
    if (levelIndex < 0) levelIndex = 0;
    if (levelIndex >= MAX_LEVELS) levelIndex = MAX_LEVELS - 1;

    // Copy map data
    for(int y=0; y<MAP_HEIGHT; y++) {
        for(int x=0; x<MAP_WIDTH; x++) {
            tilemap[y][x] = allMaps[levelIndex][y][x];
        }
    }

    // --- COUNT TOTAL COINS FOR THIS LEVEL ---
    player->totalLevelTx = 0;
    for(int y=0; y<MAP_HEIGHT; y++) {
        for(int x=0; x<MAP_WIDTH; x++) {
            if (tilemap[y][x] == TILE_COIN) {
                player->totalLevelTx++;
            }
        }
    }

    GenerateRandomHash(player->currentHashStr, 32);
    InitTransactions(txs, maxTx);

    int actualCoins = 0;
    for(int i=0; i<maxTx; i++) {
        if(txs[i].active) actualCoins++;
    }
    player->totalLevelTx = actualCoins;

    SpawnEnemiesForLevel(enemies, maxEnemies, player->currentLevel);
}

void InitEnemies(Enemy enemies[], int max) {
    for (int i = 0; i < max; i++) enemies[i].active = false;
}

void SpawnEnemiesForLevel(Enemy enemies[], int max, int level) {
    InitEnemies(enemies, max);

    int enemiesToSpawn = level + 1;
    if (enemiesToSpawn > max) enemiesToSpawn = max;
    int count = 0;

    for (int y = 1; y < MAP_HEIGHT; y++) {
        for (int x = 1; x < MAP_WIDTH - 1; x++) {
            bool isFloor = IsSolid(x * TILE_SIZE, y * TILE_SIZE);
            bool isSpaceAbove = !IsSolid(x * TILE_SIZE, (y-1) * TILE_SIZE);

            if (isFloor && isSpaceAbove) {
                if (count < enemiesToSpawn && (x * y + level) % 7 == 0) {
                    enemies[count].active = true;
                    enemies[count].position = (Vector2){ x * TILE_SIZE + 16, (y-1) * TILE_SIZE + 10 };
                    enemies[count].velocity = (Vector2){0,0};
                    enemies[count].direction = (count % 2 == 0) ? 1 : -1;
                    enemies[count].isGrounded = false;
                    enemies[count].type = ENEMY_PATROL;
                    enemies[count].animRow = 0;

                    float speedBase = 80.0f;
                    if (level > 1) speedBase += (level * 15.0f);
                    enemies[count].moveSpeed = speedBase;
                    enemies[count].damage = 10 + (level * 5);
                    count++;
                }
            }
        }
    }
}

void UpdateDrawEnemies(Enemy enemies[], int max, Player *player, Texture2D spiderTexture, float dt) {
    float pScaledW = player->anim.frameWidth * PLAYER_SCALE;
    float pScaledH = player->anim.frameHeight * PLAYER_SCALE;
    Vector2 playerCenter = {
        player->position.x + pScaledW / 2.0f,
        player->position.y + pScaledH / 2.0f
    };

    for (int i = 0; i < max; i++) {
        Enemy *e = &enemies[i];
        if (!e->active) continue;

        float distToPlayer = Vector2Distance(e->position, player->position);
        float visionRange = 300.0f;
        float targetXSpeed = 0;

        if (distToPlayer < visionRange) {
            e->type = ENEMY_CHASER;
            e->animRow = 2;

            float xDiff = player->position.x - e->position.x;
            if (fabs(xDiff) > 10.0f) {
                e->direction = (xDiff > 0) ? 1 : -1;
                targetXSpeed = (e->moveSpeed + 40.0f) * e->direction;
            } else {
                targetXSpeed = 0;
            }
        } else {
            e->type = ENEMY_PATROL;
            e->animRow = 0;
            targetXSpeed = e->moveSpeed * e->direction;

            if (e->isGrounded) {
                float checkX = e->position.x + (e->direction * (SPIDER_PHYS_WIDTH/2 + 20));
                if (IsSolid(checkX, e->position.y + SPIDER_PHYS_HEIGHT/2)) {
                     e->direction *= -1;
                     targetXSpeed = e->moveSpeed * e->direction;
                }
                Vector2 ledgeProbe = {
                    e->position.x + (e->direction * SPIDER_PHYS_WIDTH),
                    e->position.y + SPIDER_PHYS_HEIGHT + 5
                };
                if (!IsSolid(ledgeProbe.x, ledgeProbe.y)) {
                    e->direction *= -1;
                    targetXSpeed = e->moveSpeed * e->direction;
                }
            }
        }

        e->velocity.x = targetXSpeed;
        e->velocity.y += GRAVITY * dt;

        float pendingX = e->position.x + e->velocity.x * dt;
        float wallProbeX;
        if (e->direction > 0) wallProbeX = pendingX + SPIDER_PHYS_WIDTH + 2.0f;
        else wallProbeX = pendingX - 2.0f;

        bool wallHitTop = IsSolid(wallProbeX, e->position.y + 10);
        bool wallHitBot = IsSolid(wallProbeX, e->position.y + SPIDER_PHYS_HEIGHT - 5);
        bool hitWall = wallHitTop || wallHitBot;

        bool aboutToFall = false;
        if (e->type == ENEMY_PATROL && e->isGrounded) {
            float ledgeProbeX = (e->direction > 0) ? (pendingX + SPIDER_PHYS_WIDTH) : pendingX;
            if (!IsSolid(ledgeProbeX, e->position.y + SPIDER_PHYS_HEIGHT + 10)) {
                aboutToFall = true;
            }
        }

        if (hitWall || aboutToFall) {
            if (e->type == ENEMY_PATROL) e->direction *= -1;
        } else {
            e->position.x = pendingX;
        }

        if (e->position.x < TILE_SIZE) e->position.x = TILE_SIZE;
        if (e->position.x > (MAP_WIDTH-1)*TILE_SIZE - SPIDER_PHYS_WIDTH) e->position.x = (MAP_WIDTH-1)*TILE_SIZE - SPIDER_PHYS_WIDTH;

        float nextY = e->position.y + e->velocity.y * dt;
        float feetY = nextY + SPIDER_PHYS_HEIGHT;

        if (e->velocity.y >= 0) {
            if (IsSolid(e->position.x + 10, feetY) || IsSolid(e->position.x + SPIDER_PHYS_WIDTH - 10, feetY)) {
                e->position.y = (floorf(feetY / TILE_SIZE) * TILE_SIZE) - SPIDER_PHYS_HEIGHT;
                e->velocity.y = 0;
                e->isGrounded = true;
            } else {
                e->position.y = nextY;
                e->isGrounded = false;
            }
        } else {
            e->position.y = nextY;
            e->isGrounded = false;
        }

        if (spiderTexture.id != 0) {
            int frames = 6;
            int currentFrame = (int)(GetTime() * 10.0f) % frames;
            float frameW = spiderTexture.width / 6.0f;
            float frameH = spiderTexture.height / 5.0f;

            Rectangle source = {
                currentFrame * frameW,
                e->animRow * frameH,
                (e->direction == -1) ? -frameW : frameW,
                frameH
            };

            float drawY = (e->position.y + SPIDER_PHYS_HEIGHT) - (frameH * SPIDER_SCALE);
            float drawX = e->position.x - (frameW * SPIDER_SCALE - SPIDER_PHYS_WIDTH)/2;

            Rectangle dest = {drawX, drawY, frameW * SPIDER_SCALE, frameH * SPIDER_SCALE};
            DrawTexturePro(spiderTexture, source, dest, (Vector2){0,0}, 0.0f, WHITE);
        } else {
            DrawRectangle(e->position.x, e->position.y, SPIDER_PHYS_WIDTH, SPIDER_PHYS_HEIGHT, RED);
        }

        Vector2 spiderCenter = {
            e->position.x + SPIDER_PHYS_WIDTH/2,
            e->position.y + SPIDER_PHYS_HEIGHT/2
        };

        if (CheckCollisionCircles(playerCenter, 35.0f, spiderCenter, 35.0f)) {
            if (player->invincibilityTimer <= 0.0f) {
                player->health -= e->damage;
                player->invincibilityTimer = HIT_INVINCIBILITY;
                player->velocity.y = -400;
                int knockDir = (player->position.x < e->position.x) ? -1 : 1;
                player->velocity.x = 500 * knockDir;
            }
        }
    }
}

bool IsSolid(float x, float y) {
    int gridX = (int)(x / TILE_SIZE);
    int gridY = (int)(y / TILE_SIZE);
    if (gridX < 0 || gridX >= MAP_WIDTH || gridY < 0 || gridY >= MAP_HEIGHT) return false;
    int tile = tilemap[gridY][gridX];
    return (tile == TILE_CENTER || tile == TILE_LEFT || tile == TILE_RIGHT ||
            tile == TILE_TOP || tile == TILE_SIDE_LEFT || tile == TILE_SIDE_RIGHT ||
            tile == TILE_FLOATING);
}

void UpdatePlayer(Player *player, float dt) {
    if (player->invincibilityTimer > 0.0f) player->invincibilityTimer -= dt;

    float scaledWidth  = player->anim.frameWidth * PLAYER_SCALE;
    float scaledHeight = player->anim.frameHeight * PLAYER_SCALE;
    const float centerOffset  = scaledWidth / 2.0f;
    const float sideWidth     = PLAYER_HITBOX_HALF_WIDTH;
    const float topOffset     = PLAYER_HITBOX_TOP_OFFSET;
    const float bottomOffset  = PLAYER_HITBOX_BOTTOM_OFFSET;

    float hitTop    = player->position.y + topOffset;
    float hitBottom = player->position.y + scaledHeight - bottomOffset;

    float moveInput = 0.0f;
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  moveInput = -1.0f;
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) moveInput = 1.0f;

    player->velocity.x = moveInput * player->speed;
    float nextX = player->position.x + player->velocity.x * dt;
    float nextHitLeft  = nextX + centerOffset - sideWidth;
    float nextHitRight = nextX + centerOffset + sideWidth;

    int topTile    = (int)(hitTop / TILE_SIZE);
    int bottomTile = (int)((hitBottom - 4.0f) / TILE_SIZE);
    bool hitWall = false;

    if (player->velocity.x > 0.0f) {
        float testX = nextHitRight;
        int tileX = (int)(testX / TILE_SIZE);
        for (int ty = topTile; ty <= bottomTile; ty++) {
            if (IsSolid((float)tileX * TILE_SIZE + 1.0f, (float)ty * TILE_SIZE + 1.0f)) {
                float tileWorldLeft   = (float)tileX * TILE_SIZE;
                player->position.x    = tileWorldLeft - centerOffset - sideWidth;
                player->velocity.x    = 0.0f;
                hitWall               = true;
                break;
            }
        }
    } else if (player->velocity.x < 0.0f) {
        float testX = nextHitLeft;
        int tileX = (int)(testX / TILE_SIZE);
        for (int ty = topTile; ty <= bottomTile; ty++) {
            if (IsSolid((float)tileX * TILE_SIZE + 1.0f, (float)ty * TILE_SIZE + 1.0f)) {
                float tileWorldRight  = (float)(tileX * TILE_SIZE + TILE_SIZE);
                player->position.x    = tileWorldRight - centerOffset + sideWidth;
                player->velocity.x    = 0.0f;
                hitWall               = true;
                break;
            }
        }
    }
    if (!hitWall) player->position.x = nextX;

    if (IsKeyPressed(KEY_SPACE) && player->isGrounded) {
        player->velocity.y = JUMP_FORCE;
        player->isGrounded = false;
    }

    player->velocity.y += GRAVITY * dt;
    float nextY = player->position.y + player->velocity.y * dt;
    player->isGrounded = false;

    float nextHitTop    = nextY + topOffset;
    float nextHitBottom = nextY + scaledHeight - bottomOffset;
    float sweepLeft  = player->position.x + centerOffset - sideWidth;
    float sweepRight = player->position.x + centerOffset + sideWidth;
    int leftTile  = (int)(sweepLeft / TILE_SIZE);
    int rightTile = (int)((sweepRight - 1.0f) / TILE_SIZE);

    if (player->velocity.y > 0.0f) {
        float feetY = nextHitBottom;
        int row     = (int)(feetY / TILE_SIZE);
        bool hitFloor = false;
        for (int tx = leftTile; tx <= rightTile; tx++) {
            if (IsSolid((float)tx * TILE_SIZE + 1.0f, (float)row * TILE_SIZE + 1.0f)) {
                hitFloor = true; break;
            }
        }
        if (hitFloor) {
            player->velocity.y = 0.0f;
            player->isGrounded = true;
            float tileTopY = (float)row * TILE_SIZE;
            player->position.y = tileTopY - scaledHeight + bottomOffset;
        } else {
            player->position.y = nextY;
        }
    } else if (player->velocity.y < 0.0f) {
        float headY = nextHitTop;
        int row     = (int)(headY / TILE_SIZE);
        bool hitCeil = false;
        for (int tx = leftTile; tx <= rightTile; tx++) {
            if (IsSolid((float)tx * TILE_SIZE + 1.0f, (float)row * TILE_SIZE + 1.0f)) {
                hitCeil = true; break;
            }
        }
        if (hitCeil) {
            player->velocity.y = 0.0f;
            float tileBottomY = (float)(row * TILE_SIZE + TILE_SIZE);
            player->position.y = tileBottomY - topOffset;
        } else {
            player->position.y = nextY;
        }
    } else {
        player->position.y = nextY;
    }

    if (player->position.y > (MAP_HEIGHT * TILE_SIZE) + 200.0f) {
        player->position = (Vector2){ 200.0f, 400.0f };
        player->velocity = (Vector2){ 0.0f, 0.0f };
    }

    player->moving = (fabsf(player->velocity.x) > 10.0f);
    if (player->velocity.x > 0.0f) player->facingLeft = false;
    if (player->velocity.x < 0.0f) player->facingLeft = true;

    if (!player->isGrounded) player->anim.currentRow = 2;
    else if (player->moving) player->anim.currentRow = 2;
    else player->anim.currentRow = 0;

    player->anim.timer += dt;
    if (player->anim.timer >= player->anim.frameTime) {
        player->anim.timer = 0.0f;
        player->anim.currentFrame++;
        if (player->anim.currentFrame >= player->anim.columns) {
            player->anim.currentFrame = 0;
        }
    }
}

void DrawPlayer(Player *player, bool debugMode) {
    if (player->invincibilityTimer > 0.0f) {
        if (((int)(GetTime() * 20) % 2) == 0) return;
    }

    float width = (float)player->anim.frameWidth;
    if (player->facingLeft) width = -width;

    Rectangle src = {
        (float)player->anim.currentFrame * player->anim.frameWidth,
        (float)player->anim.currentRow * player->anim.frameHeight,
        width,
        (float)player->anim.frameHeight
    };

    Rectangle dest = {
        player->position.x,
        player->position.y,
        player->anim.frameWidth * PLAYER_SCALE,
        player->anim.frameHeight * PLAYER_SCALE
    };

    DrawTexturePro(player->anim.spriteSheet, src, dest, (Vector2){0,0}, 0.0f, WHITE);

    if (debugMode) {
        float scaledWidth  = player->anim.frameWidth * PLAYER_SCALE;
        float scaledHeight = player->anim.frameHeight * PLAYER_SCALE;
        float centerOffset = scaledWidth / 2.0f;
        const float sideWidth    = PLAYER_HITBOX_HALF_WIDTH;
        const float topOffset    = PLAYER_HITBOX_TOP_OFFSET;
        const float bottomOffset = PLAYER_HITBOX_BOTTOM_OFFSET;
        DrawRectangleLines(player->position.x + centerOffset - sideWidth, player->position.y + topOffset, sideWidth * 2.0f, scaledHeight - topOffset - bottomOffset, RED);
        DrawCircle((int)(player->position.x + centerOffset), (int)(player->position.y + scaledHeight - bottomOffset), 5.0f, GREEN);
    }
}

void DrawTilemap(TileSet tiles) {
    float time = (float)GetTime();
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            int tile = tilemap[y][x];
            Vector2 pos = { (float)x * TILE_SIZE, (float)y * TILE_SIZE };
            Color tint = WHITE;

            switch (tile) {
                case TILE_STATION:
                    if (tiles.station.id != 0) {
                        int frames = 4;
                        int currentFrame = (int)(time * 4.0f) % frames;
                        float frameWidth = tiles.station.width / (float)frames;
                        Rectangle source = {currentFrame * frameWidth, 0.0f, frameWidth, (float)tiles.station.height};
                        float destSize = 64.0f;
                        float bob = sinf(time * 2.0f) * 3.0f;
                        Rectangle dest = {pos.x, pos.y + bob, destSize, destSize};
                        DrawTexturePro(tiles.station, source, dest, (Vector2){0,0}, 0.0f, tint);
                    } else DrawRectangleV(pos, (Vector2){TILE_SIZE, TILE_SIZE}, PURPLE);
                    break;
                case TILE_COIN:
                    if (tiles.coinTile.id != 0) {
                        int frames = 8;
                        int currentFrame = (int)(time * 10.0f) % frames;
                        float frameWidth = tiles.coinTile.width / (float)frames;
                        float targetSize = 48.0f;
                        float scale = targetSize / tiles.coinTile.height;
                        float scaledWidth = frameWidth * scale;
                        float offsetX = (TILE_SIZE - scaledWidth) / 2.0f;
                        float offsetY = (TILE_SIZE - targetSize) / 2.0f;
                        Rectangle source = {currentFrame * frameWidth, 0.0f, frameWidth, (float)tiles.coinTile.height};
                        Rectangle dest = {pos.x + offsetX, pos.y + offsetY, scaledWidth, targetSize};
                        DrawTexturePro(tiles.coinTile, source, dest, (Vector2){0,0}, 0.0f, tint);
                    } else DrawRectangleV(pos, (Vector2){TILE_SIZE, TILE_SIZE}, PURPLE);
                    break;
                case TILE_FLOATING:
                    if (tiles.floating.id != 0) DrawTextureEx(tiles.floating, pos, 0, (float)TILE_SIZE / tiles.floating.width, tint);
                    else DrawRectangleV(pos, (Vector2){TILE_SIZE, TILE_SIZE}, DARKGRAY);
                    break;
                case TILE_CENTER:
                    if (tiles.center.id != 0) DrawTextureEx(tiles.center, pos, 0, (float)TILE_SIZE / tiles.center.width, tint);
                    else DrawRectangleV(pos, (Vector2){TILE_SIZE, TILE_SIZE}, DARKGRAY);
                    break;
                case TILE_LEFT:
                    if (tiles.left.id != 0) DrawTextureEx(tiles.left, pos, 0, (float)TILE_SIZE / tiles.left.width, tint);
                    else DrawRectangleV(pos, (Vector2){TILE_SIZE, TILE_SIZE}, BLUE);
                    break;
                case TILE_RIGHT:
                    if (tiles.right.id != 0) DrawTextureEx(tiles.right, pos, 0, (float)TILE_SIZE / tiles.right.width, tint);
                    else DrawRectangleV(pos, (Vector2){TILE_SIZE, TILE_SIZE}, MAROON);
                    break;
                case TILE_TOP:
                    if (tiles.top.id != 0) DrawTextureEx(tiles.top, pos, 0, (float)TILE_SIZE / tiles.top.width, tint);
                    else DrawRectangleV(pos, (Vector2){TILE_SIZE, TILE_SIZE}, MAROON);
                    break;
                case TILE_SIDE_LEFT:
                    if (tiles.side_left.id != 0) DrawTextureEx(tiles.side_left, pos, 0, (float)TILE_SIZE / tiles.side_left.width, tint);
                    else DrawRectangleV(pos, (Vector2){TILE_SIZE, TILE_SIZE}, BLUE);
                    break;
                case TILE_SIDE_RIGHT:
                    if (tiles.side_right.id != 0) DrawTextureEx(tiles.side_right, pos, 0, (float)TILE_SIZE / tiles.side_right.width, tint);
                    else DrawRectangleV(pos, (Vector2){TILE_SIZE, TILE_SIZE}, BLUE);
                    break;
            }
        }
    }
}

void InitTransactions(Transaction txs[], int max) {
    int coinCount = 0;
    for(int i=0; i<max; i++) txs[i].active = false;
    for (int y = 1; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            int t = tilemap[y][x];
            bool isSolid = (t == TILE_CENTER || t == TILE_LEFT || t == TILE_RIGHT || t == TILE_TOP || t == TILE_SIDE_LEFT || t == TILE_SIDE_RIGHT || t == TILE_FLOATING);

            // Check for explicit coins placed in map editor (represented by TILE_COIN)
            // Or procedural generation as before
            // Merging both:

            bool spawnHere = false;

            // 1. Explicit placement
            if (t == TILE_COIN) {
                spawnHere = true;
                tilemap[y][x] = TILE_AIR; // Remove from map so it's not drawn twice
            }
            // 2. Procedural placement (backup)
            else if (isSolid && tilemap[y-1][x] == 0) {
                if ((x + y) % 4 == 0) spawnHere = true;
            }

            if (spawnHere && coinCount < max) {
                txs[coinCount].active = true;
                txs[coinCount].floatOffset = (float)coinCount;
                txs[coinCount].position.x = x * TILE_SIZE + 32;
                txs[coinCount].position.y = (y * TILE_SIZE) - 50;
                coinCount++;
            }
        }
    }
}

void UpdateDrawTransactions(Transaction txs[], int max, Player *player, Texture2D txTexture, bool debugMode) {
    float time = (float)GetTime();

    // Calculate player center for collision
    float scaledWidth = player->anim.frameWidth * PLAYER_SCALE;
    float scaledHeight = player->anim.frameHeight * PLAYER_SCALE;
    Vector2 playerCenter = {
        player->position.x + scaledWidth/2.0f,
        player->position.y + scaledHeight/2.0f
    };

    for (int i = 0; i < max; i++) {
        if (!txs[i].active) continue;
        float bobbing = sinf(time * 3.0f + txs[i].floatOffset) * 5.0f;
        Vector2 drawPos = { txs[i].position.x, txs[i].position.y + bobbing };

        if (txTexture.id != 0) {
            int frames = 8;
            int currentFrame = (int)(time * 5.0f) % frames;
            float frameWidth = txTexture.width / (float)frames;
            float targetSize = 64.0f;
            float scale = targetSize / txTexture.height;
            float scaledFrameWidth = frameWidth * scale;
            Rectangle source = { currentFrame * frameWidth, 0.0f, frameWidth, (float)txTexture.height };
            Rectangle dest = { drawPos.x - scaledFrameWidth/2.0f, drawPos.y - targetSize/2.0f, scaledFrameWidth, targetSize };
            DrawTexturePro(txTexture, source, dest, (Vector2){0,0}, 0.0f, WHITE);
        } else DrawCircleV(drawPos, 8, GOLD);

        if (debugMode) DrawCircleLines(drawPos.x, drawPos.y, 30.0f, RED);
        if (CheckCollisionCircles(playerCenter, 50.0f, drawPos, 30.0f)) {
            txs[i].active = false;
            player->pendingTx++;
        }
    }
}

void UpdateStationLogic(Player *player, float dt) {
    float scaledWidth = player->anim.frameWidth * PLAYER_SCALE;
    float scaledHeight = player->anim.frameHeight * PLAYER_SCALE;
    Vector2 playerCenter = { player->position.x + scaledWidth/2.0f, player->position.y + scaledHeight/2.0f };

    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (tilemap[y][x] == TILE_STATION) {
                Vector2 stationPos = { x * TILE_SIZE + 32, y * TILE_SIZE + 32 };

                // Check Collision with Station
                if (CheckCollisionCircles(playerCenter, 50.0f, stationPos, 60.0f)) {
                    // Logic: You can ONLY enter if you have collected all coins
                    // Player has: pendingTx (in hand) + blocksMined (already at station)
                    // Total needed: player->totalLevelTx

                    int totalCollected = player->pendingTx + player->blocksMined;

                    // Auto-deposit
                    player->blocksMined += player->pendingTx;
                    player->pendingTx = 0;

                    if (player->blocksMined >= player->totalLevelTx) {
                        // WIN CONDITION MET -> Trigger Puzzle
                        GenerateRandomHash(player->currentHashStr, 32);
                        player->pCursorX = 0.0f;
                        player->pIsMining = true;
                        player->pSuccess = false;
                        player->pCursorSpeed = 0.8f + (player->currentLevel * 0.3f);
                        if (player->pTargetWidth < 0.05f) player->pTargetWidth = 0.05f;
                        player->pTargetWidth = 0.25f - (player->currentLevel * 0.04f);
                        float maxStart = 1.0f - player->pTargetWidth;
                        player->pTargetStart = (float)GetRandomValue(10, (int)(maxStart * 100)) / 100.0f;
                        // State change happens in main loop when pIsMining is true
                    } else {
                        // SHOW LOCKED MESSAGE
                        int remaining = player->totalLevelTx - player->blocksMined;
                        sprintf(player->screenMessage, "INSUFFICIENT TRANSACTIONS: %d LEFT", remaining);
                        player->showMsgTimer = 2.0f; // Show for 2 seconds
                    }
                }
            }
        }
    }
}