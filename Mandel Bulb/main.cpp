#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_access.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <Windows.h>

#include <iostream>
#include <stdio.h>
#include <cmath>
#include <fstream>

#include "shaderClass.h"
#include "VAO.h"
#include "VBO.h"
#include "EBO.h"

#define DIM 256
#define POWER 8
#define ITERATIONS 10

#define SIZE 500000000 
#define M_PI 3.14159265358979323846264338327950288

#define INTRARE 2

const float width = 1920;
const float height = 1080;

float* vertices;

void Mandelbulb_points(float* vertices, int &lg , int resolution, int maxIterations, int n);
void Matrix_rotation(int shaderID, glm::mat4* model, int to_rotate);
void Matrix_projection(int shaderID, float x, float y, float fov);
void Get_Input(GLFWwindow* window, float& x, float& y, float& fov, int& to_rotate);

float mapIntFloat(int value, int left_1, int right_1, float left_2, float right_2) { return (value - left_1) * (right_2 - left_2) / (right_1 - left_1) + left_2; }

int main(void)
{

    std::ios_base::sync_with_stdio(0);

    GLFWwindow* window;
    if (!glfwInit())
        return 0;
    window = glfwCreateWindow(width, height, "Hello World", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        return 0;
    }
    glfwMakeContextCurrent(window);
    
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        std::cout << "glew failed";
        return 0;
    }
    glEnable(GL_DEPTH_TEST);

    Shader shader = Shader("default.vert", "default.frag");

    vertices = new float[SIZE];

    int lg = 0;
    if (INTRARE == 1) {
        Mandelbulb_points(vertices, lg, DIM, ITERATIONS, POWER);
    }
    else {
        FILE* fisier = fopen("object8.in", "r");
        lg = 239395000; //285900000 
        for (int i = 0; i < lg; i++) {
            fscanf(fisier, "%f", &vertices[i]);
            //printf("%f%\n", (float)i * 100 / (float)lg);
        }
    }
    

    VAO VAO1;
    VAO1.Bind();

    VBO VBO1 = VBO(vertices, sizeof(float) * SIZE);

    VAO1.LinkVBO(0, 3, GL_FLOAT, 6 * sizeof(float), (void*)0);
    VAO1.LinkVBO(1, 3, GL_FLOAT, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    VAO1.Unbind();
    VBO1.Unbind();

    GLuint uniID = glGetUniformLocation(shader.ID, "scale");
    
    glm::mat4 model = glm::mat4(1.0f);

    float x = 0.0f, y = 0.0f;
    float fov = 45.0f;
    int to_rotate;

    shader.Activate();

    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        Get_Input(window, x, y, fov, to_rotate);

        Matrix_rotation(shader.ID, &model, to_rotate);

        Matrix_projection(shader.ID, x, y, fov);

        VAO1.Bind();
        glDrawArrays(GL_POINTS, 0, lg);
        VAO1.Unbind();

        glfwSwapBuffers(window);

        Sleep(20);
    }

    VAO1.Delete();
    VBO1.Delete();

    delete[] vertices;

    glfwTerminate();
    return 0;
}

void Get_Input(GLFWwindow* window, float& x, float& y, float& fov, int& to_rotate) {

    int state = glfwGetKey(window, GLFW_KEY_W);
    if (state == GLFW_PRESS)
    {
        y += 0.01f;
    }
    state = glfwGetKey(window, GLFW_KEY_S);
    if (state == GLFW_PRESS)
    {
        y -= 0.01f;
    }
    state = glfwGetKey(window, GLFW_KEY_A);
    if (state == GLFW_PRESS)
    {
        x -= 0.01f;
    }
    state = glfwGetKey(window, GLFW_KEY_D);
    if (state == GLFW_PRESS)
    {
        x += 0.01f;
    }

    if (to_rotate != 2) {
        to_rotate = 0;
        state = glfwGetKey(window, GLFW_KEY_Q);
        if (state == GLFW_PRESS)
        {
            to_rotate = -1;
        }
        state = glfwGetKey(window, GLFW_KEY_E);
        if (state == GLFW_PRESS)
        {
            to_rotate = 1;
        }
    }

    state = glfwGetKey(window, GLFW_KEY_LEFT_CONTROL);
    if (state == GLFW_PRESS)
    {
        fov -= 1.0f;
    }
    state = glfwGetKey(window, GLFW_KEY_LEFT_SHIFT);
    if (state == GLFW_PRESS)
    {
        fov += 1.0f;
    }

    state = glfwGetKey(window, GLFW_KEY_SPACE);
    if (state == GLFW_PRESS)
    {
        if (to_rotate == 2)
            to_rotate = 0;
        else
            to_rotate = 2;
    }

}

