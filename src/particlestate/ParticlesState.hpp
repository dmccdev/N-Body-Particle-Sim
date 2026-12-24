#pragma once
#include <Eigen/Dense>
#include <raylib.h>

using Vec = Eigen::VectorXd;

class ParticlesState
{
public:
    Vec X {};
    Vec Y {};
    Vec velocityX {};
    Vec velocityY {};
    Vec accelerationX {};
    Vec accelerationY {};
    Vec mass {};
    Vec speed_squared {};
    const int particles_count {};
    static constexpr double G { 1.0 };
    ParticlesState(int particles_count);
    ~ParticlesState();
    void print_data() const;
    void binary_star();
    void single_star();
    void galaxy();
    void draw();
private:
    Color get_particle_color(double speed_squared, double max_speed_squared) const;
    Texture2D particle_texture {};
    Shader particle_glow_shader {};
};
