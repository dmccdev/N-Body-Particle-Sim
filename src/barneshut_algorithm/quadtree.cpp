#include "quadtree.hpp"
#include <iostream>
#include <random>
#include <omp.h>


QuadTree::QuadTree()
{
    nodes.reserve(20000);
}


int QuadTree::assign_quadrant(int node_index, double particleX, double particleY) const
{
    const bool above { particleY < nodes[node_index].square_centerY };
    const bool right { particleX >= nodes[node_index].square_centerX };

    if(above && !right)
        {return 0;}
    else if(above && right)
        {return 1;}
    else if(!above && !right)
        {return 2;}
    else
        {return 3;}
}

bool QuadTree::is_empty(int node_index) const
{
    return (nodes[node_index].particle_index == -1);
}

bool QuadTree::is_external(int node_index) const
{
    return (nodes[node_index].child_first_index == -1);
}


void QuadTree::build_tree(const ParticlesState &particles, int center_screenX, int center_screenY)
{
    reset_tree();
        
    //Make Root Node
    nodes.resize(1);
    nodes[root_index].square_centerX = center_screenX;
    nodes[root_index].square_centerY = center_screenY;
    nodes[root_index].half_width = center_screenX;

    for(int particle_index { 0 }; particle_index < particles.particles_count; particle_index++)
    {
        insert(root_index, particle_index, particles);
    }

    //Calculate center of mass
    calculate_node_centres_of_mass(root_index, particles);
}

void QuadTree::subdivide(int node_index)
{
    const int next_available_index { static_cast<int>(nodes.size()) }; //The final index

    nodes.resize(nodes.size() + 4);
    nodes[node_index].child_first_index = next_available_index;

    const double parent_square_centerX { nodes[node_index].square_centerX };
    const double parent_square_centerY { nodes[node_index].square_centerY };
    const double parent_half_width { nodes[node_index].half_width };
    const double child_half_width { parent_half_width * 0.5 };

    //Initialise Children Nodes
    nodes[next_available_index].square_centerX = parent_square_centerX - child_half_width;
    nodes[next_available_index].square_centerY = parent_square_centerY - child_half_width;
    nodes[next_available_index].half_width = child_half_width;

    nodes[next_available_index+1].square_centerX = parent_square_centerX + child_half_width;
    nodes[next_available_index+1].square_centerY = parent_square_centerY - child_half_width;
    nodes[next_available_index+1].half_width = child_half_width;

    nodes[next_available_index+2].square_centerX = parent_square_centerX - child_half_width;
    nodes[next_available_index+2].square_centerY = parent_square_centerY + child_half_width;
    nodes[next_available_index+2].half_width = child_half_width;

    nodes[next_available_index+3].square_centerX = parent_square_centerX + child_half_width;
    nodes[next_available_index+3].square_centerY = parent_square_centerY + child_half_width;
    nodes[next_available_index+3].half_width = child_half_width;
}

void QuadTree::reset_tree()
{
    nodes.clear();
}

void QuadTree::insert(int node_index, int particle_index, const ParticlesState &particles)
{

    if(is_external(node_index))
    {
        //Node external and empty
        if(is_empty(node_index))
        {
            nodes[node_index].particle_index = particle_index;
            return;
        }
        //Node external and full
        else
        {
            if(nodes[node_index].half_width < 0.001)
            {
                return;
            }
            subdivide(node_index);
            const int existing_particle_index { nodes[node_index].particle_index };
            nodes[node_index].particle_index = -1 ; //Make parent node empty again
            const int existing_quadrant_number { assign_quadrant(node_index, particles.X[existing_particle_index], particles.Y[existing_particle_index]) };
            const int quadrant_number { assign_quadrant(node_index, particles.X[particle_index], particles.Y[particle_index]) };


            insert(nodes[node_index].child_first_index + existing_quadrant_number, existing_particle_index, particles);
            insert(nodes[node_index].child_first_index + quadrant_number, particle_index, particles);
        }    
    }
    //Node internal
    else
    {
        const int quadrantNumber { assign_quadrant(node_index, particles.X[particle_index], particles.Y[particle_index]) };
        insert(nodes[node_index].child_first_index + quadrantNumber, particle_index, particles);
    }
}

