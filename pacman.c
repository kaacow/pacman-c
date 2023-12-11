#include <raylib.h>
#include <math.h>
#include <time.h>

#define GRID_SIZE 24
#define MAZE_WIDTH 19
#define MAZE_HEIGHT 22
#define SCREEN_WIDTH GRID_SIZE*MAZE_WIDTH
#define SCREEN_HEIGHT GRID_SIZE*(MAZE_HEIGHT+2)
#define PACMAN_CLEAR_RADIUS 3

typedef struct {
    int x;
    int y;
} Cell;

typedef enum {SCATTER, CHASE, FRIGHTEN, EATEN} Mode;
typedef enum {START, PLAYING, GAME_OVER, WON} GameState;

typedef struct {
    Vector2 position;
    int orientation; // 0: right, 1: left, 2: up, 3: down
    int moveDelay;   // Counter to control movement delay
    Texture2D texture;
    Rectangle frameRec;
    int currentFrame;
    int framesCounter;
} Pacman;

typedef struct {
    Vector2 position;
    int orientation;
    int justFrightened;
    int Delay;
    Texture2D texture;
    Rectangle frameRec;
    int currentFrame;
    int framesCounter;
    Mode currentMode;
    int moveDelay;
} Ghost;

int tmplt[MAZE_HEIGHT][MAZE_WIDTH] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 1},
    {1, 2, 1, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 1, 2, 1},
    {1, 2, 3, 2, 2, 1, 2, 2, 2, 1, 2, 2, 2, 1, 2, 3, 2, 2, 1},
    {1, 2, 1, 1, 2, 1, 1, 1, 2, 1, 2, 1, 1, 1, 2, 1, 1, 2, 1},
    {1, 2, 1, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 1, 2, 1},
    {1, 2, 1, 2, 1, 1, 2, 1, 1, 1, 1, 1, 2, 1, 1, 2, 1, 2, 1},
    {2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2},
    {1, 2, 1, 1, 2, 1, 2, 1, 1, 5, 1, 1, 2, 1, 2, 1, 1, 2, 1},
    {1, 2, 1, 1, 2, 1, 2, 1, 0, 0, 0, 1, 2, 1, 2, 1, 1, 2, 1},
    {1, 2, 2, 2, 2, 1, 2, 1, 1, 1, 1, 1, 2, 1, 2, 2, 2, 2, 1},
    {1, 2, 1, 1, 2, 1, 2, 2, 2, 2, 2, 2, 2, 1, 2, 1, 1, 2, 1},
    {1, 2, 2, 1, 2, 1, 2, 1, 1, 1, 1, 1, 2, 1, 2, 1, 2, 2, 1},
    {1, 1, 2, 1, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 1, 2, 1, 1},
    {2, 2, 2, 1, 2, 1, 1, 1, 2, 1, 2, 1, 1, 1, 2, 1, 2, 2, 2},
    {1, 2, 1, 1, 2, 1, 2, 2, 2, 0, 2, 2, 2, 1, 2, 1, 1, 2, 1},
    {1, 2, 2, 2, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 2, 2, 2, 1},
    {1, 2, 1, 2, 1, 1, 2, 1, 2, 1, 2, 1, 2, 1, 1, 2, 1, 2, 1},
    {1, 2, 1, 3, 2, 2, 2, 1, 2, 2, 2, 1, 2, 2, 2, 3, 1, 2, 1},
    {1, 2, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 2, 1, 1, 1, 1, 2, 1},
    {1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};
int maze[MAZE_HEIGHT][MAZE_WIDTH];
int foodCounter = 0, score = 0, timeReset = 0;
clock_t lastModeChange;
Texture2D fright, fright2;

void updatePacman(Pacman *pacman, Ghost *ghosts);
void updateBlinky(Ghost *blinky,  Pacman *pacman, GameState *gameState);
void updatePinky(Ghost *pinky,  Pacman *pacman, GameState *gameState);
void updateInky(Ghost *inky, Ghost *blinky,  Pacman *pacman, GameState *gameState);
void updateClyde(Ghost *clyde, Pacman *pacman, GameState *gameState);
void drawGrid();
void drawMaze();
void drawPacman(Pacman *pacman);
void drawGhost(Ghost *ghost);
void drawFood();
void drawWinScreen();
void drawScore();
void drawStartScreen();
void drawGameOverScreen();
int pointInRect(int x, int y, Rectangle rect);
void gameOver(GameState *gameState);
void changeMode(Ghost *ghosts);
void changeModeF(Ghost *ghosts);
int checkFoodCollision(Vector2 pacmanPos);
int eatFood(Vector2 pacmanPos);
int cToPx(int x); //coordinates to pixels
int pxToC(int x); //pixels to coordinates
int inHouse(int X, int Y); //checks whether a ghost is in a cage or not
int nowTime();
int checkWin();

