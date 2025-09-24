#include "GLSetup.h"
#include "Config.h"
#include "MapDrawer.h"
#include "Interface.h"
#include "Game.h"
#include "Player.h"
#include "Map.h"
extern Game game;
extern Player player;

void draw_battery() {

    glColor3f(0, 1, 0);
    int barrety_indicators = 5;
    int battery_indicators = (int)(battery * 5 + 0.2f);

    for (int i = 0; i < battery_indicators; i++) {
        glBegin(GL_QUADS);
        glVertex2f(game.Get_window_width() - 50 - i * 100, game.Get_window_height() - 100);
        glVertex2f(game.Get_window_width() - 80 - i * 100, game.Get_window_height() - 100);
        glVertex2f(game.Get_window_width() - 80 - i * 100, game.Get_window_height() - 160);
        glVertex2f(game.Get_window_width() - 50 - i * 100, game.Get_window_height() - 160);
        glEnd();

    }
}


void draw_interface() {
    draw_mini_map();
    draw_battery();

}

void draw_player() {

    glColor3f(1, 1, 0);
    glPointSize(8);
    glBegin(GL_POINTS);
    glVertex2f(player.px, player.py);
    glEnd();

    glColor3f(1, 1, 0);
    glBegin(GL_LINES);

    glVertex2f(player.px, player.py);
    glVertex2f(player.look_x, player.look_y);
    glEnd();

}
int Endrus_counter = 0;

void draw_mini_map() {

    //scale calculations
    float mini_map_width = game.Get_window_width() / 5;
    int tile_size = mini_map_width / mapX;
    float mini_map_height = tile_size * mapY;
    //starting map position
    float offset_x = 20;
    float offset_y = game.Get_window_height() - mini_map_height - 100;

    float map_px = player.px / mapS;
    float map_py = player.py / mapS;

    float player_x_on_map = map_px * tile_size + offset_x;
    float player_y_on_map = map_py * tile_size + offset_y;

    glColor3f(1, 1, 0);
    glPointSize(8);
    glBegin(GL_POINTS);
    glVertex2f(player_x_on_map, player_y_on_map);
    glEnd();


    for (int y = 0; y < mapY; y++) {
        for (int x = 0; x < mapX; x++) {

            float xo = x * tile_size + offset_x;
            float yo = y * tile_size + offset_y;

            if (map[x + mapX * y] == 1) {
                glColor3f(1, 1, 1);
                glBegin(GL_QUADS);
                glVertex2f(xo, yo); // top left
                glVertex2f(xo + tile_size, yo); // top right 
                glVertex2f(xo + tile_size, yo + tile_size); // bottom right
                glVertex2f(xo, yo + tile_size); // bottom left
                glEnd();
            }

        }
    }

}