#include "Config.h"
#include "GLSetup.h"

float angl = 2 * PI;



//  -game state
float delta_time = 0.0;

int rays_num = 2000;
float angle_step = (FOV * PI / 180.0f) / rays_num;


float shade = 0.05;
double frame_time;
double start_time = glfwGetTime();
int seconds_passed = 0;
int day_time = 3;

float wall_r = 0.3;
float wall_g = 0.3;
float wall_b = 0.3;

float sky_r = 0.6;
float sky_g = 0.6;
float sky_b = 0.9;




float sky_r_mod = 1.0;
float sky_b_mod = 1.0;

float floor_r = 0.45;
float floor_g = 0.3;
float floor_b = 0.3;



float brightness = 1.0f;
//  -flashlight state


bool flashlight_turned_on = 0; // for flickering

bool fancy = 0;

int flashlight_radius = 300;
int circle_fade_border = flashlight_radius / 20;
int circle_2_border = flashlight_radius / 10; //20
int circle_3_border = flashlight_radius / 2; //100
int inner_circle_border = flashlight_radius - flashlight_radius / 40; //190



float strafe = 0.0;
bool recharging = 0;
float adding_power = 0.0;

bool dying_flashlight = 0;
bool dead_flashlight = 0;
float battery = 1.00;

float xo, yo;

