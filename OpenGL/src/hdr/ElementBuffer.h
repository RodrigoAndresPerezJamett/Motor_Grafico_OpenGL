#pragma once

#include <vector>

#include "commons.h"
#include "sVertex.h"


class ElementBuffer
{
protected:
	unsigned int id;
	unsigned int stride;
	unsigned int numOfVec = 0;
	unsigned int GetId() { return id; }
public:
	ElementBuffer();
	ElementBuffer(unsigned int numOfVec);
	~ElementBuffer();
	template <typename T>
	void BindData(unsigned int target, T* data, unsigned int dataLarge, Usage usage);
	
	template <typename T>
	void BindData(unsigned int target, std::vector<T>* data, Usage usage);
	virtual void SetAttribPointer(unsigned int attributeIndex, unsigned int vecX) {};
};

template void ElementBuffer::BindData<sVertex>(unsigned int target, std::vector<sVertex>* data, Usage usage);
template void ElementBuffer::BindData<float>(unsigned int target, std::vector<float>* data, Usage usage);
template void ElementBuffer::BindData<unsigned int>(unsigned int target, std::vector<unsigned int>* data, Usage usage);

template void ElementBuffer::BindData<unsigned int>(unsigned int target, unsigned int* data, unsigned int dataLarge, Usage usage);
template void ElementBuffer::BindData<float>(unsigned int target, float* data, unsigned int dataLarge, Usage usage);
template void ElementBuffer::BindData<std::vector<sVertex>>(unsigned int target, std::vector<sVertex>* data, unsigned int dataLarge, Usage usage);
template void ElementBuffer::BindData<std::vector<unsigned int>>(unsigned int target, std::vector<unsigned int>* data, unsigned int dataLarge, Usage usage);