#pragma once

#include "particlestate/ParticlesState.hpp"
#include "integrator/Euler.hpp"
#include "integrator/Verlet.hpp"
#include "integrator/RK4.hpp"
#include "statistics/statistics.hpp"



class Pairwise

{
public:

    Euler euler_integrator;
    Verlet verlet_integrator;
    Rk4 rk4_integrator;
    Statistics stats;

    ParticlesState particles;
    Pairwise(int particles_count, int integrator_number, int particle_config_number, double dt);
    void initialise_particles();
    void update(bool statistics_enabled);

    void calculate_accelerations(const Vec &positionX, const Vec &positionY, Vec &accelerationX, Vec &accelerationY, const Vec &mass) const;
    std::array<double, 2> calculate_acceleration(double displacementX, double displacementY) const;

    const int particles_count {};
    const int integrator_number {};
    const int particle_config_number {};
    int frame_counter { 0 };

    const double dt;
    static constexpr double G { 1.0 };
    static constexpr double EPSILON { 0.5 };
    static constexpr double EPSILON_SQUARED { EPSILON*EPSILON };


};
