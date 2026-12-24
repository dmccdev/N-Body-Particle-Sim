#pragma once
#include <raylib.h>
#include <string>

class Button
{
public:
Button(float x, float y, float width, float height, std::string text, Color button_colour,bool algorithm_button, bool integrator_button, bool start_button, bool particle_config_button);
const Rectangle boundary {};
const std::string text {};
Color colour {};
bool pressed { false };
const bool particle_config {};
const bool algorithm {};
const bool integrator {};
const bool start {};
void draw() const;

};
