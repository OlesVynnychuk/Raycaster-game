#include "GLSetup.h"
#include "Map.h"
#include "Player.h"
#include "Game.h"
#include "Mouse.h"
#include "Config.h"

extern Player player;
extern Game game;

float cursor_current_x_position = 5000;

void cursor_position_callback(GLFWwindow* window, double xpos, double ypos)
{

    float cursor_current_y_position = game.Get_screen_centre();
    float x_diff = 0.0;
    float y_diff = 0.0;
    if (xpos > cursor_current_x_position) {
        x_diff = xpos - cursor_current_x_position;
        cursor_current_x_position = xpos;
        player.look_right(x_diff);
    }

    if (xpos < cursor_current_x_position) {
        x_diff = cursor_current_x_position - xpos;
        cursor_current_x_position = xpos;
        player.look_left(x_diff);
    }
    /*
    if (player.looking_up_down) {
        if (ypos > cursor_current_y_position) {
            y_diff = ypos - cursor_current_y_position;
            cursor_current_y_position = ypos;
            player.look_up(y_diff);
        }
        if (ypos < cursor_current_y_position) {
            y_diff = cursor_current_y_position - ypos;
            cursor_current_y_position = ypos;
            player.look_down(y_diff);
        }
    }
    */

}

void m_mouse_callback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && (action == GLFW_PRESS)) {
        double xpos, ypos;
        glfwGetCursorPos(window, &xpos, &ypos);
        int tyle_x = (int)(xpos / mapS);
        int tyle_y = (int)(ypos / mapS);
        map[tyle_x + tyle_y * mapX] = 1 - map[tyle_x + tyle_y * mapX];
    }
}

void mouse_callback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && (action == GLFW_PRESS)) {

        player.flashlight();

    }
}