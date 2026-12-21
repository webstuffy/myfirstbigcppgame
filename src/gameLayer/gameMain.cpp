#include "gameMain.h"
#include <raylib.h>
#include <platform/asserts.h>
struct GameData
{
	float positionX = 100;
	float positionY = 100;
} gameData;

bool initGame()
{
	return true;
}

bool updateGame()
{
	if (IsKeyDown(KEY_A)) { gameData.positionX -= 200 * GetFrameTime(); };
	if (IsKeyDown(KEY_D)) { gameData.positionX += 200 * GetFrameTime(); };
	if (IsKeyDown(KEY_W)) { gameData.positionY -= 200 * GetFrameTime(); };
	if (IsKeyDown(KEY_S)) { gameData.positionY += 200 * GetFrameTime(); };

	DrawRectangle(gameData.positionX, gameData.positionY, 50, 50, { 255,0,200,255 });
	return true;
}

void closeGame()
{
}