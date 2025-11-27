#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

// --- HARDWARE CONFIGURATION ---
// I2C Pins for SuperMini C3
#define SDA_PIN 8
#define SCL_PIN 9

// --- JOYSTICK CALIBRATION (BASED ON YOUR TEST) ---
// We swapped these because your Pin 0 detects Up/Down
#define JOY_Y_PIN 0  
#define JOY_X_PIN 1  
#define JOY_SW_PIN 3 

// --- DISPLAY SETTINGS ---
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C 
Adafruit_SH1106G display = Adafruit_SH1106G(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// --- GAME SETTINGS ---
#define BLOCK_SIZE 4 
#define MAX_SNAKE_LENGTH 100 

int snakeX[MAX_SNAKE_LENGTH];
int snakeY[MAX_SNAKE_LENGTH];
int snakeLength = 3; 

int dirX = 1; // Start moving Right
int dirY = 0; 

int foodX = 0;
int foodY = 0;

bool gameOver = false;
int score = 0;
unsigned long lastMoveTime = 0;
int gameSpeed = 150; 

void setup() {
  pinMode(JOY_SW_PIN, INPUT_PULLUP);

  Wire.setPins(SDA_PIN, SCL_PIN);
  Wire.begin();
  
  if(!display.begin(OLED_ADDR, true)) {
    // If screen fails, we loop forever
    while(1);
  }
  
  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);
  display.setTextSize(1);
  
  resetGame();
}

void loop() {
  if (digitalRead(JOY_SW_PIN) == LOW) {
    resetGame();
    delay(200); 
  }

  if (gameOver) {
    drawGameOver();
    return;
  }

  readJoystick();

  if (millis() - lastMoveTime > gameSpeed) {
    moveSnake();
    checkCollision();
    checkFood();
    drawGame();
    lastMoveTime = millis();
  }
}

void readJoystick() {
  int yRaw = analogRead(JOY_Y_PIN); // Reading Pin 0
  int xRaw = analogRead(JOY_X_PIN); // Reading Pin 1
  
  // --- CALIBRATED LOGIC ---
  
  // Y-AXIS Logic (Pin 0)
  // You said: UP = Low (~5), DOWN = High (4095)
  // We check if we aren't already going Down (dirY != 1) to prevent suicide
  if (yRaw < 1000 && dirY == 0) { 
    dirX = 0; dirY = -1; // Go UP
  } else if (yRaw > 3000 && dirY == 0) { 
    dirX = 0; dirY = 1;  // Go DOWN
  }

  // X-AXIS Logic (Pin 1)
  // You said: RIGHT = Low (~5), LEFT = High (4095)
  if (xRaw < 1000 && dirX == 0) { 
    dirX = 1; dirY = 0;  // Go RIGHT
  } else if (xRaw > 3000 && dirX == 0) { 
    dirX = -1; dirY = 0; // Go LEFT
  }
}

void moveSnake() {
  for (int i = snakeLength - 1; i > 0; i--) {
    snakeX[i] = snakeX[i - 1];
    snakeY[i] = snakeY[i - 1];
  }
  snakeX[0] += dirX;
  snakeY[0] += dirY;
}

void checkCollision() {
  int gridWidth = SCREEN_WIDTH / BLOCK_SIZE;
  int gridHeight = SCREEN_HEIGHT / BLOCK_SIZE;

  // Wall Collision
  if (snakeX[0] < 0 || snakeX[0] >= gridWidth || snakeY[0] < 0 || snakeY[0] >= gridHeight) {
    gameOver = true;
  }

  // Self Collision
  for (int i = 1; i < snakeLength; i++) {
    if (snakeX[0] == snakeX[i] && snakeY[0] == snakeY[i]) {
      gameOver = true;
    }
  }
}

void checkFood() {
  if (snakeX[0] == foodX && snakeY[0] == foodY) {
    score++;
    snakeLength++;
    if (snakeLength >= MAX_SNAKE_LENGTH) snakeLength = MAX_SNAKE_LENGTH;
    spawnFood();
    if (gameSpeed > 50) gameSpeed -= 2;
  }
}

void spawnFood() {
  int gridWidth = SCREEN_WIDTH / BLOCK_SIZE;
  int gridHeight = SCREEN_HEIGHT / BLOCK_SIZE;
  foodX = random(0, gridWidth);
  foodY = random(0, gridHeight);
}

void drawGame() {
  display.clearDisplay();

  // Draw Snake
  for (int i = 0; i < snakeLength; i++) {
    display.fillRect(snakeX[i] * BLOCK_SIZE, snakeY[i] * BLOCK_SIZE, BLOCK_SIZE, BLOCK_SIZE, SH110X_WHITE);
    // Tiny gap for style
    if(i > 0) display.drawRect(snakeX[i] * BLOCK_SIZE, snakeY[i] * BLOCK_SIZE, BLOCK_SIZE, BLOCK_SIZE, SH110X_BLACK);
  }

  // Draw Food
  display.drawRect(foodX * BLOCK_SIZE, foodY * BLOCK_SIZE, BLOCK_SIZE, BLOCK_SIZE, SH110X_WHITE);

  // Draw Score
  display.setCursor(0,0);
  display.print(score);

  display.display();
}

void drawGameOver() {
  display.clearDisplay();
  display.setCursor(30, 20);
  display.print("GAME OVER");
  display.setCursor(35, 35);
  display.print("Score: ");
  display.print(score);
  display.display();
}

void resetGame() {
  snakeX[0] = 10; snakeY[0] = 8;
  snakeLength = 3;
  dirX = 1; dirY = 0; 
  score = 0;
  gameSpeed = 150;
  gameOver = false;
  spawnFood();
}