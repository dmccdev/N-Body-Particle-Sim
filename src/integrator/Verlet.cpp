#include "Verlet.hpp"

void Verlet::initiate(const ParticlesState &particles)

{
    next_accelerationX = particles.accelerationX;
    next_accelerationY = particles.accelerationY;
}

void Verlet::update(ParticlesState &particles, double dt)

{
    particles.accelerationX = next_accelerationX;
    particles.accelerationY = next_accelerationY;

    particles.X = particles.X + particles.velocityX*dt + dt*dt *0.5*particles.accelerationX;
    particles.Y = particles.Y + particles.velocityY*dt + dt*dt *0.5*particles.accelerationY;

    particles.velocityX = particles.velocityX + 0.5 * (particles.accelerationX + next_accelerationX)*dt;
    particles.velocityY = particles.velocityY + 0.5 * (particles.accelerationY + next_accelerationY)*dt;   

}
