#pragma once
#include "pch.h"
#include "Chunk.h"

class S_Chunk : public Chunk
{
public:
	void Create(gce::Vector3f32 enterPointPos) override;
};

