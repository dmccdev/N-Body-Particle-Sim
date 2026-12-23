#pragma once

#include <Eigen/Dense>
#include "particlestate/ParticlesState.hpp"


using Vec = Eigen::VectorXd;

class Rk4
{
public:
    Vec virtualX;
    Vec virtualY;
    Vec kv1X, kv1Y, kr1X, kr1Y;
    Vec kv2X, kv2Y, kr2X, kr2Y;
    Vec kv3X, kv3Y, kr3X, kr3Y;
    Vec kv4X, kv4Y, kr4X, kr4Y;
    Rk4(int number_of_particles);
    void update(ParticlesState &particles, double dt);
    void update_virtual_position(const ParticlesState &particles, const Vec &particle_slopeX, const Vec &particle_slopeY, double dt);
private:
    void calculate_slopes(const ParticlesState &particles, double dt);
};
