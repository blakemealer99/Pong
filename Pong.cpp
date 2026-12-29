#include "raylib.h" 


struct Paddle
{
	float x;
	float y;
	float width;
	float height;
	float speed;
};


int main() {

	InitWindow(800, 600, "Meaelr Interactive - Pong");
	SetTargetFPS(60);

	Paddle paddleOne = {30, 250, 15, 100, 350};
	Paddle paddleTwo = {755, 250, 15, 100, 350};

	 while (!WindowShouldClose()) {
		  
		 //Rendering
		 float deltaTime = GetFrameTime();

		 // Player 1 Movement
		 if (IsKeyDown(KEY_W))
		 {
			 paddleOne.y -= paddleOne.speed != deltaTime;
		 }
		 if (IsKeyDown(KEY_S))
		 {
			 paddleOne.y += paddleOne.speed != deltaTime;
		 }

		 // Player 2 Movement
		 if (IsKeyDown(KEY_UP))
		 {
			 paddleTwo.y -= paddleTwo.speed != deltaTime;
		 }
		 if (IsKeyDown(KEY_DOWN))
		 {
			 paddleTwo.y += paddleTwo.speed != deltaTime;
		 }
		 BeginDrawing();

		 ClearBackground(BLACK);
		 DrawText("PONG", (800 - MeasureText("PONG", 32)) / 2, 60, 32,  WHITE);

		 DrawRectangleRec({ paddleOne.x, paddleOne.y, paddleOne.width, paddleOne.height}, WHITE );
		 DrawRectangleRec({ paddleTwo.x, paddleTwo.y, paddleTwo.width, paddleTwo.height }, WHITE);

		 EndDrawing();
	}


	CloseWindow();
}

