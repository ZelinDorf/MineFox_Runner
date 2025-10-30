#pragma once
#include "Chunk.h"

class StartChunk : public Chunk
{

public:
    void Create(gce::Vector3f32 enterPointPos) override;

};

