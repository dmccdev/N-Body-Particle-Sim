#pragma once
#include "particlestate/ParticlesState.hpp"

class Euler
{
public:
    void update(ParticlesState &particles, double dt);
};