#pragma once

#include "particlestate/ParticlesState.hpp"
#include "node.hpp"
#include <vector>


class QuadTree
{
public:

    QuadTree();

    int number_of_particles {};
    std::vector<Node> nodes;
    
    void build_tree(const ParticlesState &particles, int center_screenX, int center_screenY);
    void print_data(const ParticlesState &particles) const;

    void calculate_node_centres_of_mass(int node_index, const ParticlesState &particles);
    void reset_tree();
    bool empty(int node_index) const;
    bool external(int node_index) const;
    void insert(int node_index, int particle_index, const ParticlesState &particles);
    void subdivide(int node_index);
    int assign_quadrant(int node_index , double particleX, double particleY) const;
    bool check_inside_node_quadrant(int node_index, double particleX, double particleY) const;

private:

    static constexpr int root_index { 0 };
};

