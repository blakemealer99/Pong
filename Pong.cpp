#include "raylib.h" 
#include <cmath>
#include <chrono>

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
void ResetBall(Ball& ball)
{
	ball.x = GetScreenWidth() / 2.0f;
	ball.y = GetScreenHeight() / 2.0f;

	 const float speed = 320.0f;
	
	 static int previousAngle = -1;

	 int angle;
	 int difference;

	 do
	 {
		 angle = GetRandomValue(-40, 40);
		 if (GetRandomValue(0, 1) == 1)
		 {
			 angle += 180;
		 }
		 if (angle < 0)
		 {
			 angle += 360;
		 }

		 difference = std::abs(angle - previousAngle);
	 } while (angle == 0 || angle == 180 ||
		 (previousAngle != -1 &&
			 (difference < 30 || difference > 330)));
	 previousAngle = angle;
	 float radians = angle * DEG2RAD;

	 ball.speedX = speed * std::cos(radians);
	 ball.speedY = speed * std::sin(radians);
}
void BenchmarkCollision()
{
	const int iterations = 1000000; 
	Rectangle testPaddle = { 30, 250, 15, 100 };
	int collisionCount = 0;

	auto startTime = std::chrono::steady_clock::now();
	for (int i = 0; i < iterations; i++)
	{
		Vector2 testBall = {
			10.0f + (i % 64),
			230.0f + ((i / 64) % 16) * 10
		};

		if (CheckCollisionCircleRec(testBall, 8.0f, testPaddle))
		{
			collisionCount++;
		}
	}
	auto endTime = std::chrono::steady_clock::now();

	double benchmarkTime = std::chrono::duration<double, std::milli>(
		endTime - startTime
	).count();

	double timePerCheck = (benchmarkTime * 1000000.0) / iterations;

	TraceLog(LOG_INFO, "Collision Checks: %d", iterations);
	TraceLog(LOG_INFO, "Collision detected: %d", collisionCount);
	TraceLog(LOG_INFO, "Benchmark Time: %4f ms", benchmarkTime);
	TraceLog(LOG_INFO, "Time Per Check: %.2f ms", timePerCheck);
}
void UpdatePaddle(Paddle& paddle, int upKey, int downKey, float deltaTime)
{
	if (IsKeyDown(upKey))
	{
		paddle.y -= paddle.speed * deltaTime;
	}
	if (IsKeyDown(downKey))
	{
		paddle.y += paddle.speed * deltaTime;
	}
}
void ClampRaddle(Paddle& paddle)
{
	// Boundary Logic
	Paddle paddleOne = { 30, 250, 15, 100, 350 };
	Paddle paddleTwo = { 755, 250, 15, 100, 350 };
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
}
void DrawPaddle(const Paddle& paddle)
	{
		DrawRectangleRec(
			{ paddle.x, paddle.y, paddle.width, paddle.height }, WHITE

			);
	}
