#include <raylib.h>
#include <iostream>
#include "pairwise_algorithm/pairwise.hpp"
#include <memory>
#include <barneshut_algorithm/barneshut.hpp>
#include "userinterface/ui.hpp"


int main()
{
    InitWindow(1200, 900, "particlesim2");
    SetTargetFPS(60);

    const double dt = 0.01;

    std::unique_ptr<Pairwise> algorithm_pairwise = nullptr;
    std::unique_ptr<BarnesHut> algorithm_barneshut = nullptr;

    Ui ui(dt, 1.0);
    while(WindowShouldClose() == false)
    {
        BeginDrawing();
        ClearBackground(BLACK);
                
        Ui::Settings settings = ui.update(GetMousePosition(), IsMouseButtonPressed(MOUSE_LEFT_BUTTON));


        if(settings.start_requested && algorithm_pairwise == nullptr && algorithm_barneshut == nullptr)
        {
            //Selecting Algorithm for Initialisation
            if(settings.algorithm_value == 1)
            {
                algorithm_barneshut = std::make_unique<BarnesHut>(12000, settings.integrator_value, settings.particle_config_value, dt);
                algorithm_barneshut->initialise_particles();
            }
            else if(settings.algorithm_value == 2)
            {
                algorithm_pairwise = std::make_unique<Pairwise>(2000, settings.integrator_value, settings.particle_config_value, dt);
                algorithm_pairwise->initialise_particles();
            }
        }

        if(settings.start_requested)
        {
            if(algorithm_barneshut)
            {
                algorithm_barneshut->update(ui.b_stats.pressed);
                if(ui.b_stats.pressed) ui.draw_statistics(algorithm_barneshut->stats);
            }
            else if(algorithm_pairwise)
            {
                algorithm_pairwise->update(ui.b_stats.pressed);
                if(ui.b_stats.pressed) ui.draw_statistics(algorithm_pairwise->stats);
            }   
        }
        else 
        {
            ui.draw();
        }
        DrawFPS(820, 0);


        EndDrawing();
    }
}
