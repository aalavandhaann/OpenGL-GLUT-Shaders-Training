/**
 * Program to demonstrate the two line algorithms DDA and Bresenham
 */

#include <iostream>
#include <math.h>
#include <vector>
#include <GLFW/glfw3.h>

#include "utils/windowconstants.h"
#include "utils/windowutils.h"

void drawPixel(int x, int y, float r, float g, float b)
{
    float nx = (x / 400.0f) - 1.0f;
    float ny = 1.0f - (y / 300.0f);

    glColor3f(r, g, b);
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}

void drawGrid()
{
    float nx, ny;
    glColor3f(0.3f, 0.3f, 0.3f);
    glBegin(GL_LINES);

    // vertical lines

    for (int x = 0; x <= 800; x += 20)
    {
        // nx = ((float)x / 400.0f) - 1.0f;
        // glVertex2f(nx, -1.0f);
        // glVertex2f(nx, 1.0f);
        glVertex2i(x, 0);
        glVertex2i(x, 600);
    }

    // Horizontal lines

    for (int y = 0; y <= 600; y += 20)
    {
        // ny = 1.0f - ((float)y / 300.0f);
        // glVertex2f(-1.0f, ny);
        // glVertex2f(1.0f, ny);
        glVertex2i(0, y);
        glVertex2i(800, y);
    }
    glEnd();
}

void drawLineDDA(int x1, int y1, int x2, int y2, float r, float g, float b)
{
    int dx = x2 - x1;
    int dy = y2 - y1;
    int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);

    float xInc = dx / (float)steps;
    float yInc = dy / (float)steps;

    float x = x1;
    float y = y1;

    for (int i = 0; i <= steps; i++)
    {
        drawPixel(round(x), round(y), r, g, b);
        x += xInc;
        y += yInc;
    }
}

void drawLineBreshenham(int x1, int y1, int x2, int y2, float r, float g, float b)
{
    int dx = x2 - x1;
    int dy = y2 - y1;

    int y = y1;
    int error = (2 * dy) - dx;

    for (int x = x1; x <= x2; x++)
    {
        drawPixel(x, y, r, g, b);
        if (error > 0)
        {
            y++;
            error -= 2 * dx;
        }
        error += 2 * dy;
    }
}

int main(int argc, char **argv)
{
    unsigned int success = GLFW_ALL_SUCCESS;

    WindowResult *wr = createWindow(800, 600, "Line Drawing Algorithms");
    if (wr->successCode != success)
    {
        glfwTerminate();
        return 0;
    }

    glfwMakeContextCurrent(wr->window);

    // Setup orthographic Projection
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, 800, 0, 600, -1, 1);
    glMatrixMode(GL_MODELVIEW);

    while (!glfwWindowShouldClose(wr->window))
    {
        glClear(GL_COLOR_BUFFER_BIT);

        // Draw the grid
        drawGrid();

        // Draw Example lines with the both algorithms
        // Line 1: Lines with slope
        drawLineDDA(50, 50, 300, 150, 1.0f, 0.0f, 0.0f);
        drawLineBreshenham(50, 100, 300, 200, 0.0f, 1.0f, 0.0f);

        drawLineDDA(400, 50, 450, 300, 1.0f, 0.0f, 0.0f);        // Red - DDA
        drawLineBreshenham(500, 50, 550, 300, 0.0f, 1.0f, 0.0f); // Green - Bresenham
        // Line 3: Horizontal
        drawLineDDA(50, 400, 300, 400, 1.0f, 0.0f, 0.0f);
        drawLineBreshenham(50, 450, 300, 450, 0.0f, 1.0f, 0.0f);
        // Line 4: Diagonal
        drawLineDDA(400, 400, 700, 500, 1.0f, 0.0f, 0.0f);
        drawLineBreshenham(400, 450, 700, 550, 0.0f, 1.0f, 0.0f);

        glfwSwapBuffers(wr->window);
        glfwPollEvents();
        // Close on ESC
        if (glfwGetKey(wr->window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            glfwSetWindowShouldClose(wr->window, true);
        }
    }

    glfwTerminate();
    return 0;
}