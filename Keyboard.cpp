#include "GLSetup.h"
#include "Player.h"
#include "Config.h"
#include "Keyboard.h"

extern Player player;

 void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GL_TRUE);

}

void m_key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GL_TRUE);
}

void update_input(GLFWwindow* window) {

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        player.move_towards();
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
        player.run();
    else player.walk();
    if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
        player.crouch();

    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        player.move_back();
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        player.move_left();
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        player.move_right();
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) {
        recharging = 1;
        battery += battery_charging_rate*delta_time;
        if (battery > 1.0) battery = 1.0;
    }
    
}