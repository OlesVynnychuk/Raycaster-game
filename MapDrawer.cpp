#include "GLSetup.h"
#include "Config.h"
#include "Map.h"
#include "Player.h"
#include "MapDrawer.h"

extern Player player;

void draw_map_2D() {
    for (int y = 0; y < mapY; y++) {
        for (int x = 0; x < mapX; x++) {

            xo = x * mapS;
            yo = y * mapS;

            if (map[x + mapX * y] == 1) {
                glColor3f(1, 1, 1);
                glBegin(GL_QUADS);
                glVertex2f(xo, yo); // top left
                glVertex2f(xo + mapS, yo); // top right 
                glVertex2f(xo + mapS, yo + mapS); // bottom right
                glVertex2f(xo, yo + mapS); // bottom left
                glEnd();
            }

        }
    }

}





void draw_rays(float final_x, float final_y) {

    glColor3f(1, 0, 0);
    glBegin(GL_LINES);

    glVertex2f(player.px, player.py);
    glVertex2f(final_x, final_y);
    glEnd();
}
void other_interface() {
    return;
}












