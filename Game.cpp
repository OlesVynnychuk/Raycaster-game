#include "GLSetup.h"
#include "Game.h"
#include "Config.h"
#include "Keyboard.h"
#include "Mouse.h"
#include "MapDrawer.h"
#include "Screen.h"    
#include "Player.h"

extern Player player;

Game::Game() {}

Game::~Game() {
    glfwTerminate();
}
void Game::Run() {
    InitMapWindow();
    InitGameWindow();
    GameLoop();
}
int Game::Get_window_height() {
    return window_height;
}
int Game::Get_window_width() {
    return window_width;
}
void Game::Set_window_height(int h) {
    window_height = h;
}
void Game::Set_window_width(int w) {
    window_width = w;
}
float Game::Get_screen_centre() {    
    return screen_centre;
}
void Game::Init() {
    if (!glfwInit()) {
        std::cerr << "GLFW init failed!\n";
        exit(-1);
    }

    const GLFWvidmode* mode = glfwGetVideoMode(glfwGetPrimaryMonitor());
    window_width = mode->width;
    window_height = mode->height;
    rays_num = window_width;
    screen_centre = window_height / 2;
}

void Game::InitMapWindow() {
    Init();
    map_window = glfwCreateWindow(mapS * mapX, mapS * mapY, "Main Menu", NULL, NULL);
    if (!map_window)
    {
        exit(-1);
    }
    glfwMakeContextCurrent(map_window);
    glewInit();
    glOrtho(0, mapX * mapS, mapY * mapS, 0, -1, 1);

    glfwSetKeyCallback(map_window, m_key_callback);
    glfwSetMouseButtonCallback(map_window, m_mouse_callback);

    while (!glfwWindowShouldClose(map_window))
    {
        glClear(GL_COLOR_BUFFER_BIT);
        draw_map_2D();

        glfwSwapBuffers(map_window);
        glfwPollEvents();
    }

    glfwDestroyWindow(map_window);
}

void Game::InitGameWindow() {
    window = glfwCreateWindow(window_width, window_height, "Ray Caster 3D", NULL, NULL);

    if (!window) exit(-1);
    
    glfwMakeContextCurrent(window);
    glewInit();
    glOrtho(0, window_width, window_height, 0, -1, 1);


    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetKeyCallback(window, key_callback);
    glfwSetCursorPosCallback(window, cursor_position_callback);
    glfwSetMouseButtonCallback(window, mouse_callback);
    GameLoop();
}




void Game::GameLoop() {
    previous_time = glfwGetTime();
    while (!glfwWindowShouldClose(window))
    {

        double current_time = glfwGetTime();
        delta_time = current_time - previous_time;
        previous_time = current_time;
        fps_timer += delta_time;
        /* Render here */
        glClear(GL_COLOR_BUFFER_BIT);
        calculate_screen();
        glfwSwapBuffers(window); // Swap front and back buffers 
        glfwPollEvents();
        update_input(window);
       
        time_related_actions();
        day_cycle_logic();

        /* Poll for and process events */
        
        

        
        
    }
}


void Game::time_related_actions() {
    seconds_passed += static_cast<float>(delta_time);

    if (strafe > 0) {
        strafe -= 200 * delta_time;
    }
    if (strafe < 0) {
        strafe += 200 * delta_time;
    }
    
    frame_count++;
    if (fps_timer > 0.5) {
        recharging = 0;
        if (dying_flashlight) player.flashlight_on = 1 - player.flashlight_on;
        
    }
    if (fps_timer > 1.0) {
        if (player.flashlight_on) {
            if (battery > 0) {
                battery -= battery_dying_rate*delta_time;
            }
        }
        
        if (seconds_passed >= total_day_cycle) {
            seconds_passed = 0.0;
        }

        double fps = frame_count / fps_timer;
        std::cout << "FPS:" << fps << "\n";
        std::string title = "Ray Caster 3D | FPS: " + std::to_string((int)fps);
        glfwSetWindowTitle(window, title.c_str());
        frame_count = 0;
        fps_timer = 0.0;


    }
}

void Game::day_cycle_logic() {
    

    if (seconds_passed < morning_duration) { 
        day_time = MORNING;
        float coefficient = static_cast<float>(seconds_passed) / (morning_duration);
        sky_r_mod = 1.5f - (0.5f * coefficient); // from 1.5 to 1.0
        sky_b_mod = 3.0f - (2.0f * coefficient); // from 3.0 to 1.0
        brightness = coefficient;
    }
    else if (seconds_passed < morning_duration + day_duration) { 
        day_time = DAY;
        brightness = 1.0;
        sky_r_mod = 1.0f;
        sky_b_mod = 1.0f;
    }
    else if (seconds_passed < morning_duration + day_duration + evening_duration) { 
        day_time = EVENING;
        float evening_time = seconds_passed - (morning_duration + day_duration);
        float coefficient = static_cast<float>(evening_time) / evening_duration;
        sky_r_mod = 1.0f + (0.5f * coefficient);  // from 1.0 to 1.5
        sky_b_mod = 1.0f + (2.0f * coefficient); // from 1.0 to 3.0
        brightness = 1.0 - coefficient;
    }
    else {
        day_time = NIGHT;
        brightness = 0.0f;
    }
}

