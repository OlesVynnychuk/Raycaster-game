#pragma once
#include "GLSetup.h"
#include "Config.h"
#include "WorldDrawer.h"
#include "Game.h"

extern Game game;

void draw_walls(float distance, int i, bool hit_vertical) {
    // float wall_height = (mapS * view_distance) / corrected;
    float wall_height = (mapS * view_distance) / distance;
    
    if (hit_vertical) {
        glColor3f(wall_r*brightness, wall_g * brightness, wall_b * brightness);

    }
    else {
        glColor3f((wall_r - shade) * brightness, (wall_g - shade) * brightness, (wall_b - shade) * brightness);
    }
    //walls
    glBegin(GL_LINES);
    glVertex2f(i, game.Get_screen_centre() - wall_height / 2);
    glVertex2f(i, game.Get_screen_centre() + wall_height / 2);
    glEnd();
    //sky
    glColor3f((sky_r*sky_r_mod) * brightness+0.1, sky_g * brightness + 0.1, (sky_b/sky_b_mod) * brightness + 0.1);
    glBegin(GL_LINES);
    glVertex2f(i, 0);
    glVertex2f(i, game.Get_screen_centre() - wall_height / 2);
    glEnd();
    //floor
    glColor3f(floor_r * brightness, floor_g * brightness, floor_b * brightness);
    glBegin(GL_LINES);
    glVertex2f(i, game.Get_screen_centre() + wall_height / 2);
    glVertex2f(i, game.Get_window_height());
    glEnd();

    
}

void draw_world(float distance, int i, bool hit_vertical) {
    draw_walls(distance, i, hit_vertical);

}