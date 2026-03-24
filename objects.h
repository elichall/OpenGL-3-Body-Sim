#ifndef OBJECTS_H
#define OBJECTS_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <vector>
#include <glm/glm/glm.hpp>
#include <glm/glm/gtc/matrix_transform.hpp> // Contains lookAt, perspective, translate, rotate
#include <glm/glm/gtc/type_ptr.hpp>         // Contains value_ptr (critical for passing matrices to the GPU)
#include "config.h"
#include "shapes.h"

struct Particle {
    int instance;
    glm::mat4 spacialMat;
    glm::vec3 velocityVec;
    glm::vec3 color;
    float mass;
    
    // density, size, color

    Particle(int idx) {
        instance = idx;
        glm::mat4 rotTranMat = glm::translate(rotation0[instance], position0[instance]);
        glm::mat4 scalingMat = glm::scale(glm::mat4(1.0f), glm::vec3(diameter0[idx]));

        spacialMat = rotTranMat * scalingMat;
        velocityVec = velocity0[idx];
        mass = mass0[idx];
        color = color0[idx];
        // add more when needed
    };
};

#endif