bool QuadTree::is_inside(int node_index, double particleX, double particleY) const
{
    const bool is_left { nodes[node_index].square_centerX - nodes[node_index].half_width >= particleX };
    const bool is_right { nodes[node_index].square_centerX + nodes[node_index].half_width < particleX };
    const bool is_above { nodes[node_index].square_centerY - nodes[node_index].half_width >= particleY };
    const bool is_below { nodes[node_index].square_centerY + nodes[node_index].half_width < particleY };
    const bool is_insideX { !is_left && !is_right && !is_above && !is_below };

    return is_insideX;
}


void QuadTree::calculate_node_centres_of_mass(int node_index, const ParticlesState &particles)
{
    if(is_external(node_index)) //Node External
    {
        if(is_empty(node_index)) //Node Empty
        {
            return;
        }
        else //Node Full
        {
            //Assign Node with particle position and mass
            nodes[node_index].centre_massX = particles.X[nodes[node_index].particle_index];
            nodes[node_index].centre_massY = particles.Y[nodes[node_index].particle_index];

            nodes[node_index].mass = particles.mass[nodes[node_index].particle_index];
            return;
        }
    }
    else
    {
        //Recursive - call function for child nodes

        const int child_index { nodes[node_index].child_first_index };
        calculate_node_centres_of_mass(child_index, particles);
        calculate_node_centres_of_mass(child_index+1, particles);
        calculate_node_centres_of_mass(child_index+2, particles);
        calculate_node_centres_of_mass(child_index+3, particles);

        //Compute center of mass numerator

        nodes[node_index].centre_massX += nodes[child_index].mass * nodes[child_index].centre_massX; 
        nodes[node_index].centre_massX += nodes[child_index+1].mass * nodes[child_index+1].centre_massX; 
        nodes[node_index].centre_massX += nodes[child_index+2].mass * nodes[child_index+2].centre_massX; 
        nodes[node_index].centre_massX += nodes[child_index+3].mass * nodes[child_index+3].centre_massX;

        nodes[node_index].centre_massY += nodes[child_index].mass * nodes[child_index].centre_massY; 
        nodes[node_index].centre_massY += nodes[child_index+1].mass * nodes[child_index+1].centre_massY; 
        nodes[node_index].centre_massY += nodes[child_index+2].mass * nodes[child_index+2].centre_massY; 
        nodes[node_index].centre_massY += nodes[child_index+3].mass * nodes[child_index+3].centre_massY; 

        //Compute total mass from children nodes

        nodes[node_index].mass += nodes[child_index].mass;
        nodes[node_index].mass += nodes[child_index+1].mass;
        nodes[node_index].mass += nodes[child_index+2].mass;
        nodes[node_index].mass += nodes[child_index+3].mass;

        //Divide by total mass for final center of mass bit

        nodes[node_index].centre_massX /= nodes[node_index].mass;
        nodes[node_index].centre_massY /= nodes[node_index].mass;

        return;
    }
}



void QuadTree::print_data(const ParticlesState &particles) const //Function for debugging
{
    std::cout << "Particles acceleration: " << '\n';
    for(int i{0}; i < number_of_particles; i++)
    {
        std::cout << particles.accelerationX[i] << ", " << particles.accelerationY[i] << '\n';
    }
    std::cout << "Particles velocity: " << '\n';
    for(int i{0}; i < number_of_particles; i++)
    {
        std::cout << particles.velocityX[i] << ", " << particles.velocityY[i] << '\n';
    }
    std::cout << "Particles position: " << '\n';
    for(int i{0}; i < number_of_particles; i++)
    {
        std::cout << particles.X[i] << ", " << particles.Y[i] << '\n';
    }
}

