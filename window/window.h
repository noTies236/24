#pragma once

#include "SDL3/SDL.h"
#include "iostream"
#include "glad/glad.h"

namespace WindowApplication {
	extern SDL_Window* window;
	void setupSdl();
	void setupWindow();
	void setupGlad();	
}