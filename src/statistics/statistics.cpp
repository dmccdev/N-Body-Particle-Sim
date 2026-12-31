#include "statistics.hpp"

Statistics::Statistics(double dt, double G, double frame_calculation_interval, double EPSILON)
    : frame_calculation_interval(frame_calculation_interval),
      dt(dt),
      G(G),
      EPSILON(EPSILON),
      EPSILON_SQUARED(EPSILON*EPSILON)
{
    linear_momentumX = 0.0;
    linear_momentumY = 0.0;
    total_energy = 0.0;
    total_kinetic_energy = 0.0;
    total_potential_energy = 0.0;
    energy_error = 0;
    
}

void Statistics::calculate_statistics(const ParticlesState &particles)
{
    //Reset Statistics
    linear_momentumX = 0.0;
    linear_momentumY = 0.0;
    total_energy = 0.0;
    total_kinetic_energy = 0.0;
    total_potential_energy = 0.0;
    energy_error = 0;

    //Calculate Linear Momentum & Total Kinetic Energy

    #pragma omp parallel for reduction(+:linear_momentumX,linear_momentumY,angular_momentum,total_kinetic_energy)

    for(int i = 0; i < particles.particles_count; i++)
    {
        linear_momentumX += particles.mass[i] * particles.velocityX[i];
        linear_momentumY += particles.mass[i] * particles.velocityY[i];

        angular_momentum += particles.mass[i] * (particles.X[i] * particles.velocityY[i] - particles.Y[i] * particles.velocityX[i]);

        total_kinetic_energy += 0.5 * particles.mass[i] * (particles.velocityX[i] * particles.velocityX[i] + particles.velocityY[i] * particles.velocityY[i]);
    }


    //Calculating Potential Energy
    for(int i{0};  i < particles.particles_count; i++)
    {
        for(int j{i + 1}; j < particles.particles_count; j++)
        {   
            const double displacementX = particles.X[j] - particles.X[i];
            const double displacementY = particles.Y[j] - particles.Y[i];

            const double distance_squared = displacementX*displacementX + displacementY*displacementY;
            if(distance_squared > 0.0)
            {
                total_potential_energy -= G * particles.mass[i] * particles.mass[j] / std::sqrt(distance_squared + EPSILON_SQUARED);
            }
        }
    }   

    //Calculating Total Energy
    total_energy = total_kinetic_energy + total_potential_energy;

    //Calculating Errors
    energy_error = std::abs((total_energy - initial_total_energy) / initial_total_energy) * 100;
    linear_momentum_errorX = std::abs((linear_momentumX - initial_linear_momentumX) / initial_linear_momentumX) * 100;
    linear_momentum_errorY = std::abs((linear_momentumY - initial_linear_momentumY) / initial_linear_momentumY) * 100;
}

void Statistics::update_statistics(const ParticlesState &particles, int &frame_counter)
{
    if (!is_initial_statistics_calculated && is_initial_state_captured)
    {
        calculate_initial_statistics();
    }

    if(frame_counter >= frame_calculation_interval)
    {
        calculate_statistics(particles);
        frame_counter = 0;
    }
}

void Statistics::get_initial_particle_state(const ParticlesState &particles)
{
    initial_positionX = particles.X;
    initial_positionY = particles.Y;
    initial_velocityX = particles.velocityX;
    initial_velocityY = particles.velocityY;
    initial_mass = particles.mass;
    is_initial_state_captured = true;
    is_initial_statistics_calculated = false;
}

void Statistics::calculate_initial_statistics()
{
    initial_linear_momentumX = 0.0;
    initial_linear_momentumY = 0.0;
    initial_angular_momentum = 0.0;
    initial_total_kinetic_energy = 0.0;
    initial_total_potential_energy = 0.0;
    initial_total_energy = 0.0;

    energy_error = 0.0;
    linear_momentum_errorX = 0.0;
    linear_momentum_errorY = 0.0;   

    const int number_of_particles { static_cast<int>(initial_mass.size()) };

    //Calculating Inital Linear Momentum and Initial Total Kinetic Energy
    #pragma omp parallel for reduction(+:initial_linear_momentumX,initial_linear_momentumY,initial_angular_momentum,initial_total_kinetic_energy)

    for(int i = 0; i < number_of_particles; i++)
    {
        initial_linear_momentumX += initial_mass[i] * initial_velocityX[i];
        initial_linear_momentumY += initial_mass[i] * initial_velocityY[i];

        initial_total_kinetic_energy += 0.5 * initial_mass[i] * (initial_velocityX[i] * initial_velocityX[i] + initial_velocityY[i] * initial_velocityY[i]);
    }


    //Calculating Initial Potential Energy
    for(int i{0};  i < number_of_particles; i++)
    {
        for(int j{i + 1}; j < number_of_particles; j++)
        {   
            const double displacementX { initial_positionX[j] - initial_positionX[i] };
            const double displacementY { initial_positionY[j] - initial_positionY[i] };

            const double distance_squared { displacementX*displacementX + displacementY*displacementY };
            if(distance_squared > 0)
            {
                initial_total_potential_energy -= G * initial_mass[i] * initial_mass[j] / std::sqrt(distance_squared + EPSILON_SQUARED); 
            }
        }
    }
    //Calculating Initial Total Energy
    initial_total_energy = initial_total_potential_energy + initial_total_kinetic_energy;
    is_initial_statistics_calculated = true;

    //Remove Stored Initial particle data
    initial_positionX.resize(0);
    initial_positionY.resize(0);
    initial_velocityX.resize(0);
    initial_velocityY.resize(0);
    initial_mass.resize(0);
    is_initial_state_captured = false;
}