int main(void) {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Pacman");
    start:
    Image pacmanImage = LoadImage("assets\\pacman.png");
    Image blinkyImage = LoadImage("assets\\blinky.png");
    Image pinkyImage = LoadImage("assets\\pinky.png");
    Image inkyImage = LoadImage("assets\\inky.png");
    Image clydeImage = LoadImage("assets\\clyde.png");
    Texture2D pacmanTexture = LoadTextureFromImage(pacmanImage);
    Texture2D blinkyTexture = LoadTextureFromImage(blinkyImage);
    Texture2D pinkyTexture = LoadTextureFromImage(pinkyImage);
    Texture2D inkyTexture = LoadTextureFromImage(inkyImage);
    Texture2D clydeTexture = LoadTextureFromImage(clydeImage);
    Pacman pacman = {{cToPx(10), cToPx(16)}, -1, 0, pacmanTexture, {0, 0, pacmanTexture.width / 5, pacmanTexture.height / 4}};
    UnloadImage(pacmanImage);UnloadImage(blinkyImage);UnloadImage(pinkyImage);UnloadImage(inkyImage);UnloadImage(clydeImage);
    memcpy(maze, tmplt, sizeof(int) * MAZE_HEIGHT * MAZE_WIDTH);
    Ghost ghosts[4] = {
        {{cToPx(10), cToPx(8)}, -1, 1, 12, blinkyTexture, {0, 0, blinkyTexture.width / 8, blinkyTexture.height}},
        {{cToPx(9), cToPx(10)}, -1, 1, 12, pinkyTexture, {0, 0, pinkyTexture.width / 8, pinkyTexture.height}},
        {{cToPx(10), cToPx(10)}, -1, 1, 12, inkyTexture, {0, 0, inkyTexture.width / 8, inkyTexture.height}},
        {{cToPx(11), cToPx(10)}, -1, 1, 12, clydeTexture, {0, 0, clydeTexture.width / 8, clydeTexture.height}},
    };

    clock_t elapsedTime;
    SetTargetFPS(60);
    fright = LoadTextureFromImage(LoadImage("assets\\fright.png"));
    fright2 = LoadTextureFromImage(LoadImage("assets\\fright2.png"));
    GameState gameState = START;
    Rectangle playButtonRect = {SCREEN_WIDTH / 2 - 50, SCREEN_HEIGHT / 2 + 30, 100, 40};
    Rectangle retryButtonRect = {SCREEN_WIDTH / 2 - 50, SCREEN_HEIGHT / 2 + 30, 100, 40};

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);

        switch (gameState) {
            case START:
                drawStartScreen();
                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    int mouseX = GetMouseX();
                    int mouseY = GetMouseY();
                    if (pointInRect(mouseX, mouseY, playButtonRect)) {
                        gameState = PLAYING; // Switch to playing state if clicked on the button
                        elapsedTime = 0;
                    }
                }
                break;
            case PLAYING:
                elapsedTime = nowTime();
                updatePacman(&pacman, ghosts);
                updateBlinky(&ghosts[0], &pacman, &gameState);
                if (elapsedTime / CLOCKS_PER_SEC > 8){
                    updatePinky(&ghosts[2], &pacman, &gameState);
                }
                if (elapsedTime / CLOCKS_PER_SEC > 16){
                    updateInky(&ghosts[1], &ghosts[0], &pacman, &gameState);
                }
                if (elapsedTime / CLOCKS_PER_SEC > 24){
                    updateClyde(&ghosts[3], &pacman, &gameState);
                }
                if(checkWin()){
                    gameState = WON;
                }
                changeMode(ghosts);
                drawMaze();
                drawFood();
                drawScore();
                drawPacman(&pacman);
                for (int i = 0; i < 4; i++) {
                    drawGhost(ghosts+i);
                }
                break;
            case GAME_OVER:
                drawGameOverScreen();
                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    int mouseX = GetMouseX();
                    int mouseY = GetMouseY();
                    if (pointInRect(mouseX, mouseY, retryButtonRect)) {
                        // Reset game state and variables for a new game
                        gameState = START;
                        elapsedTime = 0;
                        score = foodCounter = 0;
                        timeReset = clock();
                        goto start;
                    }
                }
                break;
            case WON:
                drawWinScreen();
                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    int mouseX = GetMouseX();
                    int mouseY = GetMouseY();
                    if (pointInRect(mouseX, mouseY, retryButtonRect)) {
                        // Reset game state and variables for a new game
                        gameState = START;
                        elapsedTime = 0;
                        score = foodCounter = 0;
                        timeReset = clock();
                        goto start;
                    }
                }
                break;
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}

int cToPx(int x){
    return (int)(GRID_SIZE * (x - 0.5));
}
int pxToC(int x){
    return (int)((x + GRID_SIZE / 2) / GRID_SIZE) - 1;
}
int dist2(int X1, int Y1, int X2, int Y2){
    return pow(X2 - X1, 2) + pow(Y2 - Y1, 2);
}
int pointInRect(int x, int y, Rectangle rect) {
    return (x >= rect.x && x <= rect.x + rect.width && y >= rect.y && y <= rect.y + rect.height);
}
int nowTime(){
    return clock() - timeReset;
}
int inHouse(int X, int Y){
    return ((X < 11 && X > 7 && Y == 9) || (X == 9 && Y == 8)) ? 1 : 0;
}

