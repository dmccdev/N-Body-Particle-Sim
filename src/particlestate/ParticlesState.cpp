#include "ParticlesState.hpp"
#include <random>
#include <raylib.h>
#include <iostream>
#include <algorithm>
#include <cmath>
#include <vector>
#include <rlgl.h>
#include <raymath.h>



ParticlesState::ParticlesState(int particles_count) :
X(particles_count), Y(particles_count),
velocityX(particles_count), velocityY(particles_count),
accelerationX(particles_count), accelerationY(particles_count),
mass(particles_count), speed_squared(particles_count),
particles_count(particles_count)

{
    const int texture_size { 32 };
    Image glow_image { GenImageColor(texture_size, texture_size, BLANK) };
    Color * const pixels { static_cast<Color *>(glow_image.data) };

    for (int y{0}; y < texture_size; ++y)
    {
        for (int x{0}; x < texture_size; ++x)
        {
            const float dx { (x + 0.5f - texture_size * 0.5f) / (texture_size * 0.5f) };
            const float dy { (y + 0.5f - texture_size * 0.5f) / (texture_size * 0.5f) };
            const float radius_squared { dx * dx + dy * dy };
            const unsigned char alpha { static_cast<unsigned char>(255.0f * std::exp(-5.0f * radius_squared)) };
            pixels[y * texture_size + x] = Color{255, 255, 255, alpha};
        }
    }

    particle_texture = LoadTextureFromImage(glow_image);
    SetTextureFilter(particle_texture, TEXTURE_FILTER_BILINEAR);
    UnloadImage(glow_image);
}

ParticlesState::~ParticlesState()
{
    if (particle_texture.id != 0) 
    {
        UnloadTexture(particle_texture);
    }
}

void ParticlesState::print_data() const // Debug

{
    std::cout << "Acceleration: " << '\n';  
    std::cout << accelerationX << '\n';  
    std::cout << accelerationY << '\n';  

    std::cout << "Velocity: " << '\n';  
    std::cout << velocityX << '\n';  
    std::cout << velocityY << '\n';  

    std::cout << "Position: " << '\n';  
    std::cout << X << '\n';  
    std::cout << Y << '\n';  

}

void ParticlesState::single_star()
{

    std::random_device rd;
    std::mt19937 generator64(rd());

    std::uniform_real_distribution<double> distribution_radius(150.0, 300.0);
    std::uniform_real_distribution<double> distribution_theta(0.0, 2.0 * PI);
    std::uniform_real_distribution<double> distribution_perturbation(-5.0, 5.0);
    std::uniform_real_distribution<double> distribution_mass(1.0, 200.0);


    //Initialise Center Mass
    X[0] = 450.0;
    Y[0] = 450.0;
    mass[0] = 50000000.0;
    velocityX[0] = 0.0;
    velocityY[0] = 0.0;

    for(int i{1}; i < particles_count; i++)
    {

        //Mass
        mass[i] = distribution_mass(generator64);

        //Position
        const double radius { distribution_radius(generator64) };
        const double theta { distribution_theta(generator64) };
        const double random_speed_perturbation { distribution_perturbation(generator64) };


        X[i] = X[0] + radius * std::cos(theta);
        Y[i] = Y[0] + radius * std::sin(theta);

        //Velocity
        const double displacementX { X[i] - X[0] };
        const double displacementY { Y[i] - Y[0] };

        const double distance { std::sqrt(displacementX*displacementX + displacementY*displacementY) };
        const double speed { std::sqrt(G * mass[0] / distance) };

        const double tangential_velocityX { -displacementY/distance * speed };
        const double tangential_velocityY { displacementX/distance * speed + random_speed_perturbation };

        velocityX[i] = tangential_velocityX;
        velocityY[i] = tangential_velocityY;
    }
}

void ParticlesState::binary_star()
{

    std::random_device rd;
    std::mt19937 generator64(rd());

    std::uniform_real_distribution<double> distribution_radius(150.0, 300.0);
    std::uniform_real_distribution<double> distribution_theta(0.0, 2.0 * PI);
    std::uniform_real_distribution<double> distribution_perturbation(-30.0, 30.0);
    std::uniform_real_distribution<double> distribution_mass(1.0, 200.0);


    //Initialise Central Masses
    X[0] = 480.0;
    Y[0] = 450.0;
    mass[0] = 10000000.0;


    X[1] = 420.0;
    Y[1] = 450.0;
    mass[1] = 10000000.0;

    const double center_massX { (X[0] + X[1])/2 };
    const double center_massY { (Y[0] + Y[1])/2 };
    const double center_massMass { mass[0] + mass[1] };

    //Calculating their velocities
    const double distance { X[0] - X[1] };
    const double radius {distance/2 };
    const double speed { std::sqrt(G * mass[0] /( 4 * radius)) };

    velocityX[0] = 0.0;
    velocityX[1] = 0.0;

    velocityY[0] = speed; //Tangential velocity to center of mass in opposite directions
    velocityY[1] = -speed;

    for(int i{2}; i < particles_count; i++)
    {
        //Position
        const double radius { distribution_radius(generator64) };
        const double theta { distribution_theta(generator64) };
        const double random_speed_perturbation { distribution_perturbation(generator64) };

        X[i] = center_massX + radius * std::cos(theta);
        Y[i] = center_massY + radius * std::sin(theta);

        //Velocity
        const double displacementX { X[i] - center_massX };
        const double displacementY { Y[i] - center_massY };

        const double distance { std::sqrt(displacementX*displacementX + displacementY*displacementY) };
        const double speed { std::sqrt(G * center_massMass / distance) };

        const double tangential_velocityX { -displacementY/distance * speed + random_speed_perturbation };
        const double tangential_velocityY { displacementX/distance * speed };

        velocityX[i] = tangential_velocityX;
        velocityY[i] = tangential_velocityY;

        //Mass
        mass[i] = distribution_mass(generator64);
    }
}

