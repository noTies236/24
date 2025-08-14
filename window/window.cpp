#include "window.h"
#include "glad/glad.h"
#include <SDL3/SDL.h>
#include <iostream>
#include "../pipeline/pipeline.h"
#include "../asset/manageVao.h"
#include "../asset/manageVbo.h"

SDL_Window* WindowApplication::window = nullptr;

void WindowApplication::setupSdl()
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cout << "SDL was not initialized!\n";
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

    WindowApplication::window = SDL_CreateWindow("hell ye", 680, 480, SDL_WINDOW_OPENGL);

    if (window == nullptr) {
        std::cout << "Window was not created!\n";
    }

    SDL_GL_CreateContext(window);
    setupGlad();
}

void WindowApplication::setupGlad()
{
    if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) {
        std::cout << "Failed to initialize GLAD\n";
    }
}

void WindowApplication::setupWindow()
{
    setupSdl();

    bool running = true;
    SDL_Event event;

    std::vector<GLfloat> vertexHouse{
        // triangle 1		color
        0.5, 0.6, 0.0,		0.1, 0.0, 0.0,
        0.0, 0.3, 0.0,		0.0, 0.1, 0.0,
        0.3, 0.0, 0.0,		0.0, 0.0, 0.1,

        // triangle 2		color 
        0.5, 0.6, 0.0,		0.1, 0.0, 0.0,
        0.8, 0.4, 0.0,		0.0, 0.1, 0.0,
        0.3, 0.0, 0.0,		0.0, 0.0, 0.1,

        // triangle 3
         0.0, 0.3, 0.0,		1.0, 0.0, 0.0,
        -0.3, 0.0, 0.0,		0.0, 1.0, 0.0,
         0.3, 0.0, 0.0,		0.0, 0.0, 1.0,

         // triangle 4
         -0.3,  0.0, 0.0,	0.5, 0.0, 0.5,
          0.3,  0.0, 0.0,	0.1, 0.0, 0.1,
          0.0, -0.3, 0.0,	0.5, 0.1, 0.5,

          // triangle 5
          -0.3,  0.0, 0.0,	0.5, 0.0, 0.5,
          -0.3, -0.3, 0.0,	0.1, 0.0, 0.1,
           0.0, -0.3, 0.0,	0.5, 0.1, 0.5,

           // triangle 6
           0.3,  0.0, 0.0,		0.5, 0.0, 0.5,
           0.0, -0.3, 0.0,		0.5, 0.0, 0.5,
           0.3, -0.3, 0.0,		0.1, 0.1, 0.1,

           // triangle 7
           0.8,  0.4, 0.0,		0.5, 0.6, 0.0,
           0.3,  0.0, 0.0,		0.0, 0.4, 0.0,
           0.3, -0.3, 0.0,		0.3, 0.0, 0.7,

           // triangle 8
           0.8,  0.4, 0.0,		0.5, 0.6, 0.0,
           0.8,  0.2, 0.0,		0.0, 0.4, 0.0,
           0.3, -0.3, 0.0,		0.3, 0.0, 0.7,
    };

    pipeline::GL_defineVertex(vertexHouse, managerVao::triangle, managerVbo::triangle);
    pipeline::Program = pipeline::GL_createProgram();
    
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }
        
        pipeline::GL_preDraw();
        pipeline::GL_render();

        SDL_GL_SwapWindow(window);
    }

    SDL_DestroyWindow(window);
    SDL_Quit();
}