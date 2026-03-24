#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>
#include <array>
#include <glm/glm/glm.hpp>
#include <glm/glm/gtc/matrix_transform.hpp> // Contains lookAt, perspective, translate, rotate
#include <glm/glm/gtc/type_ptr.hpp>         // Contains value_ptr (critical for passing matrices to the GPU)
#include "config.h"
#include "openGL.h"
#include "shapes.h"
#include "objects.h"
#include "camera.h"

Camera camera;
bool isDragging = false;
float lastX = 400.0f; // Center of the 800x800 window
float lastY = 400.0f;

void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        if (action == GLFW_PRESS) isDragging = true;
        else if (action == GLFW_RELEASE) isDragging = false;       
    }
}

void cursorPositionCallback(GLFWwindow* window, double xposIn, double yposIn) {
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (isDragging) {
        // Calculate the delta. 
        // We invert the standard subtraction here so dragging "pulls" the geometry naturally.
        float xoffset = lastX - xpos; 
        float yoffset = ypos - lastY; 

        camera.processMouseMovement(xoffset, yoffset);
    }
    
    // Update the tracker for the next frame
    lastX = xpos;
    lastY = ypos;
}

void scrollCallback(GLFWwindow* window, double xoffsetIn, double yoffsetIn) {
    float yoffset = static_cast<float>(yoffsetIn);
    
    camera.processMouseScroll(yoffset);
}

int main() {
    Particle particles[3] = {Particle(0), Particle(1), Particle(2)};

    createSphere(resolution, sphereVertices, sphereIndices); // unit sphere

    // Define the rigid step size for your ODE solver (e.g., 10 milliseconds)
    const float dt = 0.001f; 
    
    float t = static_cast<float>(glfwGetTime());
    float accumulator = 0.0f;

    initOpenGL();

    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetCursorPosCallback(window, cursorPositionCallback);
    glfwSetScrollCallback(window, scrollCallback);

    // meat of loop, only ends when window is closed by user or a function inside the loop
    while (!glfwWindowShouldClose(window)) {
        // decouple render loop from pysics sim
        float currentTime = static_cast<float>(glfwGetTime());
        float frameTime = currentTime - t;
        t = currentTime;

        // catch to make sure not doing too many calcs in one step
        if (frameTime > 0.25f) {
            frameTime = 0.25f;
        }
        accumulator += frameTime;

        // --- Physics Sim ---
        while (accumulator >= dt) {
            // pull state values
            glm::vec3 xVec[3];
            glm::vec3 vVec[3];
            float mass[3];
            for (int i=0; i<3; i++) {
                xVec[i] = particles[i].spacialMat[3]; // position vector {x, y, z}
                vVec[i] = particles[i].velocityVec;
                mass[i] = particles[i].mass;
            }

            // find distance vectors
            glm::vec3 rVec[3];
            std::array<int,2> rFlag[3];
            float rVecMag[3];
            for (int i=0; i<3; i++) {
                if (i+1 == 3) {
                    rVec[i] = xVec[0] - xVec[i];
                    rFlag[i] = {i, 0};
                } else {
                    rVec[i] = xVec[i+1] - xVec[i];
                    rFlag[i] = {i, i+1};
                }
                rVecMag[i] = glm::length(rVec[i]);
            }
            //find forces
            glm::vec3 forceVec[3];
            for (int i=0; i<3; i++) {
                int idx1 = i;
                int idx2 = rFlag[i][1];
                forceVec[i] = gravConst * mass[idx1] * mass[idx2] / (rVecMag[idx1] *rVecMag[idx1]) * glm::normalize(rVec[idx1]);
            }
            // find acceleratio
            glm::vec3 accVec[3] = {{0,0,0},{0,0,0},{0,0,0}};
            for (int i=0; i<3; i++) {
                for (int j=0; j<3; j++) {
                    if (rFlag[j][0] == i) {
                        accVec[i] += forceVec[j]/mass[i];
                    } else if (rFlag[j][1] == i) {
                        accVec[i] -= forceVec[j]/mass[i];
                    }
                }
            }

            // update position
            glm::vec3 dxVec[3];
            for (int i=0; i<3; i++) {
                dxVec[i] = vVec[i] * dt + accVec[i] / 2.0f * dt * dt;  
                particles[i].velocityVec += accVec[i] * dt;  

                for (int j=0; j<3; j++) {
                    particles[i].spacialMat[3][j] = xVec[i][j] + dxVec[i][j];
                }
            }

            accumulator -= dt;
        }

        moveCamera(camera); // rotating camera
        // staticCamera(camera);

        drawInstances(particles);

        // tells glfw to process "events" which mean anything from resizing to interacting and key presses
        glfwPollEvents();
    }

    terminateOpenGL();
}