#ifndef WINDOWUTILS_H
#define WINDOWUTILS_H

#include <string>
#include <GLFW/glfw3.h>
// #include <glad/glad.h>

struct WindowResult{
    GLFWwindow* window;
    unsigned int successCode = GLFW_ALL_SUCCESS;
};

WindowResult* createWindow(unsigned int width, unsigned int height, std::string windowName);


#endif