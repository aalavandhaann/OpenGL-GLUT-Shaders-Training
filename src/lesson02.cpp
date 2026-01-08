#include <iostream>
#include "utils/windowconstants.h"
#include "utils/windowutils.h"


int main(int argc, char** argv){

    WindowResult* wr = createWindow(800, 600, "OpenGL 2026");

    unsigned int success = GLFW_ALL_SUCCESS;
    
    if(wr->successCode != success ) {
        glfwTerminate();
        return 0;
    }

    while(!glfwWindowShouldClose(wr->window)){
        glClearColor(0.1f, 0.3f, 0.3f, 1.0f); // Dark Teal Background
        glClear(GL_COLOR_BUFFER_BIT);
        glfwSwapBuffers(wr->window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

