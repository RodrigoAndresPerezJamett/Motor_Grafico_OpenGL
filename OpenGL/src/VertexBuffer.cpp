#include "hdr/VertexBuffer.h"

void VertexBuffer::SetAttribPointer(unsigned int attributeIndex, unsigned int vecX)
{
	glEnableVertexAttribArray(attributeIndex);
	glVertexAttribPointer(attributeIndex, vecX, GL_FLOAT, GL_FALSE, this->stride, (void*)(this->offSet * sizeof(float)));
	this->offSet += vecX;
}
