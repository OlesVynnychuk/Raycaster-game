#pragma once

struct GLFWwindow;

class Game {
public:
    Game();
    ~Game();

    void Run();

    double previous_time = 0.0;
    double fps_timer = 0.0;
    int frame_count = 0;
    float seconds_passed = 0.0f;
    bool full_screen = 0;
    int Get_window_height();
    int Get_window_width();
    float Get_screen_centre();
    void Set_window_height(int h);
    void Set_window_width(int w);
private:
    GLFWwindow* window;
    GLFWwindow* map_window;

   
    int window_height = 1600;
    int window_width = 1600;
    float screen_centre = window_height / 2;

    void Init();
    void InitGameWindow();
    void InitMapWindow();
    void GameLoop();
    
    void time_related_actions();
    void day_cycle_logic();
};