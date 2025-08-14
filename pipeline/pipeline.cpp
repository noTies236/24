#include "pipeline.h"
#include "../debug/debug.h"
#include "../asset/manageVao.h"

GLuint pipeline::Program = 0;

void pipeline::GL_defineVertex(std::vector<GLfloat> data, GLuint& VAO, GLuint& VBO) 
{
	glCreateVertexArrays(1, &VAO);
	GL::debug();

	glBindVertexArray(VAO);
	GL::debug();

	glCreateBuffers(1, &VBO);
	GL::debug();

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	GL::debug();

	glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat) * data.size(), data.data(), GL_STATIC_DRAW);
	GL::debug();

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE,	sizeof(GL_FLOAT) * 6, (void*)0);
	glEnableVertexAttribArray(1);
	GL::debug();

	glBindVertexArray(0);
}

std::string pipeline::GL_loadShaderAsString(const std::string& file)
{
	// [ ] later deploy a function (at GL namespace) to check the file extention .glsl

	std::string result = "";
	std::string line = "";
	std::ifstream myFile(file.c_str());

	if (myFile.is_open()) {
		while (std::getline(myFile, line)) {
			result += line + "\n";

		}
			
		myFile.close();
	}	
			std::cout << result << "\n";

	return result;
}

GLuint pipeline::GL_compileShader(GLuint type, std::string& source)
{
	GLuint programID{};

	if (type == GL_VERTEX_SHADER) {
		programID = glCreateShader(type);
	}
	else if (type == GL_FRAGMENT_SHADER) {
		programID = glCreateShader(type);
	} 
	else {
		std::cout << "something went wrong!!!: " << "GL_compileShader();" << "\n";
	}

	const char* src = source.c_str();

	glShaderSource(programID, 1, &src, nullptr);

	glCompileShader(programID);

	/*GLint success;
	glGetShaderiv(programID, GL_COMPILE_STATUS, &success);
	if (!success) {
		char infoLog[512];
		glGetShaderInfoLog(programID, 512, NULL, infoLog);
		std::cerr << "Erro compilando shader: " << infoLog << "\n";
	}*/

	return programID;
}

// MAYBE down the road I will change the parameters. It will get data, shader.vert and VAO/IBO/VBO
GLuint pipeline::GL_createProgram()
{
	GLuint Program = glCreateProgram();

	std::string vertexShaderAsString = GL_loadShaderAsString("./shader/triangleVert.glsl");
	std::string fragmentShaderAsString = GL_loadShaderAsString("./shader/triangleFrag.glsl");

	GLuint vertexID = GL_compileShader(GL_VERTEX_SHADER, vertexShaderAsString);
	GLuint fragmentID = GL_compileShader(GL_FRAGMENT_SHADER, fragmentShaderAsString);

	glAttachShader(Program, vertexID);
	GL::debug();

	glAttachShader(Program, fragmentID);
	GL::debug();
	
	glLinkProgram(Program);
	GL::debug();
	
	return Program;
}

void pipeline::GL_preDraw()
{
	glClearColor(0.7f, 0.3f, 0.5f, 0.7f);
	GL::debug();

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	GL::debug();
}

void pipeline::GL_render()
{
	glUseProgram(Program);
	glBindVertexArray(managerVao::triangle);
	glDrawArrays(GL_TRIANGLES, 0, 24);
}

// [x] i alredyy shoot the pic
// [x] find the bug                   
// [x] add shaders					
// [x] render the triangle		
// [ ] commit				working on...
// [ ] add to github
// [ ] create the readme