void changeMode(Ghost *ghosts) {
    // Check for mode change based on time
    clock_t currentTime = nowTime();
    double elapsedTime = (double)(currentTime - lastModeChange) / CLOCKS_PER_SEC;
    for (int i = 0; i < 4; i++){
        if (ghosts[i].currentMode != FRIGHTEN){
            double modeChangeInterval = (ghosts[i].currentMode == CHASE) ? 20 : 7;
            if (elapsedTime >= modeChangeInterval) {
                // Toggle between CHASE and SCATTER modes
                ghosts[i].currentMode = (ghosts[i].currentMode == CHASE) ? SCATTER : CHASE;
                lastModeChange = currentTime;
            }
        }
        else {
            double frightenedInterval = 8;
            if (elapsedTime >= frightenedInterval) {
                // Toggle between CHASE and SCATTER modes
                ghosts[i].currentMode = CHASE;
                lastModeChange = currentTime;
            }
        }
    }
}

void changeModeF(Ghost *ghosts) {
    for (int i = 0; i < 4; i++)
    {
        ghosts[i].currentMode = FRIGHTEN;
    }
    lastModeChange = nowTime();
}

void updatePacman(Pacman *pacman, Ghost *ghosts) {
    pacman->moveDelay++;
    // Calculate the grid coordinates based on the center of the circle
    int gridX = pxToC(pacman->position.x);
    int gridY = pxToC(pacman->position.y);

    // Check for key input and update orientation
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
        pacman->orientation = 0; // Right
    } else if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) {
        pacman->orientation = 1; // Left
    } else if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) {
        pacman->orientation = 3; // Down
    } else if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) {
        pacman->orientation = 2; // Up
    }
    int supFood = 0;
    // Update position based on orientation
    if (pacman->moveDelay >= 10){
        switch (pacman->orientation) {
            case 0: // Right
                if (gridX == MAZE_WIDTH - 1){
                    pacman->position.x = cToPx(1);
                }
                if (gridX < MAZE_WIDTH - 1 && maze[gridY][gridX + 1] != 1) {
                    pacman->position.x += GRID_SIZE;
                }
                supFood = eatFood(pacman->position);
                break;
            case 1: // Left
                if (gridX == 0){
                    pacman->position.x = cToPx(MAZE_WIDTH);
                }
                if (gridX > 0 && maze[gridY][gridX - 1] != 1) {
                    pacman->position.x -= GRID_SIZE;
                }
                supFood = eatFood(pacman->position);
                break;
            case 2: // Up
                if (gridY > 0 && maze[gridY - 1][gridX] != 1) {
                    pacman->position.y -= GRID_SIZE;
                }
                supFood = eatFood(pacman->position);
                break;
            case 3: // Down
                if (gridY < MAZE_HEIGHT - 1 && maze[gridY + 1][gridX] != 1) {
                    pacman->position.y += GRID_SIZE;
                }
                supFood = eatFood(pacman->position);
                break;
            default:
                break;
        }
        if (supFood == 2) {
            changeModeF(ghosts);
        }
        pacman->moveDelay = 0;
    }
}

