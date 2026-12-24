#pragma once
#include <raylib.h>
#include "button.hpp"
#include "statistics/statistics.hpp"

class Ui
{
public:

    struct Settings
    {
        bool start_requested { false };
        int algorithm_value { 0 };
        int integrator_value { 0 };
        int particle_config_value { 0 };
        bool statistics { false };
    };

    Button b_barnes;
    Button b_pairwise;

    Button b_euler;
    Button b_verlet;
    Button b_rk4;

    Button b_galaxy;
    Button b_single_star;
    Button b_binary_star;

    Button b_stats;

    Button b_start;


    std::vector<Button*> buttons {&b_barnes, &b_pairwise, &b_euler, &b_verlet, &b_rk4, &b_galaxy, &b_single_star, &b_binary_star, &b_stats, &b_start};
    bool simulation_start {};

    Ui(double dt, double G);
    void draw() const;
    Settings update(Vector2 mouse_position, bool left_click);
    void button_update(Vector2 mouse_position, Button &button);
    void toggle_statistics();
    void set_active_particle_configuration(Button &button);
    void set_active_integrator(Button &button);
    void set_active_algorithm(Button &button);
    void simulation_begin();
    void draw_statistics(const Statistics &stats) const;
};
