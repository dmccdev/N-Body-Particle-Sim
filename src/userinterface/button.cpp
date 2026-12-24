#include "button.hpp"

Button::Button(float x, float y, float width, float height, std::string button_text, Color button_colour, bool button_algorithm, bool button_integrator, bool button_start, bool button_particle_config)
    : boundary{x, y, width, height},
      text(button_text),
      particle_config(button_particle_config),
      algorithm(button_algorithm),
      integrator(button_integrator),
      start(button_start)
{
    this->colour = button_colour;
}

void Button::draw() const
{
    DrawRectangleRec(boundary, colour);
    DrawRectangleLinesEx(boundary, 3.0f, DARKGRAY);

    const Vector2 text_dim { MeasureTextEx(GetFontDefault(), text.c_str(), 30.0f, 1.0f) };

    const float button_textX { boundary.x + (boundary.width - text_dim.x) / 2 };
    const float button_textY { boundary.y + (boundary.height - text_dim.y) / 2 };

    DrawTextEx(GetFontDefault() ,text.c_str(), Vector2{button_textX, button_textY}, 30.0f, 1.0f, WHITE);
}
