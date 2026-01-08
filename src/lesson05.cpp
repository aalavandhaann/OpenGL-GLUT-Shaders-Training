#include <iostream>
#include <string>
#include <vector>
#include <glad/glad.h>

#include "utils/windowconstants.h"
#include "utils/mathutils.h"
#include "utils/windowutils.h"

/**
 * A sample program that implements the DDA(Digital diffential analyzer) algorithm to draw straight lines
 */

using namespace std;

const string vertexShaderSource = R"(
    #version 460 core
    layout (location=0) in vec3 aPos;
    uniform float xOffset;
    void main(){
        gl_Position = vec4(aPos.x + xOffset, aPos.y, aPos.z, 1.0);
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


vector<float> drawDDALine(struct Vector a, struct Vector b){

    vector<float> points;
    float tempX = a.x, tempY = a.y;
    unsigned int steps = lineSteps(a, b);
    struct Vector* increments = lineIncrements(a, b);
    
    for (unsigned int i = 0; i <= steps; i++ ){
        points.push_back(tempX);
        points.push_back(tempY);
        tempX += increments->x;
        tempY += increments->y;
    }

    return points;
}


int main(int argc, char** argv){

    unsigned int success = GLFW_ALL_SUCCESS;
    unsigned int vertexShader;
    unsigned int fragmentShader;
    unsigned int shaderProgram;
    unsigned int VBO, VAO;
    float xOffset = 0.0f;
    int offsetLocation;

    const GLchar* vsources = vertexShaderSource.c_str();
    const GLchar* fsources = fragmentShaderSource.c_str();

    struct Vector a = {0.0f, 0.0f};
    struct Vector b = {1.0f, 0.0f};
    // vector<float> points = drawDDALine(a, b);
    WindowResult* wr = createWindow(800, 600, "Welcome to OpenGL FDP");

    
    // for (const float& value: points){
    //     cout << " Value is " << value << endl;
    // }
    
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

    offsetLocation = glGetUniformLocation(shaderProgram, "xOffset");
    glUniform1f(offsetLocation, xOffset);


    

    // Rendering Loop
    while(!glfwWindowShouldClose(wr->window)){

        if(glfwGetKey(wr->window, GLFW_KEY_ESCAPE) == GLFW_PRESS){
            glfwSetWindowShouldClose(wr->window, true);
        }

        offsetLocation = glGetUniformLocation(shaderProgram, "xOffset");
        glUniform1f(offsetLocation, xOffset);

        glClearColor(0.7f, 0.3f, 0.3f, 1.0f); // Dark Teal Background
        glClear(GL_COLOR_BUFFER_BIT);

        // Draw the shape as defined by the vertices array

        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, sizeof(vertices) / 3);


        if(glfwGetKey(wr->window, GLFW_KEY_RIGHT) == GLFW_PRESS){
            xOffset += 1e-2;
        }

        else if(glfwGetKey(wr->window, GLFW_KEY_LEFT) == GLFW_PRESS){
            xOffset -= 1e-2;
        }
        
        glfwSwapBuffers(wr->window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);
    glfwTerminate();
    return 0;
}