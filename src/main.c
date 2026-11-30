/*
    Pong - Basim Bennaji
    28.11.2026

    TODO:
    - duplicate scoring code in padel collision if-statements
    - ball speedup only affects x-axis -> it only gets flatter. Should this be changed?
    - corner hit bug: check ball with radius, not only center point at edge of padels
    - add sounds (in code) and music (create song, should loop)
*/

#include "raylib.h"

// Values
// Screen
int screen_w = 800;
int screen_h = 600;

// Padels
const float P1_X = 100;
const float P_Y = 250;
const float P2_X = 700;
const float LEN = 100;
const int P_SPEED = 300;    // Speed per second

// Positions
float p1_y = P_Y;
float p2_y = P_Y;

// Ball
float ball_x = 400;
float ball_y = 300;
float ball_speed_x;
float ball_speed_y;
const int BALL_R = 8;
bool moving = false;
const float BALL_SPEED_UP = -1.05f;

// Points
int p1 = 0;
int p2 = 0;

// FPS counter
int count = 0;
int fps = 0;
float fps_time = 0.0f;

// Functions
void serve(void) {
    ball_speed_x = (GetRandomValue(0, 1) == 0) ? 300 : -300;
    ball_speed_y = GetRandomValue(100, 250) * (GetRandomValue(0, 1) == 0 ? 1 : -1);
}

void resetBall(void) {
    ball_x = screen_w / 2;
	ball_y = screen_h / 2;
	serve();
}

void resetPadels(void) {
	p1_y = P_Y;
	p2_y = P_Y;
}

int main ()
{
	// Tell the window to use vsync and work on high DPI displays
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);

	// Create the window and OpenGL context
	InitWindow(screen_w, screen_h, "PONG");

	// First serve
	serve();

	// Variables
    int space_text = MeasureText("PRESS SPACE", 20);

	// Game loop
	while (!WindowShouldClose())
	{
	    // FPS counter
	    count += 1;
		fps_time += GetFrameTime();

		if (fps_time >= 1.0f) {
		    fps = count;
			count = 0;
			fps_time -= 1.0f;
		}

		// Movment
		if (moving) {
		    // Player 1
		    if (IsKeyDown(KEY_W)) p1_y -= P_SPEED * GetFrameTime();
			if (IsKeyDown(KEY_S)) p1_y += P_SPEED * GetFrameTime();
			if (p1_y < 0) p1_y = 0;
			if (p1_y > screen_h - LEN) p1_y = screen_h - LEN;

			// Player 2
			if (IsKeyDown(KEY_UP)) p2_y -= P_SPEED * GetFrameTime();
			if (IsKeyDown(KEY_DOWN)) p2_y += P_SPEED * GetFrameTime();
			if (p2_y < 0) p2_y = 0;
			if (p2_y > screen_h - LEN) p2_y = screen_h - LEN;
		}

		// Ball
		if (IsKeyPressed(KEY_SPACE)) moving = true;
		if (moving){
		    float prev_x = ball_x;
			ball_x += ball_speed_x * GetFrameTime();
			ball_y += ball_speed_y * GetFrameTime();
			// Top edge collision
			if (ball_y - BALL_R < 0) {
		        ball_y = BALL_R;
				ball_speed_y *= -1;
			}
			// Bottom edge collision
			if (ball_y + BALL_R > screen_h) {
		        ball_y = screen_h - BALL_R;
				ball_speed_y *= -1;
			}

			// Padel collision
			bool crossed_p1 = prev_x - BALL_R >= P1_X && ball_x - BALL_R < P1_X;
			if (ball_speed_x < 0 && crossed_p1 && ball_y > p1_y && ball_y < p1_y + LEN){
			    ball_speed_x *= BALL_SPEED_UP;
				ball_x = P1_X + BALL_R;
			}
			if (ball_x - BALL_R < 0) {
		        p2 += 1;
				resetPadels();
				resetBall();
				moving = false;
			}

			bool crossed_p2 = prev_x + BALL_R <= P2_X && ball_x + BALL_R > P2_X;
			if (ball_speed_x > 0 && crossed_p2 && ball_y > p2_y && ball_y < p2_y + LEN){
			    ball_speed_x *= BALL_SPEED_UP;
				ball_x = P2_X - BALL_R;
			}
			if (ball_x + BALL_R > screen_w) {
		        p1 += 1;
				resetPadels();
				resetBall();
				moving = false;
			}
		}

		// drawing
		BeginDrawing();
		ClearBackground(BLACK);
		DrawText(TextFormat("FPS: %d", fps), 10, 10, 20, WHITE);
		DrawText(TextFormat("%d", p1), 45, 285, 30, DARKGRAY);
		DrawText(TextFormat("%d", p2), 755, 285, 30, DARKGRAY);
		DrawCircle(ball_x, ball_y, BALL_R, WHITE);
		if (!moving) DrawText("PRESS SPACE", (screen_w / 2) - (space_text / 2), 500, 20, GRAY);

		// draw padels to the screen
		DrawLineEx((Vector2){P1_X, p1_y}, (Vector2){P1_X, p1_y + LEN}, 5.0f, WHITE);
		DrawLineEx((Vector2){P2_X, p2_y}, (Vector2){P2_X, p2_y + LEN}, 5.0f, WHITE);

		EndDrawing();
	}

	// destroy the window and cleanup the OpenGL context
	CloseWindow();
	return 0;
}
