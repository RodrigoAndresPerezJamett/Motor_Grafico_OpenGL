#pragma once
#include <string>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "VertexArray.h"
#include "ElementBuffer.h"
#include "VertexBuffer.h"
#include "ShaderProgram.h"

#include "sVertex.h"
#include "sTexture.h"

class Mesh
{
	public:
		// mesh data
		std::vector<sVertex>       vertices;
		std::vector<unsigned int>  indices;
		std::vector<sTexture>      textures;

		Mesh(std::vector<sVertex> vertices, std::vector<unsigned int> indices, std::vector<sTexture> textures);
		void Draw(ShaderProgram &shaderProgram);
	private:
		//  render data
		VertexArray*   VAO;
		ElementBuffer* VBO;
		ElementBuffer* EBO;
		void SetupMesh();
};

