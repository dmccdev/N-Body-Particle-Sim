#pragma once
#include "particlestate/ParticlesState.hpp"



class Verlet
{
public:
    Vec next_accelerationX;
    Vec next_accelerationY;
    void initiate(const ParticlesState &particles);
    void update(ParticlesState &particles, double dt);

};
