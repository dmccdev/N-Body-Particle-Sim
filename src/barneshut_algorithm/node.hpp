#pragma once

class Node
{
public:

    int particle_index { -1 };
    int child_first_index { -1 };
    
    double centre_massX { 0 };
    double centre_massY { 0 };

    double mass { 0 }; 

    double half_width {};

    double square_centerX {};
    double square_centerY {};

    void print_data() const;
};
