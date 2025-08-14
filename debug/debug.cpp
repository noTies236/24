#include "debug.h"

void GL::debug()
{
	GLenum erro; // GLenum: retorna um tipo de dado específico do OpenGL para enumerações.

	while ((erro = glGetError()) != GL_NO_ERROR) {
		std::cout << "erro" << erro << "\n";
	}
}