void updateBlinky(Ghost *blinky, Pacman *pacman, GameState *gameState) {
    blinky->moveDelay++;
    int gridX = pxToC(blinky->position.x);
    int gridY = pxToC(blinky->position.y);
    if (pxToC(pacman->position.x) == gridX && pxToC(pacman->position.y) == gridY){
        if(blinky->currentMode == FRIGHTEN || blinky->currentMode == EATEN){
            blinky->currentMode = EATEN;
            score += 200;
        } else {
            gameOver(gameState);
        }
    }
    if (blinky->moveDelay >= blinky->Delay){
        int tarX, tarY;
        if (inHouse(gridX, gridY)){
            if(blinky->currentMode == EATEN){
                blinky->currentMode = SCATTER;
                blinky->orientation = -1;
                blinky->Delay = 12;
            }
            tarX = 10;
            tarY = 8;
        } else if (blinky->currentMode == CHASE){
            tarX = pxToC(pacman->position.x);
            tarY = pxToC(pacman->position.y);
            blinky->justFrightened = 1;
            blinky->Delay = 12;
        } else if (blinky->currentMode == SCATTER){
            tarX = 19;
            tarY = 0;
            blinky->justFrightened = 1;
            blinky->Delay = 12;
        } else if (blinky->currentMode == FRIGHTEN){
            blinky->Delay = 20;
            if (blinky->justFrightened){
                blinky->orientation = ((blinky->orientation == 0) ? 1:((blinky->orientation == 1) ? 0: ((blinky->orientation == 2) ? 3: 2)));
                blinky->justFrightened = 0;
            }
            tarX = 19;
            tarY = 0;
        } else if (blinky->currentMode == EATEN){
            if (blinky->justFrightened == 0){
                blinky->orientation = -1;
            }
            blinky->justFrightened = 1;
            tarX = 10;
            tarY = 9;
            blinky->Delay = 3;
        }
        int dist = 10000;
        int or = blinky->orientation;
        if (blinky->orientation != 1 && maze[gridY][gridX + 1] != 1 && dist2(gridX + 1, gridY, tarX, tarY) <= dist) {
            dist = dist2(gridX + 1, gridY, tarX, tarY);
            or = 0; // Right
        } if (blinky->orientation != 2 && maze[gridY + 1][gridX] != 1 && dist2(gridX, gridY + 1, tarX, tarY) <= dist) {
            if (maze[gridY + 1][gridX] != 5 || blinky->currentMode == EATEN){
                dist = dist2(gridX, gridY + 1, tarX, tarY);
                or = 3; // Down
            }
        } if (blinky->orientation != 0 && maze[gridY][gridX - 1] != 1 && dist2(gridX - 1, gridY, tarX, tarY) <= dist) {
            dist = dist2(gridX - 1, gridY, tarX, tarY);
            or = 1; // Left
        } if (blinky->orientation != 3 && maze[gridY - 1][gridX] != 1 && dist2(gridX, gridY - 1, tarX, tarY) <= dist) {
            dist = dist2(gridX, gridY - 1, tarX, tarY);
            or = 2; // Up
        }
        blinky->orientation = or;
        switch (blinky->orientation) {
            case 0: // Right
                if (gridX == MAZE_WIDTH - 1){
                    blinky->position.x = cToPx(1);
                }
                if (gridX < MAZE_WIDTH - 1 && maze[gridY][gridX + 1] != 1) {
                    blinky->position.x += GRID_SIZE;
                }
                break;
            case 1: // Left
                if (gridX == 0){
                    blinky->position.x = cToPx(MAZE_WIDTH);
                }
                if (gridX > 0 && maze[gridY][gridX - 1] != 1) {
                    blinky->position.x -= GRID_SIZE;
                }
                break;
            case 2: // Up
                if (gridY > 0 && maze[gridY - 1][gridX] != 1) {
                    blinky->position.y -= GRID_SIZE;
                }
                break;
            case 3: // Down
                if (gridY < MAZE_HEIGHT - 1 && maze[gridY + 1][gridX] != 1) {
                    blinky->position.y += GRID_SIZE;
                }
                break;
            default:
                break;
        }
        blinky->moveDelay = 0;
    }
}

void updatePinky(Ghost *pinky, Pacman *pacman, GameState *gameState) {
    pinky->moveDelay++;
    int gridX = pxToC(pinky->position.x);
    int gridY = pxToC(pinky->position.y);
    if (pxToC(pacman->position.x) == gridX && pxToC(pacman->position.y) == gridY){
        if(pinky->currentMode == FRIGHTEN || pinky->currentMode == EATEN){
            pinky->currentMode = EATEN;
            score += 200;
        } else {
            gameOver(gameState);
        }
    }
    if (pinky->moveDelay >= pinky->Delay){
        int tarX, tarY;
        if (inHouse(gridX, gridY)){
            if(pinky->currentMode == EATEN){
                pinky->currentMode = SCATTER;
                pinky->orientation = -1;
                pinky->Delay = 12;
            }
            tarX = 10;
            tarY = 8;
        } else if (pinky->currentMode == CHASE){
            tarX = pxToC(pacman->position.x) + ((pacman->orientation == 0) ? -4:((pacman->orientation) == 1 ? 4:0));
            tarY = pxToC(pacman->position.y) + ((pacman->orientation == 2) ? -4:((pacman->orientation) == 3 ? 4:0));
            pinky->justFrightened = 1;
            pinky->Delay = 12;
        } else if (pinky->currentMode == SCATTER){
            tarX = 0;
            tarY = 0;
            pinky->justFrightened = 1;
            pinky->Delay = 12;
        } else if (pinky->currentMode == FRIGHTEN){
            pinky->Delay = 20;
            if (pinky->justFrightened){
                pinky->orientation = ((pinky->orientation == 0) ? 1:((pinky->orientation == 1) ? 0: ((pinky->orientation == 2) ? 3: 2)));
                pinky->justFrightened = 0;
            }
            tarX = 0;
            tarY = 0;
        } else if (pinky->currentMode == EATEN){
            if (pinky->justFrightened == 0){
                pinky->orientation = -1;
            }
            tarX = 10;
            tarY = 9;
            pinky->Delay = 4;
        }
        int dist = 10000;
        int or = pinky->orientation;
        if (pinky->orientation != 1 && maze[gridY][gridX + 1] != 1 && dist2(gridX + 1, gridY, tarX, tarY) <= dist) {
            dist = dist2(gridX + 1, gridY, tarX, tarY);
            or = 0; // Right
        } if (pinky->orientation != 2 && maze[gridY + 1][gridX] != 1 && dist2(gridX, gridY + 1, tarX, tarY) <= dist) {
            if (maze[gridY + 1][gridX] != 5 || pinky->currentMode == EATEN){
                dist = dist2(gridX, gridY + 1, tarX, tarY);
                or = 3; // Down
            }
        } if (pinky->orientation != 0 && maze[gridY][gridX - 1] != 1 && dist2(gridX - 1, gridY, tarX, tarY) <= dist) {
            dist = dist2(gridX - 1, gridY, tarX, tarY);
            or = 1; // Left
        } if (pinky->orientation != 3 && maze[gridY - 1][gridX] != 1 && dist2(gridX, gridY - 1, tarX, tarY) <= dist) {
            dist = dist2(gridX, gridY - 1, tarX, tarY);
            or = 2; // Up
        }
        pinky->orientation = or;
        switch (pinky->orientation) {
            case 0: // Right
                if (gridX == MAZE_WIDTH - 1){
                    pinky->position.x = cToPx(1);
                }
                if (gridX < MAZE_WIDTH - 1 && maze[gridY][gridX + 1] != 1) {
                    pinky->position.x += GRID_SIZE;
                }
                break;
            case 1: // Left
                if (gridX == 0){
                    pinky->position.x = cToPx(MAZE_WIDTH);
                }
                if (gridX > 0 && maze[gridY][gridX - 1] != 1) {
                    pinky->position.x -= GRID_SIZE;
                }
                break;
            case 2: // Up
                if (gridY > 0 && maze[gridY - 1][gridX] != 1) {
                    pinky->position.y -= GRID_SIZE;
                }
                break;
            case 3: // Down
                if (gridY < MAZE_HEIGHT - 1 && maze[gridY + 1][gridX] != 1) {
                    pinky->position.y += GRID_SIZE;
                }
                break;
            default:
                break;
        }
        pinky->moveDelay = 0;
    }
}

