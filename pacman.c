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

typedef struct {
    Vector2 position;
    Color color;
    int orientation; // 0: right, 1: left, 2: up, 3: down
    int moveDelay;   // Counter to control movement delay
} Pacman;

typedef struct {
    Vector2 position;
    Color color;
    int orientation;
    int justFrightened;
    Mode currentMode;
    int moveDelay;
} Ghost;

int maze[MAZE_HEIGHT][MAZE_WIDTH] = {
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

int foodCounter = 0;
clock_t lastModeChange;


void updatePacman(Pacman *pacman, Ghost *ghosts);
void updateBlinky(Ghost *blinky,  Pacman *pacman);
void updatePinky(Ghost *pinky,  Pacman *pacman);
void updateInky(Ghost *inky, Ghost *blinky,  Pacman *pacman);
void updateClyde(Ghost *clyde, Pacman *pacman);
void drawGrid();
void drawMaze();
void drawPacman(Pacman pacman);
void drawGhost(Ghost ghost);
void drawFood();
void changeMode(Ghost *ghosts);
void changeModeF(Ghost *ghosts);
int checkFoodCollision(Vector2 pacmanPos);
int eatFood(Vector2 pacmanPos);
int crd(int x);
int inCage(int X, int Y);

int main(void) {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Pacman");

    Pacman pacman = {{crd(10), crd(16)}, YELLOW, -1, 0};

    Ghost ghosts[4] = {
        {{crd(10), crd(8)}, RED, -1, 1},
        {{crd(9), crd(10)}, BLUE, -1, 1},
        {{crd(10), crd(10)}, PINK, -1, 1},
        {{crd(11), crd(10)}, ORANGE, -1, 1},
    };

    clock_t elapsedTime;
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);
        elapsedTime = clock();
        updatePacman(&pacman, ghosts);
        updateBlinky(&ghosts[0], &pacman);
        if (elapsedTime / CLOCKS_PER_SEC > 8){
            updatePinky(&ghosts[2], &pacman);
        }
        if (elapsedTime / CLOCKS_PER_SEC > 16){
            updateInky(&ghosts[1], &ghosts[0], &pacman);
        }
        if (elapsedTime / CLOCKS_PER_SEC > 24){
            updateClyde(&ghosts[3], &pacman);
        }
        changeMode(ghosts);
        drawGrid();
        drawMaze();
        drawFood();
        drawPacman(pacman);
        for (int i = 0; i < 4; i++) {
            drawGhost(ghosts[i]);
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

int crd(int x){
    return (int)(GRID_SIZE * (x - 0.5));
}

int dist2(int X1, int Y1, int X2, int Y2){
    return pow(X2 - X1, 2) + pow(Y2 - Y1, 2);
}

void changeMode(Ghost *ghosts) {
    // Check for mode change based on time
    clock_t currentTime = clock();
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
    lastModeChange = clock();
}

int inCage(int X, int Y){
    return ((X < 11 && X > 7 && Y == 9) || (X == 9 && Y == 8)) ? 1 : 0;
}

void updatePacman(Pacman *pacman, Ghost *ghosts) {
    pacman->moveDelay++;
    // Calculate the grid coordinates based on the center of the circle
    int gridX = (int)((pacman->position.x + GRID_SIZE / 2) / GRID_SIZE) - 1;
    int gridY = (int)((pacman->position.y + GRID_SIZE / 2) / GRID_SIZE) - 1;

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
                    pacman->position.x = crd(1);
                }
                if (gridX < MAZE_WIDTH - 1 && maze[gridY][gridX + 1] != 1) {
                    pacman->position.x += GRID_SIZE;
                }
                supFood = eatFood(pacman->position);
                break;
            case 1: // Left
                if (gridX == 0){
                    pacman->position.x = crd(MAZE_WIDTH);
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

void updateBlinky(Ghost *blinky, Pacman *pacman) {
    blinky->moveDelay++;
    int Delay = 12;
    if (blinky->moveDelay >= Delay){
        int gridX = (int)((blinky->position.x + GRID_SIZE / 2) / GRID_SIZE) - 1;
        int gridY = (int)((blinky->position.y + GRID_SIZE / 2) / GRID_SIZE) - 1;
        int tarX, tarY;
        if (inCage(gridX, gridY)){
            tarX = 10;
            tarY = 8;
        } else if (blinky->currentMode == CHASE){
            tarX = (int)((pacman->position.x + GRID_SIZE / 2) / GRID_SIZE) - 1;
            tarY = (int)((pacman->position.y + GRID_SIZE / 2) / GRID_SIZE) - 1;
            blinky->justFrightened = 1;
        } else if (blinky->currentMode == SCATTER){
            tarX = 19;
            tarY = 0;
            blinky->justFrightened = 1;
        } else if (blinky->currentMode == FRIGHTEN){
            Delay = 20;
            if (blinky->justFrightened){
                blinky->orientation = ((blinky->orientation == 0) ? 1:((blinky->orientation == 1) ? 0: ((blinky->orientation == 2) ? 3: 2)));
                blinky->justFrightened = 0;
            }
            tarX = 19;
            tarY = 0;
        } else if (blinky->currentMode == EATEN){
            blinky->justFrightened = 1;
            tarX = 10;
            tarY = 9;
            Delay = 4;
        }
        int dist = 10000;
        int or = blinky->orientation;
        if (blinky->orientation != 1 && maze[gridY][gridX + 1] != 1 && dist2(gridX + 1, gridY, tarX, tarY) <= dist) {
            dist = dist2(gridX + 1, gridY, tarX, tarY);
            or = 0; // Right
        } if (blinky->orientation != 2 && maze[gridY + 1][gridX] != 1 && maze[gridY + 1][gridX] != 5 && dist2(gridX, gridY + 1, tarX, tarY) <= dist) {
            dist = dist2(gridX, gridY + 1, tarX, tarY);
            or = 3; // Down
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
                    blinky->position.x = crd(1);
                }
                if (gridX < MAZE_WIDTH - 1 && maze[gridY][gridX + 1] != 1) {
                    blinky->position.x += GRID_SIZE;
                }
                break;
            case 1: // Left
                if (gridX == 0){
                    blinky->position.x = crd(MAZE_WIDTH);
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

void updatePinky(Ghost *pinky, Pacman *pacman) {
    pinky->moveDelay++;
    int Delay = 12;
    if (pinky->moveDelay >= Delay){
        int gridX = (int)((pinky->position.x + GRID_SIZE / 2) / GRID_SIZE) - 1;
        int gridY = (int)((pinky->position.y + GRID_SIZE / 2) / GRID_SIZE) - 1;
        int tarX, tarY;
        if (inCage(gridX, gridY)){
            tarX = 10;
            tarY = 8;
        } else if (pinky->currentMode == CHASE){
            tarX = (int)((pacman->position.x + GRID_SIZE / 2) / GRID_SIZE) - 1 + ((pacman->orientation == 0) ? -4:((pacman->orientation) == 1 ? 4:0));
            tarY = (int)((pacman->position.y + GRID_SIZE / 2) / GRID_SIZE) - 1 + ((pacman->orientation == 2) ? -4:((pacman->orientation) == 3 ? 4:0));
            pinky->justFrightened = 1;
        } else if (pinky->currentMode == SCATTER){
            tarX = 0;
            tarY = 0;
            pinky->justFrightened = 1;
        } else if (pinky->currentMode == FRIGHTEN){
            Delay = 20;
            if (pinky->justFrightened){
                pinky->orientation = ((pinky->orientation == 0) ? 1:((pinky->orientation == 1) ? 0: ((pinky->orientation == 2) ? 3: 2)));
                pinky->justFrightened = 0;
            }
            tarX = 0;
            tarY = 0;
        } else if (pinky->currentMode == EATEN){
            pinky->justFrightened = 1;
            tarX = 10;
            tarY = 9;
            Delay = 4;
        }
        int dist = 10000;
        int or = pinky->orientation;
        if (pinky->orientation != 1 && maze[gridY][gridX + 1] != 1 && dist2(gridX + 1, gridY, tarX, tarY) <= dist) {
            dist = dist2(gridX + 1, gridY, tarX, tarY);
            or = 0; // Right
        } if (pinky->orientation != 2 && maze[gridY + 1][gridX] != 1 && maze[gridY + 1][gridX] != 5 && dist2(gridX, gridY + 1, tarX, tarY) <= dist) {
            dist = dist2(gridX, gridY + 1, tarX, tarY);
            or = 3; // Down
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
                    pinky->position.x = crd(1);
                }
                if (gridX < MAZE_WIDTH - 1 && maze[gridY][gridX + 1] != 1) {
                    pinky->position.x += GRID_SIZE;
                }
                break;
            case 1: // Left
                if (gridX == 0){
                    pinky->position.x = crd(MAZE_WIDTH);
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

void updateInky(Ghost *inky, Ghost *blinky, Pacman *pacman) {
    inky->moveDelay++;
    int Delay = 12;
    if (inky->moveDelay >= Delay){
        int gridX = (int)((inky->position.x + GRID_SIZE / 2) / GRID_SIZE) - 1;
        int gridY = (int)((inky->position.y + GRID_SIZE / 2) / GRID_SIZE) - 1;
        int tarX, tarY;
        if (inCage(gridX, gridY)){
            tarX = 10;
            tarY = 8;
        } else if (inky->currentMode == CHASE){
            int pacX = (int)((pacman->position.x + GRID_SIZE / 2) / GRID_SIZE) - 1 + ((pacman->orientation == 0) ? -2:((pacman->orientation) == 1 ? 2:0));
            int pacY = (int)((pacman->position.y + GRID_SIZE / 2) / GRID_SIZE) - 1 + ((pacman->orientation == 2) ? -2:((pacman->orientation) == 3 ? 2:0));
            int blX = (int)((blinky->position.x + GRID_SIZE / 2) / GRID_SIZE) - 1;
            int blY = (int)((blinky->position.y + GRID_SIZE / 2) / GRID_SIZE) - 1;
            tarX = 2 * pacX - blX;
            tarY = 2 * pacY - blY;
            inky->justFrightened = 1;
        } else if (inky->currentMode == SCATTER){
            tarX = 19;
            tarY = 22;
            inky->justFrightened = 1;
        } else if (inky->currentMode == FRIGHTEN){
            Delay = 20;
            if (inky->justFrightened){
                inky->orientation = ((inky->orientation == 0) ? 1:((inky->orientation == 1) ? 0: ((inky->orientation == 2) ? 3: 2)));
                inky->justFrightened = 0;
            }
            tarX = 19;
            tarY = 22;
        } else if (inky->currentMode == EATEN){
            inky->justFrightened = 1;
            tarX = 10;
            tarY = 9;
            Delay = 4;
        }
        int dist = 10000;
        int or = inky->orientation;
        if (inky->orientation != 1 && maze[gridY][gridX + 1] != 1 && dist2(gridX + 1, gridY, tarX, tarY) <= dist) {
            dist = dist2(gridX + 1, gridY, tarX, tarY);
            or = 0; // Right
        } if (inky->orientation != 2 && maze[gridY + 1][gridX] != 1 && maze[gridY + 1][gridX] != 5 && dist2(gridX, gridY + 1, tarX, tarY) <= dist) {
            dist = dist2(gridX, gridY + 1, tarX, tarY);
            or = 3; // Down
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
                    inky->position.x = crd(1);
                }
                if (gridX < MAZE_WIDTH - 1 && maze[gridY][gridX + 1] != 1) {
                    inky->position.x += GRID_SIZE;
                }
                break;
            case 1: // Left
                if (gridX == 0){
                    inky->position.x = crd(MAZE_WIDTH);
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

void updateClyde(Ghost *clyde, Pacman *pacman) {
    clyde->moveDelay++;
    int Delay = 12;
    if (clyde->moveDelay >= Delay){
        int gridX = (int)((clyde->position.x + GRID_SIZE / 2) / GRID_SIZE) - 1;
        int gridY = (int)((clyde->position.y + GRID_SIZE / 2) / GRID_SIZE) - 1;
        int tarX, tarY;
        if (inCage(gridX, gridY)){
            tarX = 10;
            tarY = 8;
        } else if (clyde->currentMode == CHASE){
            tarX = (int)((pacman->position.x + GRID_SIZE / 2) / GRID_SIZE) - 1;
            tarY = (int)((pacman->position.y + GRID_SIZE / 2) / GRID_SIZE) - 1;
            if(dist2(gridX, gridY, tarX, tarY) <=8){
                tarX = 0;
                tarY = 22;
            }
            clyde->justFrightened = 1;
        } else if (clyde->currentMode == SCATTER){
            tarX = 0;
            tarY = 22;
            clyde->justFrightened = 1;
        } else if (clyde->currentMode == FRIGHTEN){
            Delay = 20;
            if (clyde->justFrightened){
                clyde->orientation = ((clyde->orientation == 0) ? 1:((clyde->orientation == 1) ? 0: ((clyde->orientation == 2) ? 3: 2)));
                clyde->justFrightened = 0;
            }
            tarX = 0;
            tarY = 22;
        } else if (clyde->currentMode == EATEN){
            clyde->justFrightened = 1;
            tarX = 10;
            tarY = 9;
            Delay = 4;
        }
        int dist = 10000;
        int or = clyde->orientation;
        if (clyde->orientation != 1 && maze[gridY][gridX + 1] != 1 && dist2(gridX + 1, gridY, tarX, tarY) <= dist) {
            dist = dist2(gridX + 1, gridY, tarX, tarY);
            or = 0; // Right
        } if (clyde->orientation != 2 && maze[gridY + 1][gridX] != 1 && maze[gridY + 1][gridX] != 5 && dist2(gridX, gridY + 1, tarX, tarY) <= dist) {
            dist = dist2(gridX, gridY + 1, tarX, tarY);
            or = 3; // Down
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
                    clyde->position.x = crd(1);
                }
                if (gridX < MAZE_WIDTH - 1 && maze[gridY][gridX + 1] != 1) {
                    clyde->position.x += GRID_SIZE;
                }
                break;
            case 1: // Left
                if (gridX == 0){
                    clyde->position.x = crd(MAZE_WIDTH);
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
                // Draw maze walls
                DrawRectangle(x * GRID_SIZE, y * GRID_SIZE, GRID_SIZE, GRID_SIZE, BLUE);
            }
        }
    }
}

void drawPacman(Pacman pacman) {
    DrawCircleV(pacman.position, GRID_SIZE / 2, pacman.color);
}

void drawGhost(Ghost ghost) {
    if(ghost.currentMode == FRIGHTEN){
        DrawCircleV(ghost.position, GRID_SIZE / 2, DARKPURPLE);
    } else {
        DrawCircleV(ghost.position, GRID_SIZE / 2, ghost.color);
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
    int gridX = (int)((pacmanPos.x + GRID_SIZE / 2) / GRID_SIZE) - 1;
    int gridY = (int)((pacmanPos.y + GRID_SIZE / 2) / GRID_SIZE) - 1;

    return maze[gridY][gridX] == 2 || maze[gridY][gridX] == 3;
}

int eatFood(Vector2 pacmanPos) {
    int gridX = (int)((pacmanPos.x + GRID_SIZE / 2) / GRID_SIZE) - 1;
    int gridY = (int)((pacmanPos.y + GRID_SIZE / 2) / GRID_SIZE) - 1;

    if (maze[gridY][gridX] == 2) {
        maze[gridY][gridX] = 0;
        foodCounter++;
        return 1; // Food eaten
    } else if (maze[gridY][gridX] == 3){
        maze[gridY][gridX] = 0;
        foodCounter++;
        return 2; // Super Food eaten
    }

    return 0; // No food eaten
}