void ParticlesState::galaxy()
{
    std::random_device rd;
    std::mt19937 generator64(rd());

    const double black_holeX { 450.0 };
    const double black_holeY { 450.0 };
    const double black_hole_mass { 5000000.0 };

    X[0] = black_holeX;
    Y[0] = black_holeY;
    mass[0] = black_hole_mass;

    velocityX[0] = 0.0;
    velocityY[0] = 0.0;

    //2D Random Polar Co ordiantes 
    std::uniform_real_distribution<double> distribution_radius(195.0, 320.0); 

    std::uniform_real_distribution<double> distribution_theta(0.0, 2.0 * PI);
    std::normal_distribution<double> disk_thickness(0.0, 12.0);
    std::uniform_real_distribution<double> velocity_variation(0.90, 1.10);
    std::uniform_real_distribution<double> distribution_mass(1.0, 10.0);

    for (int i = 1; i < particles_count; i++)
    {
        const double radius { distribution_radius(generator64) };
        const double theta { distribution_theta(generator64) };

        // Circular position
        const double offsetX { radius * std::cos(theta) };
        double offsetY { radius * std::sin(theta) };

        // Make the disk thinner vertically
        offsetY *= 0.25;

        X[i] = black_holeX + offsetX;
        Y[i] = black_holeY + offsetY + disk_thickness(generator64);

        // Displacement from black hole
        const double displacementX { X[i] - black_holeX };
        const double displacementY { Y[i] - black_holeY };

        const double distance_squared { displacementX * displacementX + displacementY * displacementY };
        const double distance { std::sqrt(distance_squared) };

        // Circular orbital velocity
        double orbital_speed { std::sqrt(G * black_hole_mass / distance) };

        orbital_speed *= velocity_variation(generator64);

        // Tangential velocity
        velocityX[i] = -displacementY / distance * orbital_speed;
        velocityY[i] = displacementX / distance * orbital_speed;
        
        // Mass
        mass[i] = distribution_mass(generator64);

    }
}




void ParticlesState::draw()
{
    if (particles_count <= 0)
        return;

    speed_squared = velocityX.array().square() + velocityY.array().square();
    const double max_speed_squared { speed_squared.maxCoeff() }; 

    BeginBlendMode(BLEND_ADDITIVE);
    rlSetTexture(particle_texture.id);
    rlBegin(RL_QUADS);

    const auto draw_glow_quad = [](float centerX, float centerY, float half_size, Color tint)
    {
        rlColor4ub(tint.r, tint.g, tint.b, tint.a);
        rlTexCoord2f(0.0f, 0.0f);
        rlVertex2f(centerX - half_size, centerY - half_size);
        rlTexCoord2f(0.0f, 1.0f);
        rlVertex2f(centerX - half_size, centerY + half_size);
        rlTexCoord2f(1.0f, 1.0f);
        rlVertex2f(centerX + half_size, centerY + half_size);
        rlTexCoord2f(1.0f, 0.0f);
        rlVertex2f(centerX + half_size, centerY - half_size);
    };

    for (int i{0}; i < particles_count; i++)
    {
        if (i > 0 && i % 1000 == 0)
        {
            rlEnd();
            rlSetTexture(particle_texture.id);
            rlBegin(RL_QUADS);
        }

        const Color color { get_particle_color(speed_squared[i], max_speed_squared) };
        const float px { static_cast<float>(X[i]) };
        const float py { static_cast<float>(Y[i]) };

        Color halo { color };
        halo.a = 155;
        draw_glow_quad(px, py, 6.0f, halo);

        const Color core { ColorLerp(color, WHITE, 0.68f) };
        draw_glow_quad(px, py, 1.45f, core);
    }

    rlEnd();
    rlSetTexture(0);
    EndBlendMode();
}


Color ParticlesState::get_particle_color(double speed_squared,double max_speed_squared) const
{
    static const Color palette[] = {
        {46, 58, 114, 255},
        {60, 72, 145, 255},
        {78, 78, 165, 255},
        {103, 74, 166, 255},
        {128, 68, 158, 255},
        {151, 69, 145, 255},
        {170, 74, 128, 255}
    };

    if (max_speed_squared <= 0.0)
    {
        return palette[0];
    }

    const double normalized_speed_squared { std::clamp(speed_squared / max_speed_squared, 0.0, 1.0) };
    const float palette_position { static_cast<float>(std::sqrt(normalized_speed_squared) * 6.0) };
    const int palette_index { std::min(static_cast<int>(palette_position), 5) };
    const float localT { palette_position - static_cast<float>(palette_index) };
    return ColorLerp(palette[palette_index], palette[palette_index + 1], localT);
}
