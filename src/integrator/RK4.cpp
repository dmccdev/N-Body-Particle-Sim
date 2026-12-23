#include "Rk4.hpp"


Rk4::Rk4(int number_of_particles) :
virtualX(number_of_particles),
virtualY(number_of_particles),
kv1X(number_of_particles), kv1Y(number_of_particles), kr1X(number_of_particles), kr1Y(number_of_particles),
kv2X(number_of_particles), kv2Y(number_of_particles), kr2X(number_of_particles), kr2Y(number_of_particles),
kv3X(number_of_particles), kv3Y(number_of_particles), kr3X(number_of_particles), kr3Y(number_of_particles),
kv4X(number_of_particles), kv4Y(number_of_particles), kr4X(number_of_particles), kr4Y(number_of_particles)
{

}

void Rk4::update_virtual_position(const ParticlesState &particles, const Vec &particle_slopeX, const Vec &particle_slopeY, double dt) //Private

{
    virtualX = particles.X + dt * particle_slopeX;
    virtualY = particles.Y + dt * particle_slopeY;
}

void Rk4::calculate_slopes(const ParticlesState &particles, double dt) //Private

{
    //K1
    kv1X = particles.accelerationX;
    kv1Y = particles.accelerationY;
    kr1X = particles.velocityX;
    kr1Y = particles.velocityY;
    update_virtual_position(particles, kr1X, kr1Y, dt/2);
    

    //K2

    kr2X = particles.velocityX + dt/2 * kv1X;
    kr2Y = particles.velocityY + dt/2 * kv1Y;
    update_virtual_position(particles, kr2X, kr2Y, dt/2);


    //K3

    kr3X = particles.velocityX + dt/2 * kv2X;
    kr3Y = particles.velocityY + dt/2 * kv2Y;
    update_virtual_position(particles, kr3X, kr3Y, dt);

    //K4
    
    kr4X = particles.velocityX + dt * kv3X;
    kr4Y = particles.velocityY + dt * kv3Y;
}


void Rk4::update(ParticlesState &particles, double dt) //Public
{
    calculate_slopes(particles, dt);


    //Uses Rk4 Formula
    particles.X += (kr1X + 2*kr2X + 2*kr3X + kr4X) * dt/6;
    particles.Y += (kr1Y + 2*kr2Y+ 2*kr3Y + kr4Y) * dt/6;

    particles.velocityX += (kv1X + 2*kv2X + 2*kv3X + kv4X) * dt/6;
    particles.velocityY += (kv1Y + 2*kv2Y+ 2*kv3Y + kv4Y) * dt/6;
}

