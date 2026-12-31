#pragma once

#include "particlestate/ParticlesState.hpp"



class Statistics
{
public:
int frame_rate {};
const double frame_calculation_interval {};

const double dt {};
const double G {};
const double EPSILON {};
const double EPSILON_SQUARED {};

double total_energy {};
double energy_error {};

double linear_momentumX {};
double linear_momentumY {};
double linear_momentum_errorX {};
double linear_momentum_errorY {};


double angular_momentum {};
double angular_momentum_error {};

double total_kinetic_energy {};
double total_potential_energy {}; 

double initial_total_kinetic_energy {};
double initial_total_potential_energy {};
double initial_total_energy;

double initial_linear_momentumX {};
double initial_linear_momentumY {};

double initial_angular_momentum {};


Statistics(double dt, double G, double frame_calculation_interval, double EPSILON);

void calculate_statistics(const ParticlesState &particles);
void update_statistics(const ParticlesState &particles, int &frame_counter);
void get_initial_particle_state(const ParticlesState &particles);

private:
Vec initial_positionX {};
Vec initial_positionY {};
Vec initial_velocityX {};
Vec initial_velocityY {};
Vec initial_mass {}; 
bool is_initial_state_captured { false };
bool is_initial_statistics_calculated { false };

void calculate_initial_statistics();
};
