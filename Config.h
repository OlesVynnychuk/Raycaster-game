#pragma once

#include <iostream>
#include <math.h>
#include <string>
#include <algorithm>

constexpr float PI = 3.1415926536f;
constexpr int FOV = 60;

constexpr int mapX = 16;
constexpr int mapY = 16;
constexpr int mapS = 64;

constexpr float view_distance = mapS * 30;

constexpr float battery_dying_rate = 5;
constexpr float battery_charging_rate = 0.3;

constexpr int morning_duration = 15; // transition from dark to bright
constexpr int day_duration = 5;
constexpr int evening_duration = 15; // transition from bright to dark
constexpr int night_duration = 5;

constexpr int total_day_cycle = morning_duration + day_duration + evening_duration + night_duration;

extern float angl;



//  -game state
extern float delta_time;

extern int rays_num;
extern float angle_step;

extern float shade ;
extern double frame_time;
extern double start_time ;
extern int seconds_passed ;

enum DayTime {
    MORNING = 0,
    DAY = 1,
    EVENING = 2,
    NIGHT = 3,
};



extern float wall_r ;
extern float wall_g ;
extern float wall_b;

extern float sky_r;
extern float sky_g;
extern float sky_b;

extern float floor_r;
extern float floor_g;
extern float floor_b;

extern float sky_r_mod;
extern float sky_b_mod;

extern float brightness;
//  -flashlight state


extern bool flashlight_turned_on; // for flickering

extern bool fancy;
extern int day_time;
extern int flashlight_radius ;
extern int circle_fade_border;
extern int circle_2_border; //20
extern int circle_3_border; //100
extern int inner_circle_border; //190

extern float strafe;
extern bool recharging;
extern float adding_power;

extern bool dying_flashlight;
extern bool dead_flashlight;
extern float battery ;

extern float xo, yo;

