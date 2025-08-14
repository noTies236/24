#version 410 core

layout (location = 1) in vec3 aPos;

out vec3 vcolor;

void main() 
{
	gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0f);
	vcolor =  vec3(aPos);
}