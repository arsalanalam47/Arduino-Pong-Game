#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Button pins
const int button1Pin = 2; 
const int button2Pin = 3;

// Paddle variables
int paddle1Y = 24;
int paddle2Y = 24;
const int paddleHeight = 16;
const int paddleWidth = 2;

// Ball variables
int ballX = 64;
int ballY = 32;
int ballDX = 1;
int ballDY = 1;

// Speed
unsigned long lastUpdate = 0;
int speed = 50; // milliseconds

void setup() {
  pinMode(button1Pin, INPUT_PULLUP);
  pinMode(button2Pin, INPUT_PULLUP);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
}

void loop() {
  if (millis() - lastUpdate > speed) {
    lastUpdate = millis();
    updateBall();
    updatePaddles();
    drawGame();
  }
}

void updatePaddles() {
  // Move paddle1 up
  if (digitalRead(button1Pin) == LOW && paddle1Y > 0) paddle1Y -= 2;
  // Move paddle1 down
  if (digitalRead(button2Pin) == LOW && paddle1Y < SCREEN_HEIGHT - paddleHeight) paddle1Y += 2;

  // For simplicity, paddle2 can be AI or fixed
  if (ballY < paddle2Y && paddle2Y > 0) paddle2Y--;
  if (ballY > paddle2Y + paddleHeight && paddle2Y < SCREEN_HEIGHT - paddleHeight) paddle2Y++;
}

void updateBall() {
  ballX += ballDX;
  ballY += ballDY;

  // Top & Bottom collision
  if (ballY <= 0 || ballY >= SCREEN_HEIGHT - 2) ballDY = -ballDY;

  // Left paddle collision
  if (ballX <= paddleWidth && ballY >= paddle1Y && ballY <= paddle1Y + paddleHeight) ballDX = -ballDX;

  // Right paddle collision
  if (ballX >= SCREEN_WIDTH - paddleWidth - 2 && ballY >= paddle2Y && ballY <= paddle2Y + paddleHeight) ballDX = -ballDX;

  // Score reset
  if (ballX <= 0 || ballX >= SCREEN_WIDTH) {
    ballX = SCREEN_WIDTH / 2;
    ballY = SCREEN_HEIGHT / 2;
  }
}

void drawGame() {
  display.clearDisplay();
  
  // Draw paddles
  display.fillRect(0, paddle1Y, paddleWidth, paddleHeight, SSD1306_WHITE);
  display.fillRect(SCREEN_WIDTH - paddleWidth, paddle2Y, paddleWidth, paddleHeight, SSD1306_WHITE);

  // Draw ball
  display.fillRect(ballX, ballY, 2, 2, SSD1306_WHITE);

  display.display();
}