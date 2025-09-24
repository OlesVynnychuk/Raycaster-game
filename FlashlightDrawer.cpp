#include "GLSetup.h"
#include "FlashlightDrawer.h"
#include "Config.h"
#include "Game.h"
#include "Player.h"

extern Game game;
extern Player player;

void draw_flashlight(int i, float wall_height, float final_distance, int r, float yellow_tint) {
    int left_f_border = game.Get_window_width() / 2 - r + strafe;
    int right_f_border = game.Get_window_width() / 2 + r + strafe;
    float alpha = 0.6;

    if (r == flashlight_radius - circle_fade_border) alpha = 0.3;
    if (r == flashlight_radius - circle_2_border) alpha = 0.2;
    if (r == flashlight_radius - circle_3_border) alpha = 0.1;
    if (r == flashlight_radius - inner_circle_border) alpha = 0.05;

    if (i > left_f_border && i < right_f_border) {

        int x = i - left_f_border;
        int bottom_y = (int)game.Get_window_height() / 2 + sqrt(r * r - (x - r) * (x - r));
        int wall_bottom_y = std::clamp(bottom_y, (int)(game.Get_screen_centre() - wall_height / 2), (int)(game.Get_screen_centre() + wall_height / 2));


        int top_y = (int)game.Get_window_height() / 2 - sqrt(r * r - (x - r) * (x - r));
        top_y = std::clamp(top_y, (int)(game.Get_screen_centre() - wall_height / 2), (int)(game.Get_screen_centre() + wall_height / 2));

        dying_flashlight = (battery < 0.3) ? 1 : 0;



        float light_reach = 1 - (final_distance / view_distance) * 2; //distance brightness

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(wall_r*brightness + battery, wall_g * brightness + battery, wall_b * brightness + yellow_tint * battery, light_reach * alpha);
        glBegin(GL_LINES);
        glVertex2f(i, top_y);
        glVertex2f(i, wall_bottom_y);
        glEnd();

        if (bottom_y > wall_bottom_y) {
            final_distance = game.Get_screen_centre() / bottom_y;
            light_reach = 1 - (final_distance / view_distance) * 2;
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glColor4f(wall_r * 2 + battery, wall_g + battery, wall_b + yellow_tint * battery, light_reach * alpha);
            glBegin(GL_LINES);
            glVertex2f(i, wall_bottom_y);
            glVertex2f(i, bottom_y);
            glEnd();
        }
    }
}

void draw_flashlight_layers(float distance, int i) {
    float final_distance = distance;
    float wall_height = (mapS * view_distance) / distance;
    float yellow_tint = 0.6;
    int dynamic_circle_border = (1.0f - final_distance / view_distance) * 100;
    if (player.flashlight_on && flashlight_turned_on && !dead_flashlight && !recharging) {

        draw_flashlight(i, wall_height, final_distance, flashlight_radius, yellow_tint);
        if (i > circle_fade_border) yellow_tint = 0.7;
        draw_flashlight(i, wall_height, final_distance, flashlight_radius - circle_fade_border, yellow_tint);
        if (i > circle_2_border) yellow_tint = 0.8;
        draw_flashlight(i, wall_height, final_distance, flashlight_radius - circle_2_border, yellow_tint);

        if (i > circle_3_border)yellow_tint += 0.9;
        draw_flashlight(i, wall_height, final_distance, flashlight_radius - circle_3_border, yellow_tint);
        //int dynamic_inner_circle_border =  (1.0f - final_distance / view_distance) * 100 - inner_circle_border;  cooool
        //int dynamic_inner_circle_border = inner_circle_border - (final_distance / view_distance) * flashlight_radius; //196 - 50 = 146
        int dynamic_inner_circle_border = inner_circle_border - 20;
        if (i > dynamic_inner_circle_border)
            yellow_tint = 1.1;
        draw_flashlight(i, wall_height, final_distance, flashlight_radius - dynamic_inner_circle_border, yellow_tint);

    }
}