int main() {

	InitWindow(800, 600, "Meaelr Interactive - Pong");
	SetTargetFPS(60);
	Paddle paddleOne = { 30, 250, 15, 100, 350 };
	Paddle paddleTwo = { 755, 250, 15, 100, 350 };
	Ball ball = { 400, 300, 8, 250, 200 };
	GameState gameState = MENU;

	int playerOneScore = 0;
	int playerTwoScore = 0;
	const int winningScore = 10;
	int winner = 0;
	float rallyTime = 0.0f;
	const float accelerationDelay = 10.0f;
	const float accelerationRate = 25.0f;
	const float maxBallSpeed = 550.0f;
	bool showPerformance = true;
	int frameCount = 0;
	double totalFrameTime = 0.0;
	float minFrameTime = 0.0f;
	float maxFrameTime = 0.0f;
	float averageFrameTime = 0.0f;
	double updateTime = 0.0;
	double totalUpdateTime = 0.0; 
	double averageUpdateTime = 0.0;
	double maxUpdateTime = 0.0;

	while (!WindowShouldClose()) {

		// Rendering
		float deltaTime = GetFrameTime();

		// Start Game
		if (gameState == MENU && IsKeyPressed(KEY_SPACE))
		{
			gameState = PLAYING;
		}
		if (IsKeyPressed(KEY_F1))
		{
			showPerformance = !showPerformance;
		}
		if (IsKeyPressed(KEY_F2))
		{
			frameCount = 0;
			totalFrameTime = 0.0;
			averageFrameTime = 0.0f;
			minFrameTime = 0.0f;
			maxFrameTime = 0.0f;
		}

		if (gameState == PAUSED && IsKeyPressed(KEY_F3))
		{
			BenchmarkCollision();
		}

		// Pause Game
		if (gameState == PLAYING && IsKeyPressed(KEY_P))
		{
			gameState = PAUSED;
		}

		else if (gameState == PAUSED && IsKeyPressed(KEY_P))
		{
			gameState = PLAYING;
		}

		// Restart Game
		if (gameState == GAME_OVER && IsKeyPressed(KEY_R))
		{
			playerOneScore = 0;
			playerTwoScore = 0;
			winner = 0;
			rallyTime = 0.0f;

			// Reset Paddle Position
			paddleOne = { 30, 250, 15, 100, 350 };
			paddleTwo = { 755, 250, 15, 100, 350 };

			// Reset Ball Position and Velocity
			ResetBall(ball);
			rallyTime = 0.0f;

			// Reset Game State
			gameState = MENU;
		}

		if (gameState == PLAYING)
		{

			// Ball Acceleration
			if (rallyTime > accelerationDelay)
			{
				float currentSpeed = std::sqrt(
					ball.speedX * ball.speedX + ball.speedY * ball.speedY);

				if (currentSpeed < maxBallSpeed && currentSpeed > 0.0f)
				{
					float newSpeed = currentSpeed + accelerationRate * deltaTime;
					if (newSpeed > maxBallSpeed)
					{
						newSpeed = maxBallSpeed;
					}
					float scale = newSpeed / currentSpeed;

					ball.speedX *= scale;
					ball.speedY *= scale;
				}
			}

			// Frame Time Statistics
			float frameTimeMs = deltaTime * 1000.0f;

			frameCount++;
			totalFrameTime += frameTimeMs;

			averageFrameTime = totalFrameTime / frameCount;

			if (frameCount == 1 || frameTimeMs < minFrameTime)
			{
				minFrameTime = frameTimeMs;
			}
			if (frameTimeMs > maxFrameTime)
			{
				maxFrameTime = frameTimeMs;
			}

			rallyTime += deltaTime;

			auto updateStart = std::chrono::steady_clock::now();

			// player Movement
			////////////////////////////////////////////////////
			// Player 1 Movement
			UpdatePaddle(paddleOne, KEY_W, KEY_S, deltaTime);

			// Player 2 Movement
			UpdatePaddle(paddleTwo, KEY_UP, KEY_DOWN, deltaTime);
			/////////////////////////////////////////////////////
			// Paddle Boundaries
			ClampRaddle(paddleOne);
			ClampRaddle(paddleTwo);
			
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
				ResetBall(ball);
				rallyTime = 0.0f;
			}
			// Player 2 Score Logic
			if (ball.x + ball.radius < 0)
			{
				playerTwoScore++;
				ResetBall(ball);
				rallyTime = 0.0f;
			}
			/////////////////////////////////////////////////////
			// Winning Conditions
			/////////////////////////////////////////////////////

			// Player 1 Winning Condition
			if (playerOneScore >= winningScore)
			{
				winner = 1;
				gameState = GAME_OVER;
			}

			// Player 2 Winning Condition
			if (playerTwoScore >= winningScore)
			{
				winner = 2;
				gameState = GAME_OVER;
			}
			
			auto updateEnd = std::chrono::steady_clock::now();
			updateTime = std::chrono::duration<double, std::micro>(
				updateEnd - updateStart
			).count();

			totalUpdateTime += updateTime;
			averageUpdateTime = totalUpdateTime / frameCount;

			if (updateTime > maxUpdateTime)
			{
				maxUpdateTime = updateTime;
			}
		}
		  

		 BeginDrawing();


		 ClearBackground(BLACK);
		 DrawText("PONG", (800 - MeasureText("PONG", 32)) / 2, 60, 32, WHITE);

		 DrawPaddle(paddleOne);
		 DrawPaddle(paddleTwo);
		 DrawCircleV({ ball.x, ball.y }, ball.radius, WHITE);

		 DrawText(TextFormat("%d", playerOneScore), 200, 110, 40, WHITE);
		 DrawText(TextFormat("%d", playerTwoScore), 600, 110, 40, WHITE);

		 if (gameState == MENU)
		 {
			 DrawText("Press SPACE to Start", 260, 200, 24, WHITE);
		 }

		 if (gameState == PAUSED)
		 {
			 DrawText("PAUSED", 340, 200, 32, WHITE);
			 DrawText("Press P to Resume", 290, 240, 24, WHITE);
		 }

		 if (gameState == GAME_OVER)
		 {
			 DrawText(TextFormat("Player %d Wins!", winner), 290, 200, 32, GREEN);
			 DrawText("Press R to Restart", 290, 250, 24, WHITE);

		 }

		 float currentBallSpeed = std::sqrt(
			 ball.speedX * ball.speedX + ball.speedY * ball.speedY);

		 DrawText(TextFormat("Rally Time: %.2f s", rallyTime), 10, 10, 20, GREEN);
		 DrawText(TextFormat("Ball Speed: %.2f px/s", currentBallSpeed), 10, 35, 20, GREEN);

		 if (showPerformance)
		 {
			 DrawFPS(10, 65);

			 DrawText(TextFormat("Frame Time: %.2f ms",
				 deltaTime * 1000.0f), 10, 90, 20, GREEN);

			 DrawText(TextFormat("Average: %.2f ms", averageFrameTime), 520, 10, 20, GREEN);
			 DrawText(TextFormat("Minimum: %.2f ms", minFrameTime), 520, 35, 20, GREEN);
			 DrawText(TextFormat("Maximum: %.2f ms", maxFrameTime), 520, 60, 20, GREEN);
			 DrawText(TextFormat("Frames: %.d ms", frameCount), 520, 85, 20, GREEN);

			 DrawText(TextFormat("Update: %.2f us", updateTime), 250, 510, 20, GREEN);
			 DrawText(TextFormat("Avg Update: %.2f us", averageUpdateTime), 250, 535, 20, GREEN);
			 DrawText(TextFormat("Max Update: %.2f us", maxUpdateTime), 250, 560, 20, GREEN);
		 }

		 EndDrawing(); 

	}


	CloseWindow();
}

