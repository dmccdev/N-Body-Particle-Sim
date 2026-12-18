#pragma once
#include "particlestate/ParticlesState.hpp"



class Verlet
{
public:
    Vec nextAccelerationX;
    Vec nextAccelerationY;
    void Initiate(const ParticlesState &particles);
    void Update(ParticlesState &particles, double dt);

};
