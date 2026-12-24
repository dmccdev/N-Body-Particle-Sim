#pragma once
#include "particlestate/ParticlesState.hpp"
#include "integrator/Euler.hpp"
#include "integrator/Verlet.hpp"
#include "integrator/Rk4.hpp"
#include "quadtree.hpp"
#include "statistics/statistics.hpp"

class BarnesHut
{
public:
    BarnesHut(int particles_count, int integrator_number, int particle_config_number, double dt);

    void initialise_particles();
    void calculate_accelerations(const Vec &positionX, const Vec &positionY, Vec &accelerationX, Vec &accelerationY, const Vec &mass);

    Euler euler_integrator;
    Verlet verlet_integrator;
    Rk4 rk4_integrator;

    ParticlesState particles;
    QuadTree quadtree;
    Statistics stats;
    
    void update(bool statistics_enabled);

    void calculate_acceleration(int node_index, int particle_index, const Vec &positionX, const Vec &positionY, Vec &accelerationX, Vec &accelerationY, const Vec &mass) const;

    const int particle_count {};
    const int integrator_number {};
    const int particle_config_number {};
    int frame_counter { 0 };

    const double dt {};
    static constexpr double G { 1.0 };

    static constexpr double EPSILON { 0.5 };
    static constexpr double EPSILON_SQUARED { EPSILON*EPSILON };

    static constexpr double THETA { 0.5 };
    static constexpr double THETA_SQUARED { THETA*THETA };

};
