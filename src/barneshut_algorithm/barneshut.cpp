#include "barneshut.hpp"
#include <omp.h>
#include <iostream>

BarnesHut::BarnesHut(int particle_count, int integrator_number, int particle_config_number, double dt) :
particles(particle_count),
particle_config_number(particle_config_number),
integrator_number(integrator_number),
rk4_integrator(particle_count),
particle_count(particle_count),
dt(dt),
stats(dt, 1.0, 300, 0.5)

{
}

void BarnesHut::initialise_particles()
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

void BarnesHut::calculate_accelerations(const Vec &positionX, const Vec &positionY, Vec &accelerationX, Vec &accelerationY, const Vec &mass)
{
    accelerationX.setZero();
    accelerationY.setZero();

    quadtree.build_tree(particles, 450, 450);
    #pragma omp parallel for
    for(int particle_index = 0; particle_index < particle_count; particle_index++)
    {
        calculate_acceleration(0, particle_index, positionX, positionY, accelerationX, accelerationY, mass);
    }
}

void BarnesHut::update(bool statistics_enabled)
{
    if (statistics_enabled)
    {
        frame_counter++;
    }
    else
    {
        frame_counter = 0;
    }

    switch(integrator_number)
    {
        case 1:
            calculate_accelerations(particles.X, particles.Y, particles.accelerationX, particles.accelerationY, particles.mass);
            euler_integrator.update(particles, dt);
            break;

        case 2:
            particles.accelerationX = verlet_integrator.next_accelerationX;
            particles.accelerationY = verlet_integrator.next_accelerationY;
            particles.X = particles.X + particles.velocityX*dt + dt*dt *0.5*particles.accelerationX;
            particles.Y = particles.Y + particles.velocityY*dt + dt*dt *0.5*particles.accelerationY;
            calculate_accelerations(particles.X, particles.Y, verlet_integrator.next_accelerationX, verlet_integrator.next_accelerationY, particles.mass);
            particles.velocityX = particles.velocityX + 0.5 * (particles.accelerationX + verlet_integrator.next_accelerationX)*dt;
            particles.velocityY = particles.velocityY + 0.5 * (particles.accelerationY + verlet_integrator.next_accelerationY)*dt;  
            break;

        case 3:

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
            break;
    }
    if (statistics_enabled)
    {
        stats.update_statistics(particles, frame_counter);
    }
    particles.draw();
}



void BarnesHut::calculate_acceleration(int node_index, int particle_index, const Vec &positionX, const Vec &positionY, Vec &accelerationX, Vec &accelerationY, const Vec &mass) const
{
    //Node External
    if(quadtree.is_external(node_index))
    {
        //Node empty
        if(quadtree.is_empty(node_index))
        {
            return;
        }
        //Node full
        else
        {
            const int existing_particle_index = quadtree.nodes[node_index].particle_index;
            if(existing_particle_index == particle_index)
            {
                return;
            }

            const double displacementX { positionX[existing_particle_index] - positionX[particle_index] };
            const double displacementY { positionY[existing_particle_index] - positionY[particle_index] };

            const double distance_squared { displacementX*displacementX + displacementY*displacementY };
            const double denominator { (distance_squared + EPSILON_SQUARED) };
            const double factor { G / std::sqrt(denominator*denominator*denominator) * mass[existing_particle_index] };

            const double delta_accelerationX { factor * displacementX };
            const double delta_accelerationY { factor * displacementY };

            accelerationX[particle_index] += delta_accelerationX;
            accelerationY[particle_index] += delta_accelerationY;

            return;
        }
    }
    //Node internal
    else
    {            
        const double displacementX { quadtree.nodes[node_index].centre_massX - positionX[particle_index] };
        const double displacementY { quadtree.nodes[node_index].centre_massY - positionY[particle_index] };

        const double distance_squared { displacementX*displacementX + displacementY*displacementY };
 
        if(distance_squared == 0.0)
        {
            const int child_index { quadtree.nodes[node_index].child_first_index };
            calculate_acceleration(child_index, particle_index, positionX, positionY, accelerationX, accelerationY, mass);
            calculate_acceleration(child_index+1, particle_index, positionX, positionY, accelerationX, accelerationY, mass);
            calculate_acceleration(child_index+2, particle_index, positionX, positionY, accelerationX, accelerationY, mass);
            calculate_acceleration(child_index+3, particle_index, positionX, positionY, accelerationX, accelerationY, mass);
            return;  
        }

        const double ratio = { (4*quadtree.nodes[node_index].half_width*quadtree.nodes[node_index].half_width) / distance_squared };


        if(ratio < THETA_SQUARED)
        {
            const double denominator { distance_squared + EPSILON_SQUARED };
            const double factor { G / sqrt(denominator*denominator*denominator) * quadtree.nodes[node_index].mass };

            const double delta_accelerationX { factor * displacementX };
            const double delta_accelerationY { factor * displacementY };

            accelerationX[particle_index] += delta_accelerationX;
            accelerationY[particle_index] += delta_accelerationY;

        }
        else 
        {
            const int child_index { quadtree.nodes[node_index].child_first_index };
            calculate_acceleration(child_index, particle_index, positionX, positionY, accelerationX, accelerationY, mass);
            calculate_acceleration(child_index+1, particle_index, positionX, positionY, accelerationX, accelerationY, mass);
            calculate_acceleration(child_index+2, particle_index, positionX, positionY, accelerationX, accelerationY, mass);
            calculate_acceleration(child_index+3, particle_index, positionX, positionY, accelerationX, accelerationY, mass);
            return;
        }
    }
}
