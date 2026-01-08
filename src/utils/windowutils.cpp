#include <glad/glad.h>
#include "utils/windowconstants.h"
#include "utils/windowutils.h"

using namespace std;


WindowResult* createWindow(unsigned int width, unsigned int height, string windowName){
    WindowResult* wr;
    GLFWwindow* window;

    if(!glfwInit()){
        wr->successCode = GLFW_INIT_FAIL;
        return wr;
    }
    
    window = glfwCreateWindow(width, height, windowName.c_str(), NULL, NULL);

    if(!window){
        glfwTerminate();
        wr->successCode = GLFW_WINDOW_CREATE_FAIL;
        return wr;
    }

    glfwMakeContextCurrent(window);

    if(!gladLoadGLLoader((GLADloadproc) glfwGetProcAddress)){
        wr->successCode = GLFW_PROC_FAIL;
        glfwTerminate();
        return wr;
    }

    wr->window = window;
    wr->successCode = GLFW_ALL_SUCCESS;
    return wr;
}