void updateInky(Ghost *inky, Ghost *blinky, Pacman *pacman, GameState *gameState) {
    inky->moveDelay++;
    int gridX = pxToC(inky->position.x);
    int gridY = pxToC(inky->position.y);
    if (pxToC(pacman->position.x) == gridX && pxToC(pacman->position.y) == gridY){
        if(inky->currentMode == FRIGHTEN || inky->currentMode == EATEN){
            inky->currentMode = EATEN;
            score += 200;
        } else {
            gameOver(gameState);
        }
    }
    if (inky->moveDelay >= inky->Delay){
        int tarX, tarY;
        if (inHouse(gridX, gridY)){
            if(inky->currentMode == EATEN){
                inky->currentMode = SCATTER;
                inky->orientation = -1;
                inky->Delay = 12;
            }
            tarX = 10;
            tarY = 8;
        } else if (inky->currentMode == CHASE){
            int pacX = pxToC(pacman->position.x) + ((pacman->orientation == 0) ? -2:((pacman->orientation) == 1 ? 2:0));
            int pacY = pxToC(pacman->position.y) + ((pacman->orientation == 2) ? -2:((pacman->orientation) == 3 ? 2:0));
            int blX = pxToC(blinky->position.x);
            int blY = pxToC(blinky->position.y);
            tarX = 2 * pacX - blX;
            tarY = 2 * pacY - blY;
            inky->justFrightened = 1;
            inky->Delay = 12;
        } else if (inky->currentMode == SCATTER){
            tarX = 19;
            tarY = 22;
            inky->justFrightened = 1;
            inky->Delay = 12;
        } else if (inky->currentMode == FRIGHTEN){
            inky->Delay = 20;
            if (inky->justFrightened){
                inky->orientation = ((inky->orientation == 0) ? 1:((inky->orientation == 1) ? 0: ((inky->orientation == 2) ? 3: 2)));
                inky->justFrightened = 0;
            }
            tarX = 19;
            tarY = 22;
        } else if (inky->currentMode == EATEN){
            if (inky->justFrightened == 0){
                inky->orientation = -1;
            }
            inky->justFrightened = 1;
            tarX = 10;
            tarY = 9;
            inky->Delay = 4;
        }
        int dist = 10000;
        int or = inky->orientation;
        if (inky->orientation != 1 && maze[gridY][gridX + 1] != 1 && dist2(gridX + 1, gridY, tarX, tarY) <= dist) {
            dist = dist2(gridX + 1, gridY, tarX, tarY);
            or = 0; // Right
        } if (inky->orientation != 2 && maze[gridY + 1][gridX] != 1 && dist2(gridX, gridY + 1, tarX, tarY) <= dist) {
            if (maze[gridY + 1][gridX] != 5 || inky->currentMode == EATEN){
                dist = dist2(gridX, gridY + 1, tarX, tarY);
                or = 3; // Down
            }
        } if (inky->orientation != 0 && maze[gridY][gridX - 1] != 1 && dist2(gridX - 1, gridY, tarX, tarY) <= dist) {
            dist = dist2(gridX - 1, gridY, tarX, tarY);
            or = 1; // Left
        } if (inky->orientation != 3 && maze[gridY - 1][gridX] != 1 && dist2(gridX, gridY - 1, tarX, tarY) <= dist) {
            dist = dist2(gridX, gridY - 1, tarX, tarY);
            or = 2; // Up
        }
        inky->orientation = or;
        switch (inky->orientation) {
            case 0: // Right
                if (gridX == MAZE_WIDTH - 1){
                    inky->position.x = cToPx(1);
                }
                if (gridX < MAZE_WIDTH - 1 && maze[gridY][gridX + 1] != 1) {
                    inky->position.x += GRID_SIZE;
                }
                break;
            case 1: // Left
                if (gridX == 0){
                    inky->position.x = cToPx(MAZE_WIDTH);
                }
                if (gridX > 0 && maze[gridY][gridX - 1] != 1) {
                    inky->position.x -= GRID_SIZE;
                }
                break;
            case 2: // Up
                if (gridY > 0 && maze[gridY - 1][gridX] != 1) {
                    inky->position.y -= GRID_SIZE;
                }
                break;
            case 3: // Down
                if (gridY < MAZE_HEIGHT - 1 && maze[gridY + 1][gridX] != 1) {
                    inky->position.y += GRID_SIZE;
                }
                break;
            default:
                break;
        }
        inky->moveDelay = 0;
    }
}

