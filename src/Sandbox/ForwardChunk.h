#pragma once
#include "Chunk.h"

class ForwardChunk : public Chunk
{
public:
    void Create(gce::Vector3f32 enterPointPos) override;
};

