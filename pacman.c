#include <raylib.h>
#include <time.h>

#define GRID_SIZE 25
#define MAZE_WIDTH 19
#define MAZE_HEIGHT 22
#define SCREEN_WIDTH GRID_SIZE*MAZE_WIDTH
#define SCREEN_HEIGHT GRID_SIZE*(MAZE_HEIGHT+2)
#define PACMAN_CLEAR_RADIUS 3

typedef struct {
    int x;
    int y;
} Cell;

typedef struct {
    Vector2 position;
    Vector2 speed;
    Color color;
    int orientation; // 0: right, 1: left, 2: up, 3: down
    int moveDelay;   // Counter to control movement delay
} Pacman;

typedef struct {
    Vector2 position;
    Vector2 speed;
    Color color;
} Ghost;

int maze[MAZE_HEIGHT][MAZE_WIDTH] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 1},
    {1, 2, 1, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 1, 2, 1},
    {1, 2, 2, 2, 2, 1, 2, 2, 2, 1, 2, 2, 2, 1, 2, 2, 2, 2, 1},
    {1, 2, 1, 1, 2, 1, 1, 1, 2, 1, 2, 1, 1, 1, 2, 1, 1, 2, 1},
    {1, 2, 1, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 1, 2, 1},
    {1, 2, 1, 2, 1, 1, 2, 1, 1, 1, 1, 1, 2, 1, 1, 2, 1, 2, 1},
    {2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2},
    {1, 2, 1, 1, 2, 1, 2, 1, 1, 0, 1, 1, 2, 1, 2, 1, 1, 2, 1},
    {1, 2, 1, 1, 2, 1, 2, 1, 0, 0, 0, 1, 2, 1, 2, 1, 1, 2, 1},
    {1, 2, 2, 2, 2, 1, 2, 1, 1, 1, 1, 1, 2, 1, 2, 2, 2, 2, 1},
    {1, 2, 1, 1, 2, 1, 2, 2, 2, 2, 2, 2, 2, 1, 2, 1, 1, 2, 1},
    {1, 2, 2, 1, 2, 1, 2, 1, 1, 1, 1, 1, 2, 1, 2, 1, 2, 2, 1},
    {1, 1, 2, 1, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 1, 2, 1, 1},
    {2, 2, 2, 1, 2, 1, 1, 1, 2, 1, 2, 1, 1, 1, 2, 1, 2, 2, 2},
    {1, 2, 1, 1, 2, 1, 2, 2, 2, 0, 2, 2, 2, 1, 2, 1, 1, 2, 1},
    {1, 2, 2, 2, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 2, 2, 2, 1},
    {1, 2, 1, 2, 1, 1, 2, 1, 2, 1, 2, 1, 2, 1, 1, 2, 1, 2, 1},
    {1, 2, 1, 2, 2, 2, 2, 1, 2, 2, 2, 1, 2, 2, 2, 2, 1, 2, 1},
    {1, 2, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 2, 1, 1, 1, 1, 2, 1},
    {1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

int foodCounter = 0;

void updatePacman(Pacman *pacman);
void updateGhost(Ghost *ghost);
void drawGrid();
void drawMaze();
void drawPacman(Pacman pacman);
void drawGhost(Ghost ghost);
void drawFood();
int checkFoodCollision(Vector2 pacmanPos);
int eatFood(Vector2 pacmanPos);
int crd(int x);

int main(void) {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Pacman Clone");

    Pacman pacman = {{crd(10), crd(16)}, {1, 0}, YELLOW, -1, 0};

    Ghost ghosts[4] = {
        {{crd(10), crd(9)}, {1, 0}, RED},
        {{crd(9), crd(10)}, {-1, 0}, BLUE},
        {{crd(10), crd(10)}, {0, 1}, PINK},
        {{crd(11), crd(10)}, {0, -1}, ORANGE},
    };

    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);

        updatePacman(&pacman);
        for (int i = 0; i < 4; i++) {
            updateGhost(&ghosts[i]);
        }

        drawGrid();
        drawMaze();
        drawPacman(pacman);
        for (int i = 0; i < 4; i++) {
            drawGhost(ghosts[i]);
        }
        drawFood();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

int crd(int x){
    return (int)(GRID_SIZE * (x - 0.5));
}

void updatePacman(Pacman *pacman) {
    pacman->moveDelay++;
    // Calculate the grid coordinates based on the center of the circle
    int gridX = (int)((pacman->position.x + GRID_SIZE / 2) / GRID_SIZE);
    int gridY = (int)((pacman->position.y + GRID_SIZE / 2) / GRID_SIZE);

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
                eatFood(pacman->position);
                break;
            case 1: // Left
                if (gridX == 0){
                    pacman->position.x = crd(MAZE_WIDTH);
                }
                if (gridX > 0 && maze[gridY][gridX - 1] != 1) {
                    pacman->position.x -= GRID_SIZE;
                }
                eatFood(pacman->position);
                break;
            case 2: // Up
                if (gridY > 0 && maze[gridY - 1][gridX] != 1) {
                    pacman->position.y -= GRID_SIZE;
                }
                eatFood(pacman->position);
                break;
            case 3: // Down
                if (gridY < MAZE_HEIGHT - 1 && maze[gridY + 1][gridX] != 1) {
                    pacman->position.y += GRID_SIZE;
                }
                eatFood(pacman->position);
                break;
            default:
                break;
        }
        pacman->moveDelay = 0;
    }
}

void updateGhost(Ghost *ghost) {
    // Add ghost movement logic here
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
    DrawCircleV(ghost.position, GRID_SIZE / 2, ghost.color);
}

void drawFood() {
    for (int y = 0; y < MAZE_HEIGHT; y++) {
        for (int x = 0; x < MAZE_WIDTH; x++) {
            if (maze[y][x] == 2) {
                // Draw food dots
                DrawCircle(x * GRID_SIZE + GRID_SIZE / 2, y * GRID_SIZE + GRID_SIZE / 2, 3, YELLOW);
            }
        }
    }
}

int checkFoodCollision(Vector2 pacmanPos) {
    int gridX = (int)((pacmanPos.x + GRID_SIZE / 2) / GRID_SIZE);
    int gridY = (int)((pacmanPos.y + GRID_SIZE / 2) / GRID_SIZE);

    return maze[gridY][gridX] == 2;
}

int eatFood(Vector2 pacmanPos) {
    int gridX = (int)((pacmanPos.x + GRID_SIZE / 2) / GRID_SIZE);
    int gridY = (int)((pacmanPos.y + GRID_SIZE / 2) / GRID_SIZE);

    if (maze[gridY][gridX] == 2) {
        maze[gridY][gridX] = 0; // Remove the food dot
        foodCounter++;
        return 1; // Food eaten
    }

    return 0; // No food eaten
}