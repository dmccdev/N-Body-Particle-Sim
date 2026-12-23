#include "pairwise.hpp"
#include <random>
#include "integrator/Euler.hpp"
#include "integrator/Verlet.hpp"
#include "integrator/Rk4.hpp"



Pairwise::Pairwise(int particles_count, int integrator_number, int particle_config_number, double dt):
particles_count(particles_count),
integrator_number(integrator_number),
particle_config_number(particle_config_number),
particles(particles_count),
rk4_integrator(particles_count),
dt(dt),
stats(dt, 1.0, 300, 0.5)
{
}

void Pairwise::initialise_particles()
{
    switch(particle_config_number) //Initalise Particle Configuration
    {
    case 1:
        particles.single_star();
        break;
    case 2:
        particles.binary_star();
        break;
    case 3:
        particles.galaxy();
        break;
    }

    stats.get_initial_particle_state(particles);

    switch(integrator_number) //Initialise Integrator
    {
    case 1:
        break;
    case 2:
        calculate_accelerations(particles.X, particles.Y, particles.accelerationX, particles.accelerationY, particles.mass);
        verlet_integrator.initiate(particles);
        break;
    case 3:
        break;
    }
}

void Pairwise::update(bool statistics_enabled)
{
    if (statistics_enabled)
    {
        frame_counter++;
    }

    switch(integrator_number)
    {
    case 1: //Euler

        calculate_accelerations(particles.X, particles.Y, particles.accelerationX, particles.accelerationY, particles.mass);

        euler_integrator.update(particles, dt);

        particles.draw();
        break;

    case 2: //Velocity Verlet

        particles.accelerationX = verlet_integrator.next_accelerationX;
        particles.accelerationY = verlet_integrator.next_accelerationY;

        particles.X = particles.X + particles.velocityX*dt + dt*dt *0.5*particles.accelerationX;
        particles.Y = particles.Y + particles.velocityY*dt + dt*dt *0.5*particles.accelerationY;

        calculate_accelerations(particles.X, particles.Y, verlet_integrator.next_accelerationX, verlet_integrator.next_accelerationY, particles.mass);

        particles.velocityX = particles.velocityX + 0.5 * (particles.accelerationX + verlet_integrator.next_accelerationX)*dt;
        particles.velocityY = particles.velocityY + 0.5 * (particles.accelerationY + verlet_integrator.next_accelerationY)*dt; 

        particles.draw();
        break;

    case 3: //RK4

        //Calculate acceleration
        calculate_accelerations(particles.X, particles.Y, particles.accelerationX, particles.accelerationY, particles.mass);

        //K1
        rk4_integrator.kv1X = particles.accelerationX;
        rk4_integrator.kv1Y = particles.accelerationY;
        rk4_integrator.kr1X = particles.velocityX;
        rk4_integrator.kr1Y = particles.velocityY;
        rk4_integrator.update_virtual_position(particles, rk4_integrator.kr1X, rk4_integrator.kr1Y, dt/2);
        

        //K2
        calculate_accelerations(rk4_integrator.virtualX, rk4_integrator.virtualY, rk4_integrator.kv2X, rk4_integrator.kv2Y, particles.mass);
        rk4_integrator.kr2X = particles.velocityX + dt/2 * rk4_integrator.kv1X;
        rk4_integrator.kr2Y = particles.velocityY + dt/2 * rk4_integrator.kv1Y;
        rk4_integrator.update_virtual_position(particles, rk4_integrator.kr2X, rk4_integrator.kr2Y, dt/2);


        //K3
        calculate_accelerations(rk4_integrator.virtualX, rk4_integrator.virtualY, rk4_integrator.kv3X, rk4_integrator.kv3Y, particles.mass);
        rk4_integrator.kr3X = particles.velocityX + dt/2 * rk4_integrator.kv2X;
        rk4_integrator.kr3Y = particles.velocityY + dt/2 * rk4_integrator.kv2Y;
        rk4_integrator.update_virtual_position(particles, rk4_integrator.kr3X, rk4_integrator.kr3Y, dt);

        //K4
        calculate_accelerations(rk4_integrator.virtualX, rk4_integrator.virtualY, rk4_integrator.kv4X, rk4_integrator.kv4Y, particles.mass);
        rk4_integrator.kr4X = particles.velocityX + dt * rk4_integrator.kv3X;
        rk4_integrator.kr4Y = particles.velocityY + dt * rk4_integrator.kv3Y;

        rk4_integrator.update(particles, dt);

        particles.draw();
        break;
    }
    if (statistics_enabled)
    {
        stats.update_statistics(particles, frame_counter);
    }
}


void Pairwise::calculate_accelerations(const Vec &positionX, const Vec &positionY, Vec &accelerationX, Vec &accelerationY, const Vec &mass) const

{
    const int number_of_particles = positionX.size();
    accelerationX.setZero();
    accelerationY.setZero();

    #pragma omp parallel for

    for(int i = 0;  i < number_of_particles; i++)
    {
        for(int j = i + 1; j < number_of_particles; j++)
        {   
            const double displacementX = positionX[j] - positionX[i];
            const double displacementY = positionY[j] - positionY[i];

            const std::array<double, 2> delta_accelerations = calculate_acceleration(displacementX, displacementY);

            const double delta_accelerationX = delta_accelerations[0];
            const double delta_accelerationY = delta_accelerations[1];

            accelerationX[i] += mass[j] * delta_accelerationX;
            accelerationY[i] += mass[j] * delta_accelerationY;

            accelerationX[j] -= mass[i] * delta_accelerationX;
            accelerationY[j] -= mass[i] * delta_accelerationY;
        }
    }
}

std::array<double, 2> Pairwise::calculate_acceleration(double displacementX, double displacementY) const

{
    const double distance_squared = displacementX*displacementX + displacementY*displacementY;
    const double denominator =  (distance_squared + epsilon_squared);
    const double factor = G / std::sqrt(denominator*denominator*denominator);
    const double delta_accelerationX = factor * displacementX;
    const double delta_accelerationY = factor * displacementY;

    return std::array<double, 2> {delta_accelerationX, delta_accelerationY};
}