void updateClyde(Ghost *clyde, Pacman *pacman, GameState *gameState) {
    clyde->moveDelay++;
    int gridX = pxToC(clyde->position.x);
    int gridY = pxToC(clyde->position.y);
    if (pxToC(pacman->position.x) == gridX && pxToC(pacman->position.y) == gridY){
        if(clyde->currentMode == FRIGHTEN || clyde->currentMode == EATEN){
            clyde->currentMode = EATEN;
            score += 200;
        } else {
            gameOver(gameState);
        }
    }
    if (clyde->moveDelay >= clyde->Delay){
        int tarX, tarY;
        if (inHouse(gridX, gridY)){
            if(clyde->currentMode == EATEN){
                clyde->currentMode = SCATTER;
                clyde->orientation = -1;
                clyde->Delay = 12;
            }
            tarX = 10;
            tarY = 8;
        } else if (clyde->currentMode == CHASE){
            tarX = pxToC(pacman->position.x);
            tarY = pxToC(pacman->position.y);
            if(dist2(gridX, gridY, tarX, tarY) <=8){
                tarX = 0;
                tarY = 22;
            }
            clyde->justFrightened = 1;
            clyde->Delay = 12;
        } else if (clyde->currentMode == SCATTER){
            tarX = 0;
            tarY = 22;
            clyde->justFrightened = 1;
            clyde->Delay = 12;
        } else if (clyde->currentMode == FRIGHTEN){
            clyde->Delay = 20;
            if (clyde->justFrightened){
                clyde->orientation = ((clyde->orientation == 0) ? 1:((clyde->orientation == 1) ? 0: ((clyde->orientation == 2) ? 3: 2)));
                clyde->justFrightened = 0;
            }
            tarX = 0;
            tarY = 22;
        } else if (clyde->currentMode == EATEN){
            if (clyde->justFrightened == 0){
                clyde->orientation = -1;
            }
            clyde->justFrightened = 1;
            tarX = 10;
            tarY = 9;
            clyde->Delay = 4;
        }
        int dist = 10000;
        int or = clyde->orientation;
        if (clyde->orientation != 1 && maze[gridY][gridX + 1] != 1 && dist2(gridX + 1, gridY, tarX, tarY) <= dist) {
            dist = dist2(gridX + 1, gridY, tarX, tarY);
            or = 0; // Right
        } if (clyde->orientation != 2 && maze[gridY + 1][gridX] != 1 && maze[gridY + 1][gridX] != 5 && dist2(gridX, gridY + 1, tarX, tarY) <= dist) {
            if (maze[gridY + 1][gridX] != 5 || clyde->currentMode == EATEN){
                dist = dist2(gridX, gridY + 1, tarX, tarY);
                or = 3; // Down
            }
        } if (clyde->orientation != 0 && maze[gridY][gridX - 1] != 1 && dist2(gridX - 1, gridY, tarX, tarY) <= dist) {
            dist = dist2(gridX - 1, gridY, tarX, tarY);
            or = 1; // Left
        } if (clyde->orientation != 3 && maze[gridY - 1][gridX] != 1 && dist2(gridX, gridY - 1, tarX, tarY) <= dist) {
            dist = dist2(gridX, gridY - 1, tarX, tarY);
            or = 2; // Up
        }
        clyde->orientation = or;
        switch (clyde->orientation) {
            case 0: // Right
                if (gridX == MAZE_WIDTH - 1){
                    clyde->position.x = cToPx(1);
                }
                if (gridX < MAZE_WIDTH - 1 && maze[gridY][gridX + 1] != 1) {
                    clyde->position.x += GRID_SIZE;
                }
                break;
            case 1: // Left
                if (gridX == 0){
                    clyde->position.x = cToPx(MAZE_WIDTH);
                }
                if (gridX > 0 && maze[gridY][gridX - 1] != 1) {
                    clyde->position.x -= GRID_SIZE;
                }
                break;
            case 2: // Up
                if (gridY > 0 && maze[gridY - 1][gridX] != 1) {
                    clyde->position.y -= GRID_SIZE;
                }
                break;
            case 3: // Down
                if (gridY < MAZE_HEIGHT - 1 && maze[gridY + 1][gridX] != 1) {
                    clyde->position.y += GRID_SIZE;
                }
                break;
            default:
                break;
        }
        clyde->moveDelay = 0;
    }
}

