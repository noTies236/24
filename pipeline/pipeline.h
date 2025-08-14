#include "glad/glad.h"
#include "iostream"
#include "vector"
#include "fstream"
#include "string"


namespace pipeline {
	extern GLuint Program;

	void GL_defineVertex(std::vector<GLfloat> data, GLuint& VAO, GLuint& VBO);
	std::string GL_loadShaderAsString(const std::string& file);
	GLuint GL_compileShader(GLuint type, std::string& source);
	GLuint GL_createProgram();
	void GL_preDraw();
	void GL_render();
}