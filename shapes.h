#ifndef SHAPES_H
#define SHAPES_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm/glm.hpp>
#include <glm/glm/gtc/matrix_transform.hpp> // Contains lookAt, perspective, translate, rotate
#include <glm/glm/gtc/type_ptr.hpp>         // Contains value_ptr (critical for passing matrices to the GPU)

GLfloat cubeVertices[] = {
    -0.5f, -0.5f, 0.5f, // front Lower left corner
    0.5f, -0.5f, 0.5f, // front Lower right corner
    0.5f, 0.5f, 0.5f, // front Upper right corner 
    -0.5f, 0.5f, 0.5f, // front Upper left corner

    -0.5f, -0.5f, -0.5f, // back Lower left corner
    0.5f, -0.5f, -0.5f, // back Lower right corner
    0.5f, 0.5f, -0.5f, // back Upper right corner
    -0.5f, 0.5f, -0.5f // back Upper left corner
};
GLuint cubeIndices[] = {
    0, 1, 2,   2, 3, 0, // Front face
    1, 5, 6,   6, 2, 1, // Right 
    5, 4, 7,   7, 6, 5, // Back  
    4, 0, 3,   3, 7, 4, // Left  
    3, 2, 6,   6, 7, 3, // Top   
    4, 5, 1,   1, 0, 4  // Bottom
}; 

void createCube() {

}

std::vector<GLfloat> sphereVertices;
std::vector<GLuint> sphereIndices;

// Gemini helped with this one
void createSphere(const int resolution[2], std::vector<GLfloat>& vertices, std::vector<GLuint>& indices) {
    float radius = 0.5f; // 1 unit diameter sphere

    int sectors = resolution[0];
    int stacks = resolution[1];

    for (int i = 0; i <= stacks; i++) {
        float ph = M_PI / 2.0f - M_PI * (float)i / (float)stacks;
        float cosph = cosf(ph);
        float sinph = sinf(ph);

        for (int j = 0; j <= sectors; j++) {
            float th = 2.0f * M_PI * (float)j / (float)sectors;

            GLfloat x = radius * cosph * sinf(th);
            GLfloat y = radius * sinph;
            GLfloat z = radius * cosph * cosf(th);

            vertices.push_back(x);
            vertices.push_back(y);
            vertices.push_back(z);
        }
    }

    for (int i = 0; i < stacks; ++i) {
        for (int j = 0; j < sectors; ++j) {
            GLuint k1 = i * (sectors + 1) + j;
            GLuint k2 = k1 + sectors + 1;

            // Top stack only requires one triangle per sector (degenerate quad)
            if (i != 0) { 
                indices.push_back(k1);
                indices.push_back(k2);
                indices.push_back(k1 + 1);
            }
            // Bottom stack only requires one triangle per sector
            if (i != (stacks - 1)) { 
                indices.push_back(k1 + 1);
                indices.push_back(k2);
                indices.push_back(k2 + 1);
            }
        }
    }
}

#endif