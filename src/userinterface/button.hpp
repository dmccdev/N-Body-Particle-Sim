#pragma once
#include <raylib.h>
#include <string>

class Button
{
public:
Button(float x, float y, float width, float height, std::string text, Color buttonColour,bool algorithmButton, bool integratorButton, bool startButton, bool particleConfigButton);
const Rectangle boundary;
const std::string text;
Color colour;
bool pressed = false;
const bool particleConfig;
const bool algorithm;
const bool integrator;
const bool start;
void Draw() const;

};
