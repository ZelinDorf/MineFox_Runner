#pragma once
#include "pch.h"
#include "Chunk.h"

class JumpChunk : public Chunk
{
public:
	void Create(gce::Vector3f32 enterPointPos) override;
};

