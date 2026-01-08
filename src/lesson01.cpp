#include <iostream>
#include <GL/freeglut.h>
#include <glad/glad.h>

using namespace std;

void display(){
    glClear(GL_COLOR_BUFFER_BIT);
    glFlush();
}

int main(int argc, char** argv){
    
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);

    glutInitWindowSize(400, 400);
    glutCreateWindow("OpenGL Version Check");

    // Print OpenGL Information

    cout << "OpenGL Version : " << glGetString(GL_VERSION) << endl;
    cout << "OpenGL Vendor : " << glGetString(GL_VENDOR) << endl;
    cout << "OpenGL Renderer : " << glGetString(GL_RENDERER) << endl;

    glutDisplayFunc(display);
    glutMainLoop();
    
    return 0;
}