void drawStartScreen() {
    DrawText("Pacman", SCREEN_WIDTH / 2 - MeasureText("Pacman", 80) / 2, SCREEN_HEIGHT / 4, 80, YELLOW);
    DrawText("Click to Play", SCREEN_WIDTH / 2 - MeasureText("Click to Play", 20) / 2, SCREEN_HEIGHT / 2, 20, WHITE);
    DrawRectangle(SCREEN_WIDTH / 2 - 50, SCREEN_HEIGHT / 2 + 30, 100, 40, BLUE);
    DrawText("Play", SCREEN_WIDTH / 2 - MeasureText("Play", 20) / 2, SCREEN_HEIGHT / 2 + 40, 20, WHITE);
}

void drawGameOverScreen() {
    DrawText("Game Over", SCREEN_WIDTH / 2 - MeasureText("Game Over", 40) / 2, SCREEN_HEIGHT / 4, 40, RED);
    DrawRectangle(SCREEN_WIDTH / 2 - 50, SCREEN_HEIGHT / 2 + 30, 100, 40, BLUE);
    DrawText("Retry", SCREEN_WIDTH / 2 - MeasureText("Retry", 20) / 2, SCREEN_HEIGHT / 2 + 40, 20, WHITE);
}

void drawWinScreen() {
    DrawText("You Won!", SCREEN_WIDTH / 2 - MeasureText("You Won!", 40) / 2, SCREEN_HEIGHT / 4, 40, RED);
    DrawRectangle(SCREEN_WIDTH / 2 - 50, SCREEN_HEIGHT / 2 + 30, 100, 40, BLUE);
    DrawText("Play Again", SCREEN_WIDTH / 2 - MeasureText("Play Again", 20) / 2, SCREEN_HEIGHT / 2 + 40, 20, WHITE);
}

void drawScore(){
    DrawText(TextFormat("%05d", score), cToPx(0) + 25, cToPx(23), GRID_SIZE, WHITE);
}

void gameOver(GameState *gameState) {
    *gameState = GAME_OVER; // Switch to game over state
}

void drawGrid() {
    for (int x = 0; x < SCREEN_WIDTH; x += GRID_SIZE) {
        DrawLine(x, 0, x, SCREEN_HEIGHT, GRAY);
    }
    for (int y = 0; y < SCREEN_HEIGHT; y += GRID_SIZE) {
        DrawLine(0, y, SCREEN_WIDTH, y, GRAY);
    }
}

int checkWin(){
    if (foodCounter >= 207)
        return 1;
    return 0;
}

void drawMaze() {
    for (int y = 0; y < MAZE_HEIGHT; y++) {
        for (int x = 0; x < MAZE_WIDTH; x++) {
            if (maze[y][x] == 1) {
                // Draw rounded square
                Rectangle rect = { x * GRID_SIZE, y * GRID_SIZE, GRID_SIZE, GRID_SIZE };
                float roundness = 0.2; // Adjust this value for the desired roundness

                // Draw horizontal lines
                DrawLine(rect.x + roundness * GRID_SIZE, rect.y, rect.x + rect.width - roundness * GRID_SIZE, rect.y, BLUE);
                DrawLine(rect.x + roundness * GRID_SIZE, rect.y + rect.height, rect.x + rect.width - roundness * GRID_SIZE, rect.y + rect.height, BLUE);

                // Draw vertical lines
                DrawLine(rect.x, rect.y + roundness * GRID_SIZE, rect.x, rect.y + rect.height - roundness * GRID_SIZE, BLUE);
                DrawLine(rect.x + rect.width, rect.y + roundness * GRID_SIZE, rect.x + rect.width, rect.y + rect.height - roundness * GRID_SIZE, BLUE);

                // Draw rounded corners
                DrawCircleLines(rect.x + roundness * GRID_SIZE, rect.y + roundness * GRID_SIZE, roundness * GRID_SIZE, BLUE);
                DrawCircleLines(rect.x + rect.width - roundness * GRID_SIZE, rect.y + roundness * GRID_SIZE, roundness * GRID_SIZE, BLUE);
                DrawCircleLines(rect.x + roundness * GRID_SIZE, rect.y + rect.height - roundness * GRID_SIZE, roundness * GRID_SIZE, BLUE);
                DrawCircleLines(rect.x + rect.width - roundness * GRID_SIZE, rect.y + rect.height - roundness * GRID_SIZE, roundness * GRID_SIZE, BLUE);
            }
        }
    }
}

