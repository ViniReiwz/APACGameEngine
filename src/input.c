#include "apacge_main.h"

void processKeyInput(GLFWwindow* window)
{
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, 1);
    }
}

void processInput(GLFWwindow* window)
{
    processKeyInput(window);
}