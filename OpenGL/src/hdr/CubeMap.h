#pragma once
#include <vector>
#include "VertexArray.h"
#include "VertexBuffer.h"
#include "ShaderProgram.h"

#ifndef STB_IMAGE_IMPLEMENTATION
	#include <STB_IMAGE/stb_image.h>
#endif

class CubeMap
{
private:
	unsigned int textureID;
	std::vector<std::string> facesPath;
	VertexArray*   VAO;
	ElementBuffer* VBO;
public:
	CubeMap(std::vector<std::string> facesPath);
	void LoadCubeMap();
	void Draw(ShaderProgram shaderProgram);
	unsigned int GetTextureID() { return textureID; }
	unsigned int GetVAO() { return VAO->GetId(); }
};

