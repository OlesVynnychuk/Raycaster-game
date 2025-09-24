#include "Input.h""
#include "Engine.h"
#include "Flashlight.h"
#include "Player.h"


extern Flashlight f;
extern Player p;
extern Engine e;

Input::Input(){}

void Input::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GL_TRUE);

}

void Input::m_key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GL_TRUE);
}


void Input::m_mouse_callback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && (action == GLFW_PRESS)) {
        double xpos, ypos;
        glfwGetCursorPos(window, &xpos, &ypos);
        int tyle_x = (int)(xpos / e.GET_mapS());
        int tyle_y = (int)(ypos / e.GET_mapS());
        e.FLIP_map(tyle_x + tyle_y * e.GET_mapX());
    }
}

void Input::mouse_callback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && (action == GLFW_PRESS)) {

        p.flashlight();

    }
}
float Input::cursor_current_x_position = 5000;
float Input::cursor_current_y_position = e.GET_screen_centre();

void Input::cursor_position_callback(GLFWwindow* window, double xpos, double ypos)
{
    float x_diff = 0.0;
    float y_diff = 0.0;
    if (xpos > cursor_current_x_position) {
        x_diff = xpos - cursor_current_x_position;
        cursor_current_x_position = xpos;
        p.look_right(x_diff);
    }

    if (xpos < cursor_current_x_position) {
        x_diff = cursor_current_x_position - xpos;
        cursor_current_x_position = xpos;
        p.look_left(x_diff);
    }
    if (p.GET_looking_up_down()) {
        if (ypos > cursor_current_y_position) {
            y_diff = ypos - cursor_current_y_position;
            cursor_current_y_position = ypos;
            p.look_up(y_diff);
        }
        if (ypos < cursor_current_y_position) {
            y_diff = cursor_current_y_position - ypos;
            cursor_current_y_position = ypos;
            p.look_down(y_diff);
        }
    }

}