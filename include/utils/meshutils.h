#ifndef MESHUTILS_H
#define MESHUTILS_H

#include <string>
#include <vector>
#include <glm/glm.hpp>


class TexturedCircle{
    private:
        unsigned int _vertexShader;
        unsigned int _fragmentShader;
        unsigned int _shaderProgram;
        unsigned int _VAO, _VBO;
        unsigned int _segments;

        float _radius;

        std::vector<float> _vertices;
        
        glm::vec3 _position;
        glm::vec3 _rotation;
        glm::vec3 _scale;
        
        glm::vec3 _color;
        
        glm::mat4 _transformation;



        const std::string _vertexShaderSource = R"(
            #version 460 core
            
            layout (location=0) in vec3 aPos;
            out vec2 TexCoord;
            uniform mat4 transform; // Our transformation matrix

            void main(){
                gl_Position = transform * vec4(aPos, 1.0);
            }
                                                
        )";

        const std::string _fragmentShaderSource = R"(
            #version 460 core
            out vec4 FragColor;
            uniform vec3 color;
            void main(){
                FragColor = vec4(color, 1.0);
            }
        )";

    private: 
        void _setupCircleVertices(float radius, unsigned int segments);
        void _setupShader();

    public:
        TexturedCircle(float radius, unsigned int segments, glm::vec3 color);
        ~TexturedCircle();

        void move(glm::vec3 point);
        void rotate(glm::vec3 angles);
        void scale(glm::vec3 scale);
        void destroy();
        void draw();
};

#endif