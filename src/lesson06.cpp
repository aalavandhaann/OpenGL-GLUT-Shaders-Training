#include <iostream>
#include <string>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>


#include "utils/windowconstants.h"
#include "utils/windowutils.h"

using namespace std;


const string vertexShaderSource = R"(
    #version 460 core
    layout (location=0) in vec3 aPos;
    uniform mat4 transform; // Our transformation matrix
    void main(){
        gl_Position = transform * vec4(aPos, 1.0);
    }
                                        
)";

const string fragmentShaderSource = R"(
    #version 460 core
    out vec4 FragColor;
    void main(){
        FragColor = vec4(0.0f, 1.0f, 0.7f, 1.0f); // Teal Color        
    }
)";


int main(int argc, char** argv){

    unsigned int success = GLFW_ALL_SUCCESS;
    unsigned int vertexShader;
    unsigned int fragmentShader;
    unsigned int shaderProgram;
    unsigned int VBO, VAO;
    unsigned int transformLoc;

    float tx, ty, dirX, dirY;

    float vertices[] = {
        -0.2f, -0.2f, 0.0f,
        0.2f, -0.2f, 0.0f,
        0.0f, 0.2f, 0.0f,

        // 0.5f, 0.0f, 0.0f,
        // 0.5f, 0.5f, 0.0f,
        // 0.0f, 0.5f, 0.0f,

        // 0.5f, 0.0f, 0.0f,
        // 1.0f, 0.5f, 0.0f,
        // 0.5f, 0.5f, 0.0f,

    };


    const GLchar* vsources = vertexShaderSource.c_str();
    const GLchar* fsources = fragmentShaderSource.c_str();

    WindowResult* wr = createWindow(800, 600, "2D Translation algorithm");

    if(wr->successCode != success ) {
        glfwTerminate();
        return 0;
    }

    dirX = 1.0f;
    dirY = 1.0f;

    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    shaderProgram = glCreateProgram();

    glShaderSource(vertexShader, 1, &vsources, NULL);
    glShaderSource(fragmentShader, 1, &fsources, NULL);

    glCompileShader(vertexShader);
    glCompileShader(fragmentShader);

    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);    

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void* )0);
    glEnableVertexAttribArray(0);



    // Rendering Loop
    while(!glfwWindowShouldClose(wr->window)){

        glClearColor(0.1f, 0.1f, 0.1f, 1.0f); // Dark Teal Background
        glClear(GL_COLOR_BUFFER_BIT);

        // Draw the shape as defined by the vertices array

        glUseProgram(shaderProgram);


        // Implementation of algorithm to use transformation matrices

        glm::mat4 trans = glm::mat4(1.0f);

        // Calculate the translation based on the current timestamp

        tx = (float) glfwGetTime() * 0.5f * dirX; 
        ty = (float) glfwGetTime() * 0.5f * dirY;

        // dirX = (tx > 1.0 ) ? -1 : (tx < 0.0) ? 1 : dirX;
        // dirY = (ty > 1.0 ) ? -1 : (ty < 0.0) ? 1 : dirY;

        cout << "TX AND TY ::: " << tx << ", " << ty << endl;

        trans = glm::translate(trans, glm::vec3(tx, ty, 0.0f));

        // Send this mat4 matrix to the GPU aka shader

        transformLoc = glGetUniformLocation(shaderProgram, "transform");
        glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(trans));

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