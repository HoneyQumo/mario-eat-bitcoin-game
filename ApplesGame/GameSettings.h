#pragma once
#include <string>

namespace ApplesGame
{
	// Resources path
	const std::string RESOURCES_PATH = "Resources/";

	// Game settings constants
	const float PLAYER_SIZE = 30.f;
	const float APPLE_SIZE = 80.f;
	const float INITIAL_SPEED = 120.f;
	const float ACCELERATION = 5.f; // For each eaten apple player speed will be increased by this value
	const int NUM_APPLES = 100;
	const unsigned int SCREEN_WIDTH = 1920;
	const unsigned int SCREEN_HEGHT = 1080;
}
