
#include "Screen.h"
#include "Config.h"
#include "FlashlightDrawer.h"
#include "WorldDrawer.h"
#include "Interface.h"
#include "Map.h"
#include "Player.h"

extern Player player;

float calculate_rays(float* final_x, float* final_y, float angle, bool* hit_vertical) {

    float px = player.px;
    float py = player.py;
    float look_x = player.look_x;
    float look_y = player.look_y;

    // vector
    float vx = look_x - px;
    float vy = look_y - py;

    //float camera_x = px + window_width / 2 - i * vx;
    //float camera_y = py + window_width / 2 - i * vy;

    float new_vx = vx;
    float new_vy = vy;



    float final_distance = 0.0;
    new_vx = vx * cos(angle) - vy * sin(angle);
    new_vy = vx * sin(angle) + vy * cos(angle);

    // x ray
    int x_mod = 1;
    int edge_x = floor(px / mapS) * mapS + mapS;
    float step_x_x = edge_x - px;
    if (new_vx < 0) {
        x_mod = -1;
        edge_x = floor(px / mapS) * mapS;
        step_x_x = px - edge_x;
    }
    float ray_x = edge_x;
    float ray_y = py + step_x_x * new_vy / new_vx;
    float dist_ray_x = sqrt(step_x_x * step_x_x + (ray_y - py) * (ray_y - py));


    //y ray
    int y_mod = 1;
    int edge_y = floor(py / mapS) * mapS + mapS;
    float step_y_y = edge_y - py;
    if (new_vy < 0) {
        y_mod = -1;
        edge_y = floor(py / mapS) * mapS;
        step_y_y = py - edge_y;
    }
    ray_y = edge_y;
    ray_x = px + step_y_y * new_vx / new_vy;
    float dist_ray_y = sqrt(step_y_y * step_y_y + (ray_x - px) * (ray_x - px));



    while (true) {

        int tyle_x = 0;
        int tyle_y = 0;
        // x line less than y : 
        // 1) set ray_x, ray_y to the edge
        // 2) check if not a wall
        // 3) prolong the dist_ray_x
        if (dist_ray_x < dist_ray_y) {
            //1)
            ray_x = edge_x;
            ray_y = py + (ray_x - px) * new_vy / new_vx;
            //2)
            tyle_x = (int)(ray_x / mapS);
            tyle_y = (int)(ray_y / mapS);
            if (new_vx < 0) tyle_x -= 1;
            if (map[tyle_x + tyle_y * mapX] == 1) {
                *final_x = ray_x;
                *final_y = ray_y;
                dist_ray_y = sqrt((ray_y - py) * (ray_y - py) + (ray_x - px) * (ray_x - px));
                final_distance = dist_ray_y;
                *hit_vertical = true;
                break;
            }
            //3)
            ray_x += mapS * x_mod;
            ray_y = py + (ray_x - px) * new_vy / new_vx;
            dist_ray_x = sqrt((ray_x - px) * (ray_x - px) + (ray_y - py) * (ray_y - py));
            final_distance = dist_ray_x;
            edge_x = edge_x + mapS * x_mod;
        }
        // y line less than x : 
        // 1) set ray_x, ray_y to the edge
        // 2) check if not a wall
        // 3) prolong the dist_ray_y
        else {
            ray_y = edge_y;
            ray_x = px + (ray_y - py) * new_vx / new_vy;
            //2)
            tyle_x = (int)(ray_x / mapS);
            tyle_y = (int)(ray_y / mapS);
            if (new_vy < 0) tyle_y -= 1;
            if (map[tyle_x + tyle_y * mapX] == 1) {
                *final_x = ray_x;
                *final_y = ray_y;
                dist_ray_y = sqrt((ray_y - py) * (ray_y - py) + (ray_x - px) * (ray_x - px));
                final_distance = dist_ray_y;
                *hit_vertical = false;
                break;
            }
            //3)
            ray_y += mapS * y_mod;
            ray_x = px + (ray_y - py) * new_vx / new_vy;
            dist_ray_y = sqrt((ray_y - py) * (ray_y - py) + (ray_x - px) * (ray_x - px));
            final_distance = dist_ray_y;
            edge_y = edge_y + mapS * y_mod;
        }

    }



    float ray_angle = atan2(new_vy, new_vx);
    float player_angle = atan2(vy, vx);
    float corrected = final_distance * cos(ray_angle - player_angle);
    return corrected;
}

void calculate_screen() {
    float angle = (-FOV / 2) * PI / 180.0;
    float final_x = 0.0;
    float final_y = 0.0;


    for (int i = 0; i < rays_num; i++) {
        bool hit_vertical;
        float distance = calculate_rays(&final_x, &final_y, angle, &hit_vertical);
        angle += angle_step;

        draw_world(distance, i, hit_vertical);
        draw_flashlight_layers(distance, i);
        //draw_2_flashlight_layers(distance, i);
        //draw_rays(final_x, final_y);

    }
    draw_interface();

}




void draw_2_flashlight_layers(float, int) {
    //distance from player to flashlight
    float flashlight_player_dist = 5.0;

    //flashlight is always on the right 
    float fposition_vec_x = player.look_y;
    float fposition_vec_y = -player.look_x;

    //flashlight coordinates
    float fx = player.px + fposition_vec_x * flashlight_player_dist;
    float fy = player.py + fposition_vec_y * flashlight_player_dist;

    //flashlight vector
    float flook_x = player.look_x - 4.0;
    float flook_y = player.look_y - 10.0;






}