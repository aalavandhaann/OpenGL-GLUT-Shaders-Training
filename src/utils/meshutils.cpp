#include <math.h>
#include <iostream>
#include <numbers>
#include <string>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "utils/meshutils.h"


TexturedCircle::TexturedCircle(float radius, unsigned int segements, glm::vec3 color): _radius(radius), _segments(segements), _color(color), _scale(1.0f) {
    _setupCircleVertices(radius, segements);
    _setupShader();
};

TexturedCircle::~TexturedCircle(){
    destroy();
};


void TexturedCircle::_setupCircleVertices(float radius, unsigned int segments){
    float angle, x, y, tx, ty, diameter = radius * 2.0;
    unsigned int numVertices;
    // The first two vertices, i.e center point
    _vertices.push_back(0.0f);
    _vertices.push_back(0.0f);
    _vertices.push_back(0.0f);

    // The first two texture coordinate
    _vertices.push_back(0.5f);
    _vertices.push_back(0.5f);

    for (unsigned int node = 0; node <= segments; node++){
        angle = ((float)node / (float)segments) * M_PI * 2.0f;
        x = radius * cosf(angle);
        y = radius * sinf(angle);

        // x value to start from 0 instead of -radius
        // Then make it fall within 0-1 range for texture coordinates
        tx = (x + radius) / diameter;

        // y value to start from 0 instead of -radius
        // Then make it fall within 0-1 range for texture coordinates        
        ty = (y + radius) / diameter; 

        _vertices.push_back(x);
        _vertices.push_back(y);
        _vertices.push_back(0.0f);

        _vertices.push_back(tx);
        _vertices.push_back(ty);
    }
};

void TexturedCircle::_setupShader(){
    unsigned int width, height, nrChannels;

    const GLchar* vsources = _vertexShaderSource.c_str();
    const GLchar* fsources = _fragmentShaderSource.c_str();

    _vertexShader = glCreateShader(GL_VERTEX_SHADER);
    _fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    _shaderProgram = glCreateProgram();

    glShaderSource(_vertexShader, 1, &vsources, NULL);
    glShaderSource(_fragmentShader, 1, &fsources, NULL);

    glCompileShader(_vertexShader);
    glCompileShader(_fragmentShader);

    glAttachShader(_shaderProgram, _vertexShader);
    glAttachShader(_shaderProgram, _fragmentShader);
    glLinkProgram(_shaderProgram);
    glDeleteShader(_vertexShader);
    glDeleteShader(_fragmentShader);

    glGenVertexArrays(1, &_VAO);
    glGenBuffers(1, &_VBO);

    glBindVertexArray(_VAO);
    glBindBuffer(GL_ARRAY_BUFFER, _VBO);
    glBufferData(GL_ARRAY_BUFFER, _vertices.size() * sizeof(float), &_vertices[0], GL_STATIC_DRAW);

    // Mapping the position attribute

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*) 0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*) (3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0 );
    glBindVertexArray(0);
};


void TexturedCircle::move(glm::vec3 point){
    _position.x = point.x;
    _position.y = point.y;
    _position.z = point.z;
}

void TexturedCircle::rotate(glm::vec3 angles){
    _rotation.x = angles.x;
    _rotation.y = angles.y;
    _rotation.z = angles.z;
}

void TexturedCircle::scale(glm::vec3 scale){
    _scale.x = scale.x;
    _scale.y = scale.y;
    _scale.z = scale.z;
}

void TexturedCircle::draw(){

    unsigned int transformVariableAddress, colorVariableAddress;

    _transformation = glm::mat4(1.0f);
    _transformation = glm::translate(_transformation, _position);
    _transformation = glm::rotate(_transformation, glm::radians(_rotation.x), glm::vec3(1, 0, 0));
    _transformation = glm::rotate(_transformation, glm::radians(_rotation.y), glm::vec3(0, 1, 0));
    _transformation = glm::rotate(_transformation, glm::radians(_rotation.z), glm::vec3(0, 0, 1));
    _transformation = glm::scale(_transformation, _scale);

    glUseProgram(_shaderProgram);
    glBindVertexArray(_VAO);


    transformVariableAddress = glGetUniformLocation(_shaderProgram, "transform");
    colorVariableAddress = glGetUniformLocation(_shaderProgram, "color");

    glUniformMatrix4fv(transformVariableAddress, 1, GL_FALSE, glm::value_ptr(_transformation));
    glUniform3f(colorVariableAddress, _color.x, _color.y, _color.z);
    glDrawArrays(GL_TRIANGLE_FAN, 0, _segments + 2);
    glBindVertexArray(0);
}

void TexturedCircle::destroy(){
    glDeleteVertexArrays(1, &_VAO);
    glDeleteBuffers(1, &_VBO);
    glDeleteProgram(_shaderProgram);
}

