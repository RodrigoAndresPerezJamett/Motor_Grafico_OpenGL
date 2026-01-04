#include "hdr\Mesh.h"


Mesh::Mesh(std::vector<sVertex> vertices, std::vector<unsigned int> indices, std::vector<sTexture> textures)
{
	this->vertices = vertices;
	this->indices  = indices;
	this->textures = textures;

	VAO = new VertexArray();
	VBO = new VertexBuffer(vertices.size());
	EBO = new ElementBuffer();

	SetupMesh();
}

void Mesh::Draw(ShaderProgram& shaderProgram)
{
	unsigned int diffuseNr = 1;
	unsigned int specularNr = 1;
	for (unsigned int i = 0; i < textures.size(); i++)
	{
		glActiveTexture(GL_TEXTURE0 + i); // activate proper texture unit before binding
		// retrieve texture number (the N in diffuse_textureN)
		std::string number;
		std::string name = textures[i].type;
		if (name == "texture_diffuse")
			number = std::to_string(diffuseNr++);
		else if (name == "texture_specular")
			number = std::to_string(specularNr++);
		
		shaderProgram.SetUniform(("material." + name + number).c_str(), i);
		shaderProgram.SetUniform("material.shininess", 32.0f);
		glBindTexture(GL_TEXTURE_2D, textures[i].id);
	}

	glActiveTexture(GL_TEXTURE0);

	// draw mesh
	VAO->OnOff(1);
	glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
	VAO->OnOff();
}

void Mesh::SetupMesh()
{

	//glBindVertexArray(VAO);
	VAO->OnOff(1);
	
	VBO->BindData(GL_ARRAY_BUFFER, &vertices, Usage::setOnce_usedManyTimes);	
	EBO->BindData(GL_ELEMENT_ARRAY_BUFFER, &indices, Usage::setOnce_usedManyTimes);
	
	
	// vertex positions
	VBO->SetAttribPointer(0, 3);
	
	// vertex normals
	VBO->SetAttribPointer(1, 3);

	// vertex texture coords
	VBO->SetAttribPointer(2, 2);

	//glBindVertexArray(0);
	VAO->OnOff();
}
