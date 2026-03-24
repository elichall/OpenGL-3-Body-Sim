#ifndef CAMERA_H
#define CAMERA_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm/glm.hpp>
#include <glm/glm/gtc/matrix_transform.hpp> 
#include <glm/glm/gtc/type_ptr.hpp>         
#include "openGL.h"

// Gemini written Camera
class Camera {
public:
    float radius = 5.0f;
    float yaw = 90.0f;   // Initialize looking down the Z axis
    float pitch = 0.0f;  // Initialize level with the equator

    glm::vec3 targetVec = {0.0f, 0.0f, 0.0f}; // Focal point
    glm::vec3 upVec = {0.0f, 1.0f, 0.0f};     // Global up

    glm::mat4 viewMat() {
        // Convert degrees to radians for trigonometric functions
        float radYaw = glm::radians(yaw);
        float radPitch = glm::radians(pitch);

        // Standard spherical-to-Cartesian transformation
        float camX = radius * cosf(radPitch) * cosf(radYaw);
        float camY = radius * sinf(radPitch);
        float camZ = radius * cosf(radPitch) * sinf(radYaw);

        glm::vec3 cameraPos = glm::vec3(camX, camY, camZ);
        return glm::lookAt(cameraPos, targetVec, upVec);
    }

    // Maps 2D mouse deltas to 3D orbital angles
    void processMouseMovement(float xoffset, float yoffset) {
        float sensitivity = 0.2f; // Scalar for how fast the camera rotates
        yaw += xoffset * sensitivity;
        pitch += yoffset * sensitivity;

        // Prevent Gimbal Lock
        if (pitch > 89.0f) pitch = 89.0f;
        if (pitch < -89.0f) pitch = -89.0f;
    }

    void processMouseScroll(float yoffset) {
        float zoomSensitivity = 1.0f;
        radius -= yoffset * zoomSensitivity;

        // Clamp the zoom bounds
        if (radius < 1.0f) radius = 1.0f;
        if (radius > 50.0f) radius = 50.0f;
    }
};

void moveCamera(Camera& camera) {
    glm::mat4 viewMat = camera.viewMat();
    glm::mat4 projectionMat = glm::perspective(glm::radians(45.0f), 800.0f / 800.0f, 0.1f, 100.0f);
    moveCameraGL(viewMat, projectionMat);
}

#endif

// class Camera {
//     private:

//     float cameraDist = 5.0f;
//     float cameraHeight = 1.0f;

//     glm::vec3 targetVec = {0.0f, 0.0f, 0.0f}; // where we are looking at
//     glm::vec3 upVec = {0.0f, 1.0f, 0.0f}; // where is up?

//     public:

//     glm::vec3 cameraPosition(float t) {// current camera position
//         return {cameraDist * sinf(t), cameraHeight, cameraDist * cosf(t)};
//     }
//     glm::mat4 viewMat(float t) {
//         return {glm::lookAt(cameraPosition(t), targetVec, upVec)};
//     }
// };

// void moveCamera(Camera camera, float t) {
//     // --- Camera ---

//     // make transform matricies for camera
//     glm::mat4 viewMat = camera.viewMat(t);
//     // perspective projection: 45-degree field of view, 800x800 aspect ratio, near/far clipping planes
//     glm::mat4 projectionMat = glm::perspective(glm::radians(45.0f), 800.0f / 800.0f, 0.1f, 100.0f);

//     moveCameraGL(viewMat, projectionMat);
//     // --- End Camera ---
// }

// void staticCamera(Camera camera) {
//     glm::mat4 viewMat = camera.viewMat(0.0f);
//     // perspective projection: 45-degree field of view, 800x800 aspect ratio, near/far clipping planes
//     glm::mat4 projectionMat = glm::perspective(glm::radians(45.0f), 800.0f / 800.0f, 0.1f, 100.0f);

//     moveCameraGL(viewMat, projectionMat);
//     // --- End Camera ---
// }

