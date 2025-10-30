#pragma once
#include "pch.h"
#include "Chunk.h"

class LollipopChunk : public Chunk
{
public:
	void Create(gce::Vector3f32 enterPointPos) override;
};

