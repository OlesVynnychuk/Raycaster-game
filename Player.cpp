#include "GLSetup.h"
#include "Config.h"
#include "Player.h"
#include "Map.h"
#include "Game.h"




Player::Player(){}

Player::~Player() {
    glfwTerminate();
}

void Player::colision_move(float x, float y, float vx, float vy) {

    int tyle_x = (int)((px + vx * 2) / mapS);
    int tyle_y = (int)((py + vy * 2) / mapS);

    if (map[tyle_x + tyle_y * mapX] == 1) {
        return;
    }
    else {

        look_x += vx; look_y += vy; px += vx; py += vy;
    }
}

void Player::move_towards() {

    float vx = look_x - px;
    float vy = look_y - py; //0.03

    vx *= delta_time * speed;
    vy *= delta_time * speed;
    colision_move(px, py, vx, vy);
}
void Player::move_right() {
    float vx = py - look_y;
    float vy = look_x - px;

    vx *= delta_time * speed;
    vy *= delta_time * speed;
    colision_move(px, py, vx, vy);
}
void Player::move_left() {
    float vx = look_y - py;
    float vy = px - look_x;

    vx *= delta_time * speed;
    vy *= delta_time * speed;
    colision_move(px, py, vx, vy);
}
void Player::move_back() {
    float vx = px - look_x;
    float vy = py - look_y;

    vx *= delta_time * speed;
    vy *= delta_time * speed;
    colision_move(px, py, vx, vy);
}

void Player::walk() {
    speed = base_speed;
}
void Player::crouch() {
    speed = crouch_speed;
}

void Player::flashlight() {
    flashlight_on = 1 - flashlight_on;
    flashlight_turned_on = 1 - flashlight_turned_on;
}
void Player::run() {
    speed = run_speed;
}


void Player::look_right(float x_diff) {
    turning = true;
    angl = 0.001 * x_diff;
    if (strafe > -100.0) strafe = strafe - 0.1 * x_diff;

    float vx = look_x - px;
    float vy = look_y - py;
    look_x = px + (vx)*cos(angl) - (vy)*sin(angl);
    look_y = py + (vx)*sin(angl) + (vy)*cos(angl);

}
/*
void Player::look_down(float y_diff) {
    //turning = 1;
    if (game.Get_screen_centre() < mapY * mapS)
        screen_centre += y_diff;

}
void Player::look_up(float y_diff) {
    //turning = 1;
    if (game.Get_screen_centre() > 0)
        screen_centre -= y_diff;
}
*/
void Player::look_left(float x_diff) {
    turning = true;
    angl = -0.001 * x_diff;
    if (strafe < 100.0) strafe = strafe + 0.1 * x_diff;

    float vx = look_x - px;
    float vy = look_y - py;
    look_x = px + (vx)*cos(angl) - (vy)*sin(angl);
    look_y = py + (vx)*sin(angl) + (vy)*cos(angl);

}