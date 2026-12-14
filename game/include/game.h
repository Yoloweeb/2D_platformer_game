#pragma once

#include "engine/pch.h"

#pragma region gameInformation

std::string g_WindowTitle{ "DAE12 Mai Andy, Pavlova Ema - platformer roguelike" };
float g_WindowWidth{ 1280.f };
float g_WindowHeight{ 720.f };

#pragma endregion gameInformation

#pragma region myEnums

enum class TileType {
	Floor,
	Wall,
	Exit,
	PlayerSpawn,
	Empty
};

#pragma endregion

#pragma region myStructs
struct Sprite {

	utils::Texture texture;
	int cols;
	int frames;
	float frameTime;
	float accumulatedTime;
	int currentFrame;

};



#pragma endregion

#pragma region myVariables

int g_GridWidth{ 20 };
int g_GridHeight{ 12 };

TileType** g_pGrid{ nullptr };
const int nrCharacterTexture{ 5 };
utils::Texture g_ArrCharacterTexture[nrCharacterTexture]{};

const float g_MaxHealth{ 100.f };
float g_currentHealth{};

#pragma endregion

#pragma region gameFunctions
void Start();
void Draw();
void Update(float elapsedSec);
void End();
#pragma endregion gameFunctions

#pragma region inputHandling
void OnKeyDownEvent(SDL_Keycode key);
void OnKeyUpEvent(SDL_Keycode key);
void OnMouseMotionEvent(const SDL_MouseMotionEvent& e);
void OnMouseDownEvent(const SDL_MouseButtonEvent& e);
void OnMouseUpEvent(const SDL_MouseButtonEvent& e);
#pragma endregion inputHandling

#pragma region myFunctionDeclarations

void AllocateGrid();
void FreeGrid();

#pragma endregion
