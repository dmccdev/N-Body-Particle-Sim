#include "node.hpp"
#include <iostream>

void Node::print_data() const
{
    std::cout << "Particle Index: " << particle_index << '\n';
    std::cout << "First ChildNode Index: " << child_first_index << '\n';
    std::cout << "CenterMass Coordinate: (" << centre_massX<< ", " << centre_massY << ")\n";
    std::cout << "Node Mass:  " << mass << '\n';
    std::cout << "HalfWidth:  " << half_width << '\n';
    std::cout << "Square Center Coordinate: (" << square_centerX << ", " << square_centerY << ")\n";
}
