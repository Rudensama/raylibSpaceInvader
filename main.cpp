#include <raylib.h>
#include "game.h"
#include <string>

std::string FormatWithLeadingZeros(int number, int width)
{
	std::string numberText = std::to_string(number);
	int leadingZeros = width - numberText.length();
	numberText = std::string(leadingZeros, '0') + numberText;
	return numberText;
}

int main()
{
	Color grey = { 29, 29, 27, 255 };
	Color yellow = { 243, 216, 63, 255 };
	int offset = 50;
	int windowWidth = 750;
	int windowHeight = 700;

	InitWindow(windowWidth + offset, windowHeight + 2 * offset, "raylib Space Invader");
	InitAudioDevice();

	Font font = LoadFontEx("font/monogram.ttf", 64, 0, 0);
	Texture2D spaceshipImage = LoadTexture("graphics/spaceship.png");

	SetTargetFPS(60);

	Game game = Game();

	while (WindowShouldClose() == false)
	{
		UpdateMusicStream(game.music);
		game.HandleInput();
		game.Update();

		BeginDrawing();
		ClearBackground(grey);

		DrawRectangleRoundedLinesEx({ 10, 10, 780, 780 }, 0.1f, 20, 2, yellow);
		DrawLineEx({ 25, 730 }, { 775, 730 }, 3, yellow);
		if (game.run)
		{
			DrawTextEx(font, "LEVEL 1", { 570, 740 }, 34, 2, yellow);
		}
		else
		{
			DrawTextEx(font, "GAME OVER", { 570, 740 }, 34, 2, yellow);
		}
		
		float x = 50.0f;
		for (int i = 0; i < game.lives; i++)
		{
			DrawTextureV(spaceshipImage, { x, 745 }, WHITE);
			x += 50.0f;
		}

		DrawTextEx(font, "SCORE", { 50, 15 }, 34, 2, yellow);
		std::string scoreText = FormatWithLeadingZeros(game.score, 5);
		DrawTextEx(font, scoreText.c_str(), {50, 40}, 34, 2, yellow);

		DrawTextEx(font, "HIGH SCORE", { 570, 15 }, 34, 2, yellow);
		std::string highScoreText = FormatWithLeadingZeros(game.highScore, 5);
		DrawTextEx(font, highScoreText.c_str(), { 655, 40 }, 34, 2, yellow);

		game.Draw();
		EndDrawing();
	}

	CloseAudioDevice();
	CloseWindow();
}