void drawPacman(Pacman *pacman) {
    // Update framesCounter and currentFrame
    pacman->framesCounter++;
    if (pacman->framesCounter >= (20 / 5)) {
        pacman->framesCounter = 0;
        pacman->currentFrame++;

        if (pacman->currentFrame >= 5)
            pacman->currentFrame = 0;
    }

    // Calculate the destination rectangle for rendering Pacman at a larger size
    Rectangle destRec = {
        pacman->position.x - 4,
        pacman->position.y - 4,
        pacman->frameRec.width * 1.6,
        pacman->frameRec.height * 1.6,
    };
    Vector2 origin = { pacman->frameRec.width * 0.5f, pacman->frameRec.height * 0.5f };
    // Draw Pacman using the current frame and direction
    pacman->frameRec.y = pacman->orientation * (pacman->texture.height / 4);
    pacman->frameRec.x = pacman->currentFrame * (pacman->texture.width / 5);
    DrawTexturePro(pacman->texture, pacman->frameRec, destRec, origin, 0.0f, WHITE);
}


void drawGhost(Ghost *ghost) {
    if(ghost->currentMode == FRIGHTEN){
        ghost->framesCounter++;
        if (ghost->framesCounter >= (60 / 8)) {
            ghost->framesCounter = 0;
            ghost->currentFrame++;

            if (ghost->currentFrame >= 2)
                ghost->currentFrame = 0;
        }
        if (ghost->framesCounter == 2 && (nowTime() - lastModeChange) / CLOCKS_PER_SEC >=5){
            Texture2D temp = fright;
            fright = fright2;
            fright2 = temp;
        }
        // Calculate the source rectangle for the current frame and direction
        ghost->frameRec.y = 0;
        ghost->frameRec.x = ghost->currentFrame * (fright.width / 2);

        // Draw Ghost using the current frame and direction
        Rectangle destRec = {
            ghost->position.x - 3.5,
            ghost->position.y - 3.5,
            ghost->frameRec.width * 1.5,
            ghost->frameRec.height * 1.5
        };

        Vector2 origin = { ghost->frameRec.width * 0.5f, ghost->frameRec.height * 0.5f };

        DrawTexturePro(fright, ghost->frameRec, destRec, origin, 0.0f, WHITE);
    } else if(ghost->currentMode == EATEN){
        DrawCircleV(ghost->position, GRID_SIZE / 2, WHITE);
    } else {
        ghost->framesCounter++;
        if (ghost->framesCounter >= (60 / 8)) {
            ghost->framesCounter = 0;
            ghost->currentFrame++;

            if (ghost->currentFrame >= 2)
                ghost->currentFrame = 0;
        }

        // Calculate the source rectangle for the current frame and direction
        ghost->frameRec.y = ghost->orientation * (ghost->texture.width / 4);
        ghost->frameRec.x = ghost->frameRec.y + ghost->currentFrame * (ghost->texture.width / 8);

        // Draw Ghost using the current frame and direction
        Rectangle destRec = {
            ghost->position.x - 3.5,
            ghost->position.y - 3.5,
            ghost->frameRec.width * 1.5,
            ghost->frameRec.height * 1.5
        };

        Vector2 origin = { ghost->frameRec.width * 0.5f, ghost->frameRec.height * 0.5f };

        DrawTexturePro(ghost->texture, ghost->frameRec, destRec, origin, 0.0f, WHITE);
    }
} 

void drawFood() {
    for (int y = 0; y < MAZE_HEIGHT; y++) {
        for (int x = 0; x < MAZE_WIDTH; x++) {
            if (maze[y][x] == 2) {
                // Draw food dots
                DrawCircle(x * GRID_SIZE + GRID_SIZE / 2, y * GRID_SIZE + GRID_SIZE / 2, 3, YELLOW);
            } else if (maze[y][x] == 3){
                DrawCircle(x * GRID_SIZE + GRID_SIZE / 2, y * GRID_SIZE + GRID_SIZE / 2, 7, YELLOW);
            }
        }
    }
}

int checkFoodCollision(Vector2 pacmanPos) {
    int gridX = pxToC(pacmanPos.x);
    int gridY = pxToC(pacmanPos.y);

    return maze[gridY][gridX] == 2 || maze[gridY][gridX] == 3;
}

int eatFood(Vector2 pacmanPos) {
    int gridX = pxToC(pacmanPos.x);
    int gridY = pxToC(pacmanPos.y);

    if (maze[gridY][gridX] == 2) {
        maze[gridY][gridX] = 0;
        foodCounter++;
        score += 10;
        return 1; // Food eaten
    } else if (maze[gridY][gridX] == 3){
        maze[gridY][gridX] = 0;
        foodCounter++;
        score += 50;
        return 2; // Super Food eaten
    }

    return 0; // No food eaten
}