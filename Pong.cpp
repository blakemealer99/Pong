#include "raylib.h" 


struct Paddle
{
	float x;
	float y;
	float width;
	float height;
	float speed;
};

struct Ball
{
	float x;
	float y;
	float radius;
	float speedX;
	float speedY;
};

enum GameState
{
	MENU,
	PLAYING, 
	PAUSED, 
	GAME_OVER
};

int main() {

	InitWindow(800, 600, "Meaelr Interactive - Pong");
	SetTargetFPS(60);

	Paddle paddleOne = {30, 250, 15, 100, 350};
	Paddle paddleTwo = {755, 250, 15, 100, 350};
	Ball ball = { 400, 300, 8, 250, 200 };
	GameState gameState = MENU;

	int playerOneScore = 0;
	int playerTwoScore = 0;

	while (!WindowShouldClose()) {

		// Rendering
		float deltaTime = GetFrameTime();

		// Start Game
		if (gameState == MENU && IsKeyPressed(KEY_SPACE))
		{
		gameState = PLAYING;
		}

		if (gameState == PLAYING)
		{

			// player Movement
			////////////////////////////////////////////////////
			// Player 1 Movement
			if (IsKeyDown(KEY_W))
			{
				paddleOne.y -= paddleOne.speed * deltaTime;
			}
			if (IsKeyDown(KEY_S))
			{
				paddleOne.y += paddleOne.speed * deltaTime;
			}

			// Player 2 Movement
			if (IsKeyDown(KEY_UP))
			{
				paddleTwo.y -= paddleTwo.speed * deltaTime;
			}
			if (IsKeyDown(KEY_DOWN))
			{
				paddleTwo.y += paddleTwo.speed * deltaTime;
			}
			/////////////////////////////////////////////////////
			// Paddle Boundaries
			/////////////////////////////////////////////////////
			// Player 1 Boundaries
			if (paddleOne.y < 0)
			{
				paddleOne.y = 0;
			}
			if (paddleOne.y > GetScreenHeight() - paddleOne.height)
			{
				paddleOne.y = GetScreenHeight() - paddleOne.height;
			}
			// Player 2 Boundaries
			if (paddleTwo.y < 0)
			{
				paddleTwo.y = 0;
				}
				if (paddleTwo.y > GetScreenHeight() - paddleTwo.height)
				{
				paddleTwo.y = GetScreenHeight() - paddleTwo.height;
			}
			/////////////////////////////////////////////////////
			// Ball Movement
			/////////////////////////////////////////////////////
			// Ball Movement
			ball.x += ball.speedX * deltaTime;
			ball.y += ball.speedY * deltaTime;
			/////////////////////////////////////////////////////
			// Wall Collisions
			/////////////////////////////////////////////////////
			// Ball Wall Collisions
			if (ball.y - ball.radius <= 0)
			{
				ball.y = ball.radius;
				ball.speedY *= -1;
				}
				if (ball.y > GetScreenHeight() - ball.radius)
				{
				ball.y = GetScreenHeight() - ball.radius;
				ball.speedY *= -1;
			}
			/////////////////////////////////////////////////////
			// Paddle Collisions
			/////////////////////////////////////////////////////
			// Player 1 Paddle Collision
			if (CheckCollisionCircleRec(
				{ ball.x, ball.y },
				ball.radius,
				{ paddleOne.x, paddleOne.y, paddleOne.width, paddleOne.height })
				&& ball.speedX < 0)
				{
				ball.x = paddleOne.x + paddleOne.width + ball.radius;
				ball.speedX *= -1;
			}

			// Player 2 Paddle Collision
			if (CheckCollisionCircleRec(
				{ ball.x, ball.y },
				ball.radius,
				{ paddleTwo.x, paddleTwo.y, paddleTwo.width, paddleTwo.height })
				&& ball.speedX > 0)
				{
				ball.x = paddleTwo.x - ball.radius;
				ball.speedX *= -1;
			}
			/////////////////////////////////////////////////////
			// Scoring Logic
			/////////////////////////////////////////////////////
			// Player 1 Scoring Logic
			if (ball.x - ball.radius > GetScreenWidth())
			{
				playerOneScore++;

				ball.x = GetScreenWidth() / 2.0f;
				ball.y = GetScreenHeight() / 2.0f;

				ball.speedX = -250;
				ball.speedY = 200;
			}
			// Player 2 Score Logic
			if (ball.x + ball.radius < 0)
			{
				playerTwoScore++;

				ball.x = GetScreenWidth() / 2.0f;
				ball.y = GetScreenHeight() / 2.0f;

				ball.speedX = 250;
				ball.speedY = 200;
			}
			/////////////////////////////////////////////////////
			// Winning Conditions
			/////////////////////////////////////////////////////
		}
		  

		 BeginDrawing();


		 ClearBackground(BLACK);
		 DrawText("PONG", (800 - MeasureText("PONG", 32)) / 2, 60, 32, WHITE);

		 DrawRectangleRec({ paddleOne.x, paddleOne.y, paddleOne.width, paddleOne.height }, WHITE);
		 DrawRectangleRec({ paddleTwo.x, paddleTwo.y, paddleTwo.width, paddleTwo.height }, WHITE);
		 DrawCircleV({ ball.x, ball.y }, ball.radius, WHITE);

		 DrawText(TextFormat("%d", playerOneScore), 200, 110, 40, WHITE);
		 DrawText(TextFormat("%d", playerTwoScore), 600, 110, 40, WHITE);

		 if (gameState == MENU)
		 {
			 DrawText("Press SPACE to Start", 260, 200, 24, WHITE);
		 }

		 EndDrawing(); 

	}


	CloseWindow();
}

