// precompiled header file
#include "pch.h"

#include <iostream>
#include <string>
#include <ctime>

#include "core.h"
#ifdef _WIN32
extern "C" {
	__declspec(dllexport) unsigned long NvOptimusEnablement = 1;
	__declspec(dllexport) unsigned long AmdPowerXpressRequestHighPerformance = 1;
}
#endif

int main(int argc, char* args[])
{
	


	// seed the pseudo random number generator
	srand(static_cast<unsigned int>(time(nullptr)));

	// Initialize SDL and OpenGL in core.cpp
	Initialize();

	// Event loop
	Run();

	// Clean up SDL and OpenGL in core.cpp
	Cleanup();

	return 0;
}