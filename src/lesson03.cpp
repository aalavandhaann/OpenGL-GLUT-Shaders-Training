#include <iostream>
#include <string>

#include <glad/glad.h>

#include "utils/windowconstants.h"
#include "utils/windowutils.h"

using namespace std;

const string vertexShaderSource = R"(
    #version 460 core
    layout (location=0) in vec3 aPos;
    void main(){
        gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);
    }
                                        
)";

const string fragmentShaderSource = R"(
    #version 460 core
    in vec3 aPos;
    out vec4 FragColor;
    void main(){
        FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f); // Orange Color        
    }
)";

int main(int argc, char** argv){

    unsigned int success = GLFW_ALL_SUCCESS;
    const GLchar* vsources = vertexShaderSource.c_str();
    const GLchar* fsources = fragmentShaderSource.c_str();

    WindowResult* wr = createWindow(800, 600, "Welcome to OpenGL FDP");


    unsigned int vertexShader;
    unsigned int fragmentShader;
    unsigned int shaderProgram;
    unsigned int VBO, VAO;

    
    if(wr->successCode != success ) {
        glfwTerminate();
        return 0;
    }

    // Build and Compile the shaders 


    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

    glShaderSource(vertexShader, 1, &vsources, NULL);
    glCompileShader(vertexShader);


    glShaderSource(fragmentShader, 1, &fsources, NULL);
    glCompileShader(fragmentShader);

    shaderProgram = glCreateProgram();

    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // Setting up the triangle with one vertex (x, y, z coordinates)

    float vertices[] = {
        0.0f, 0.0f, 0.0f,
        0.5f, 0.0f, 0.0f,
        0.0f, 0.5f, 0.0f,

        0.5f, 0.0f, 0.0f,
        0.5f, 0.5f, 0.0f,
        0.0f, 0.5f, 0.0f,

        // 0.5f, 0.0f, 0.0f,
        // 1.0f, 0.5f, 0.0f,
        // 0.5f, 0.5f, 0.0f,

    };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void* )0);
    glEnableVertexAttribArray(0);
    

    // Rendering Loop
    while(!glfwWindowShouldClose(wr->window)){
        glClearColor(0.7f, 0.3f, 0.3f, 1.0f); // Dark Teal Background
        glClear(GL_COLOR_BUFFER_BIT);

        // Draw the shape as defined by the vertices array

        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, sizeof(vertices) / 3);

        glfwSwapBuffers(wr->window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);
    glfwTerminate();
    return 0;
}