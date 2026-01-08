#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "utils/windowconstants.h"
#include "utils/windowutils.h"
#include "utils/meshutils.h"


using namespace std;



int main(int argc, char** argv){

    unsigned int success = GLFW_ALL_SUCCESS;
    WindowResult* wr = createWindow(800, 600, "2D Translation algorithm");
    
    if(wr->successCode != success ) {
        glfwTerminate();
        return 0;
    }

    TexturedCircle sun = TexturedCircle(0.3, 36, glm::vec3(1.0, 0.0, 0.0));
    TexturedCircle moon = TexturedCircle(0.03, 36, glm::vec3(1.0, 1.0, 1.0)); 
    TexturedCircle earth = TexturedCircle(0.1, 36, glm::vec3(0.0, 0.0, 1.0));

    earth.move(glm::vec3(0.0, 0.5f, 0.0));


     // Rendering Loop
    while(!glfwWindowShouldClose(wr->window)){

        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        earth.draw();
        sun.draw();
        moon.draw();

        
        glfwSwapBuffers(wr->window);
        glfwPollEvents();

    }

    glfwTerminate();
    return 0;
}