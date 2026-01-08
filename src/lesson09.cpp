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

float rotation = 0.0f;
glm::vec2 scale (1.0f);
glm::vec2 translation(0.0f);
glm::mat4 identity = glm::mat4(1.0f);


void processInput(GLFWwindow* window){
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS){
        glfwSetWindowShouldClose(window, true);
    }

    if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS){
        translation.y += 1e-2;
    }
    else if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS){
        translation.y -= 1e-2;
    }
    else if(glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS){
        translation.x -= 1e-2;
    }
    else if(glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS){
        translation.x += 1e-2;
    }

    if(glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS){
        rotation += 1e-1;
    }
    else if(glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS){
        rotation -= 1e-1;
    }

    if(glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS){
        scale += 1e-2;
    }

    else if(glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS){
        scale -= 1e-2;
    }
}



int main(int argc, char** argv){

    unsigned int success = GLFW_ALL_SUCCESS;
    unsigned int vertexShader;
    unsigned int fragmentShader;
    unsigned int shaderProgram;
    unsigned int VBO, VAO;
    unsigned int transformLoc;

    float vertices[] = {
        0.0f, 0.0f, 0.4f, 
        0.0f, 0.4f, 0.3f,
        0.4f, 0.3f, 0.2f, 
        0.5f, 0.0f, 0.3f,
        0.0f, 0.3f, 0.0f, 0.0f
    };


    const GLchar* vsources = vertexShaderSource.c_str();
    const GLchar* fsources = fragmentShaderSource.c_str();

    glm::mat4 trans = glm::mat4(1.0f);

    WindowResult* wr = createWindow(800, 600, "2D Translation algorithm");

    if(wr->successCode != success ) {
        glfwTerminate();
        return 0;
    }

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

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void* )0);
    glEnableVertexAttribArray(0);



    // Rendering Loop
    while(!glfwWindowShouldClose(wr->window)){
        processInput(wr->window);
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f); // Dark Teal Background
        glClear(GL_COLOR_BUFFER_BIT);

        // Draw the shape as defined by the vertices array

        glUseProgram(shaderProgram);


        // Implementation of algorithm to use transformation matrices
        // Calculate the translation based on the current timestamp
        trans = glm::mat4(1.0f);

        trans = glm::translate(trans, glm::vec3(translation, 0.0f));
        trans = glm::rotate(trans, glm::radians(rotation), glm::vec3(0, 0, 1));
        trans = glm::scale(trans, glm::vec3(scale, 1.0f));       

        // Send this mat4 matrix to the GPU aka shader

        transformLoc = glGetUniformLocation(shaderProgram, "transform");
        glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(trans));

        // Draw a faint reference ghost house to see how the transformations are affecting the original
        glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(identity));
        glUniform3f(glGetUniformLocation(shaderProgram, "color"), 0.1f, 0.0f, 0.0f);
        glDrawArrays(GL_LINE_LOOP, 0, 7);

        // Draw Transformed House
        glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(trans));
        glUniform3f(glGetUniformLocation(shaderProgram, "color"), 0.0f, 0.7f, 1.0f);
        glDrawArrays(GL_LINE_LOOP, 0, 7);


        // glBindVertexArray(VAO);
        // glDrawArrays(GL_TRIANGLES, 0, sizeof(vertices) / 3);
        
        glfwSwapBuffers(wr->window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);
    glfwTerminate();
    return 0;

}