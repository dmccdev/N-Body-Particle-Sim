#include "ui.hpp"
#include "button.hpp"

Ui::Ui(double dt, double G) :
    b_barnes(50, 100, 525, 150, "BARNESHUT", RED, true, false, false, false),
    b_pairwise(625, 100, 525, 150, "PAIRWISE", RED, true, false, false, false),
    b_euler(75, 325, 300, 150, "EULER", RED, false, true, false, false),
    b_verlet(450, 325, 300, 150, "VERLET", RED, false, true, false, false),
    b_rk4(825, 325, 300, 150, "RK4", RED, false, true, false, false),
    b_galaxy(75, 540, 300, 150, "GALAXY", RED, false, false, false, true),
    b_single_star(450, 540, 300, 150, "SINGLE STAR", RED, false, false, false, true),
    b_binary_star(825, 540, 300, 150, "BINARY STAR", RED, false, false, false, true),
    b_stats(400, 725, 400, 75, "STATISTICS", RED, false, false, false, false),
    b_start(400, 825, 400, 75, "START", RED, false, false, true, false),
    simulation_start(false)
{
}

void Ui::draw() const
{
    for(Button *button : buttons)
    {
        button->draw();
    }
 
    DrawText("N BODY PARTICLE SIMULATION", 354, 25, 30, WHITE);
    DrawText("ALGORITHM", 545, 70, 20, WHITE);
    DrawText("INTEGRATOR", 535, 285, 20, WHITE);
    DrawText("PARTICLE CONFIGURATION", 465, 500, 20, WHITE);
}

Ui::Settings Ui::update(Vector2 mouse_position, bool left_click)
{
    int integrator_value { 0 };
    int particle_config_value { 0 };
    int algorithm_value { 0 };
    Ui::Settings settings {};

    for(Button* bttn : buttons)
    {
        button_update(mouse_position, *bttn);
    }

    //Selecting Integrator for Initialisation
    if(b_euler.pressed) integrator_value = 1;
    else if(b_verlet.pressed) integrator_value = 2;
    else if(b_rk4.pressed) integrator_value = 3;

    //Selecting Particle Configuration for Initialisation
    if(b_single_star.pressed) particle_config_value = 1;
    else if(b_binary_star.pressed) particle_config_value = 2;
    else if(b_galaxy.pressed) particle_config_value = 3;

    //Selecting Algorithm for Initialisation
    if(b_barnes.pressed) algorithm_value = 1;
    else if(b_pairwise.pressed) algorithm_value = 2;

    settings.integrator_value = integrator_value;
    settings.particle_config_value = particle_config_value;
    settings.algorithm_value = algorithm_value;
    settings.start_requested = simulation_start;
    return settings;
}

void Ui::button_update(Vector2 mousePosition, Button &button)
{
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mousePosition, button.boundary))
    {
        if (button.start) simulation_begin();
        else if (&button == &b_stats && !simulation_start) toggle_statistics();
        else if (simulation_start) return;
        else if (button.integrator) set_active_integrator(button);
        else if (button.algorithm) set_active_algorithm(button);
        else set_active_particle_configuration(button);
    }
}

void Ui::toggle_statistics()
{
    //Flip boolean state of statistics button
    b_stats.pressed = !b_stats.pressed;

    if (b_stats.pressed) b_stats.colour = GREEN;
    else b_stats.colour = RED;
}

void Ui::set_active_algorithm(Button &button)
{
    // Turns them all off and then makes the one clicked on
    b_pairwise.pressed = false;
    b_pairwise.colour = RED ;

    b_barnes.pressed = false;
    b_barnes.colour = RED;

    button.pressed = true;
    button.colour = GREEN;
}

void Ui::set_active_integrator(Button &button)
{
    // Turns them all off and then makes the one clicked on
    b_euler.pressed = false;
    b_euler.colour = RED;

    b_verlet.pressed = false;
    b_verlet.colour = RED;

    b_rk4.pressed = false;
    b_rk4.colour = RED;

    button.pressed = true;
    button.colour = GREEN;

}

void Ui::set_active_particle_configuration(Button &button)
{
    // Turns them all off and then makes the one clicked on
    b_galaxy.pressed = false;
    b_galaxy.colour = RED;

    b_single_star.pressed = false;
    b_single_star.colour = RED;

    b_binary_star.pressed = false;
    b_binary_star.colour = RED;

    button.pressed = true;
    button.colour = GREEN;
}

void Ui::simulation_begin()
{
    if ((b_barnes.pressed || b_pairwise.pressed)
        && (b_rk4.pressed || b_euler.pressed || b_verlet.pressed)
        && (b_galaxy.pressed || b_single_star.pressed || b_binary_star.pressed)) {
        simulation_start = true;
    }
}

void Ui::draw_statistics(const Statistics &stats) const
{
    const int panelX { 900 };
    const int panel_width { 300 };
    const int panel_height { 900 };

    const Color background_colour { 45, 45, 48, 255 };
    const Color line_colour { 100, 100, 105, 255 };
    const Color text_colour { 210, 210, 215, 255 };

    DrawRectangle(panelX, 0, panel_width, panel_height, background_colour);

    //Title
    DrawText("STATISTICS", panelX + 20, 25, 24, WHITE);

    //Potential and kinetic energy
    DrawText("ENERGY", panelX + 20, 90, 18, WHITE);
    DrawLine(panelX + 20, 118, panelX + 280, 118, line_colour);
    DrawText(TextFormat("Kinetic:  %.2e", stats.total_kinetic_energy), panelX + 20, 140, 16, text_colour);
    DrawText(TextFormat("Potential: %.2e", stats.total_potential_energy), panelX + 20, 168, 16, text_colour);
    DrawText(TextFormat("Total:     %.2e", stats.total_energy), panelX + 20, 196, 16, text_colour);
    DrawText(TextFormat("Initial:   %.2e", stats.initial_total_energy), panelX + 20, 224, 16, text_colour);
    DrawText(TextFormat("Error:     %.2e%%", stats.energy_error), panelX + 20, 252, 16, text_colour);

    //Momentum 
    DrawText("NET MOMENTUM", panelX + 20, 315, 18, WHITE);
    DrawLine(panelX + 20, 343, panelX + 280, 343, line_colour);
    DrawText(TextFormat("Momentum x:         %.2e", stats.linear_momentumX), panelX + 20, 365, 16, text_colour);
    DrawText(TextFormat("Momentum y:         %.2e", stats.linear_momentumY), panelX + 20, 393, 16, text_colour);
    DrawText(TextFormat("Initial Momentum x: %.2e", stats.initial_linear_momentumX), panelX + 20, 421, 16, text_colour);
    DrawText(TextFormat("Initial Momentum y: %.2e", stats.initial_linear_momentumY), panelX + 20, 449, 16, text_colour);
    DrawText(TextFormat("Momentum x Error:   %.2e%%", stats.linear_momentum_errorX), panelX + 20, 477, 16, text_colour);
    DrawText(TextFormat("Momentum y Error:   %.2e%%", stats.linear_momentum_errorY), panelX + 20, 505, 16, text_colour);
}