void Matrix_rotation(int shaderID, glm::mat4* model, int to_rotate) {
    

    glm::mat4 rotate = glm::mat4(1.0f);

    if (to_rotate == 1 || to_rotate == 2) {

        rotate = glm::rotate(rotate, 0.02f, glm::vec3(0, 1, 0));
        *model = (*model) * rotate;

    }
    if (to_rotate == -1) {

        rotate = glm::rotate(rotate, -0.02f, glm::vec3(0, 1, 0));
        *model = (*model) * rotate;

    }
    
    int modelLoc = glGetUniformLocation(shaderID, "model");
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(*model));
        
}

void Matrix_projection(int shaderID, float x, float y, float fov) {

    glm::mat4 view = glm::mat4(1.0f);
    glm::mat4 proj = glm::mat4(1.0f);

    view = glm::translate(view, glm::vec3(x, y, -5.0f));
    proj = glm::perspective(glm::radians(fov), (float)(width / height), 0.1f, 100.0f);

    int viewLoc = glGetUniformLocation(shaderID, "view");
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
    int projLoc = glGetUniformLocation(shaderID, "proj");
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(proj));

}

void Mandelbulb_points(float* vertices, int& lg, int resolution, int maxIterations, int n) {

    int i, j, k, iterations;
    float x, y, z;
    float newX, newY, newZ;
    glm::vec3 zeta, c;

    for (i = 0; i < resolution; ++i) {
        for (j = 0; j < resolution; ++j) {

            bool edge = 0;
            for (k = 0; k < resolution; ++k) {
                x = mapIntFloat(i, 0, DIM, -1.0f, 1.0f);
                y = mapIntFloat(j, 0, DIM, -1.0f, 1.0f);
                z = mapIntFloat(k, 0, DIM, -1.0f, 1.0f);

                zeta[0] = x;
                zeta[1] = y;
                zeta[2] = z;

                for (iterations = 0; iterations < maxIterations; ++iterations) {
                    c[0] = sqrt(zeta[0] * zeta[0] + zeta[1] * zeta[1] + zeta[2] * zeta[2]);
                    c[1] = atan2(sqrt(zeta[0] * zeta[0] + zeta[1] * zeta[1]), zeta[2]);
                    c[2] = atan2(zeta[1], zeta[0]);

                    newX = pow(c[0], n) * sin(c[1] * n) * cos(c[2] * n);
                    newY = pow(c[0], n) * sin(c[1] * n) * sin(c[2] * n);
                    newZ = pow(c[0], n) * cos(c[1] * n);

                    zeta[0] = newX + x;
                    zeta[1] = newY + y;
                    zeta[2] = newZ + z;

                    if (zeta[0] > 2) { edge = 0; break; }
                }
                if (iterations >= maxIterations) {
                    if (!edge) {
                        edge = true;

                        if (iterations >= maxIterations) {;
                            vertices[lg++] = x;
                            vertices[lg++] = y;
                            vertices[lg++] = z;
                            vertices[lg++] = (1 + sin(2 * M_PI * x)) / 2;
                            vertices[lg++] = (1 + sin(2 * M_PI * (y + 0.33f))) / 2;
                            vertices[lg++] = (1 + sin(2 * M_PI * (z + 0.73f))) / 2;
                            
                        }

                    }
                }
            }
        }
    }
}