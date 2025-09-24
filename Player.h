#pragma once


class Player {
public:
	//coordinates
    float px = 100.0;
    float py = 100.0;
    float look_x = px;
    float look_y = py - 10.0;

    // speed
    float base_speed = 20;
    float speed = base_speed;
    float run_speed = base_speed * 2;
    float crouch_speed = base_speed / 2;

    // states
    bool crouched = false;
    bool flashlight_on = false;
    bool running = false;
    bool turning = false;
    bool looking_up_down = false;

    Player();
    ~Player();

    
    void colision_move(float x, float y, float vx, float vy);
    void move_towards();
    void move_right();
    void move_left();
    void move_back();
    void walk();
    void flashlight();
    void run();
    void look_right(float x_diff);
    //void look_down(float y_diff);
    //void look_up(float y_diff);
    void look_left(float x_diff);
    void crouch();

};