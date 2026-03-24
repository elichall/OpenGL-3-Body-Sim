#ifndef OPEN_GL_H
#define OPEN_GL_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <glm/glm/glm.hpp>
#include <glm/glm/gtc/matrix_transform.hpp> // Contains lookAt, perspective, translate, rotate
#include <glm/glm/gtc/type_ptr.hpp>         // Contains value_ptr (critical for passing matrices to the GPU)
#include "config.h"
#include "shapes.h"
#include "objects.h"

GLFWwindow* window;
GLuint VAO, geometryVBO, instanceVBO, colorVBO, EBO; 
GLuint shaderProgram;
GLuint modelLoc, viewLoc, projLoc, wireframeColorLoc, isWireframeLoc;

// making shaders is out of scope so just import them
const char* instancedVertexShaderSource = "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "layout (location = 1) in mat4 instanceMatrix;\n" 
    "layout (location = 5) in vec3 aColor;\n" // NEW: Color attribute
    "out vec3 ParticleColor;\n"               // NEW: Output to rasterizer
    "uniform mat4 view;\n"
    "uniform mat4 projection;\n"
    "void main()\n"
    "{\n"
    "   ParticleColor = aColor;\n"            // Pass the data through
    "   gl_Position = projection * view * instanceMatrix * vec4(aPos, 1.0);\n"
    "}\0";
const char* fragmentShaderSource = "#version 330 core\n"
    "out vec4 FragColor;\n"
    "in vec3 ParticleColor;\n"                // NEW: Input from Vertex Shader
    "uniform vec4 wireframeColor;\n"          // NEW: For the black edges
    "uniform int isWireframe;\n"              // NEW: State toggle
    "void main()\n"
    "{\n"
    "   if(isWireframe == 1)\n"
    "       FragColor = wireframeColor;\n"
    "   else\n"
    "       FragColor = vec4(ParticleColor, 1.0f);\n" // Append 1.0f for Alpha
    "}\n\0";

int initOpenGL() {
    glfwInit();

    // version of GLFW
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, MY_GLFW_MAJOR_VERSION);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, MY_GLFW_MINOR_VERSION);
    // core or complementary profile (informs glfw about what features it has)
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    //                                    (width, height, title, fullscreen?, N/A)
    window = glfwCreateWindow(800, 800, "3-Body Sim", NULL, NULL);
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    // tells glfw we want to use the window in our current context (OpenGL object)
    glfwMakeContextCurrent(window);

    // glad integrates openGL with the glfw window object 
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // area of the window we want open gl to render in
    glViewport(MY_WINDOW_AREA[0], MY_WINDOW_AREA[0], MY_WINDOW_AREA[1], MY_WINDOW_AREA[1]);

    // --- Shader Handeling ---

    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    // reference value, one string for whole shader, point to source code, NULL 
    glShaderSource(vertexShader, 1, &instancedVertexShaderSource, NULL);
    // GPU can't understand source code so we need to compile it and pass it to GPU
    glCompileShader(vertexShader);

    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glDeleteShader(vertexShader); // frees the VRAM of these objects
    glDeleteShader(fragmentShader);

    // --- End of Shader Handeling ---

    // Optimizations
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);

    // --- Creating and Passing Memory Buffers ---

    // vertex array object (how to use and interpret VBO), vertex buffer object (actual data points)
    glGenVertexArrays(1, &VAO); // gen VAO before VBO
    glBindVertexArray(VAO);

    glGenBuffers(1, &geometryVBO);
    glBindBuffer(GL_ARRAY_BUFFER, geometryVBO); // binds what we do to VBO to the native gl array buffer of the same type
    // type of object, size of data array in bytes, the actual data, what we want to do with it GL_(
    // static(mod one and used many times),dynamic(modified a lot),stream(mod one and used a few times))_(draw,read,copy)
    glBufferData(GL_ARRAY_BUFFER, sphereVertices.size() * sizeof(GLfloat), sphereVertices.data(), GL_STATIC_DRAW);

    // pos of vertext attribute, size of data array, data type, only matters if coords are ints, sprite of verticies (amount of data between each vertex), offset to where data begins
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0); // pos of vertext attribute// pos of vertext attribute, size of data array, data type, only matters if coords are ints, sprite of verticies (amount of data between each vertex), offset to where data begins

    glGenBuffers(1, &instanceVBO);
    glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);
    glBufferData(GL_ARRAY_BUFFER, 3 * sizeof(glm::mat4), nullptr, GL_DYNAMIC_DRAW);
    // VBO can't contain mat4s so need to teach it to read 4 vec4s as a mat4
    std::size_t vec4Size = sizeof(glm::vec4); 
    for (unsigned int i = 0; i < 4; i++) {
        glEnableVertexAttribArray(1 + i);
        // location, size, type, normalized, stride, offset
        glVertexAttribPointer(1 + i, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4), (void*)(i * vec4Size));
    
        // The critical instancing function: tells the GPU to only advance 
        // this attribute once per instance, rather than once per vertex.
        glVertexAttribDivisor(1 + i, 1); 
    }

    // configure Color VBO
    glGenBuffers(1, &colorVBO);
    glBindBuffer(GL_ARRAY_BUFFER, colorVBO);
    glBufferData(GL_ARRAY_BUFFER, 3 * sizeof(glm::vec3), nullptr, GL_DYNAMIC_DRAW);
    
    // location, size, type, normalized, stride, offset
    glVertexAttribPointer(5, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);
    glEnableVertexAttribArray(5);
    glVertexAttribDivisor(5, 1); // Step once per particle instance

    // configure EBO
    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sphereIndices.size() * sizeof(GLuint), sphereIndices.data(), GL_STATIC_DRAW);

    // --- End of Creating and Passing Memory Buffers ---
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // --- prepare a back buffer frame ---
    //           R, B, G, transparency (1-0 range)
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    // clean the back buffer and apply the new colour
    glClear(GL_COLOR_BUFFER_BIT);

    // swap the frame (buffer) into active (front)
    glfwSwapBuffers(window);
    // --- end of preparing a back buffer frame ---

    // --- setup camera uniforms ---
    glUseProgram(shaderProgram); 

    // Query the GPU for the integer IDs of the uniform variables
    // Query the GPU for the integer IDs of the uniform variables
    modelLoc = glGetUniformLocation(shaderProgram, "model");
    viewLoc = glGetUniformLocation(shaderProgram, "view");
    projLoc = glGetUniformLocation(shaderProgram, "projection");
    wireframeColorLoc = glGetUniformLocation(shaderProgram, "wireframeColor");
    isWireframeLoc = glGetUniformLocation(shaderProgram, "isWireframe");
    return 1;
}

void drawInstances(Particle objects[3]) {
    // --- Pass Data to GPU ---
    // Gather matrices into a strict, contiguous memory block, arrays are of this form
    glm::mat4 modelMatrices[3];
    glm::vec3 particleColors[3];
    for (int i = 0; i < 3; i++) {
        modelMatrices[i] = objects[i].spacialMat;
        particleColors[i] = objects[i].color;
    }

    // --- create next frame in the back buffer ---
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glUseProgram(shaderProgram);
    glBindVertexArray(VAO);

    // Stream Data to VRAM
    glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);
    // glBufferSubData replaces existing memory. 
    //              (Target, Byte Offset, Total Byte Size, Pointer to start of data in memory block)
    glBufferSubData(GL_ARRAY_BUFFER, 0, 3 * sizeof(glm::mat4), &modelMatrices[0]);

    glBindBuffer(GL_ARRAY_BUFFER, colorVBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, 3 * sizeof(glm::vec3), &particleColors[0]);

    glBindBuffer(GL_ARRAY_BUFFER, 0); // Unbind to protect state

    // --- Draw the Solid Cubes ---
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glUniform1i(isWireframeLoc, 0); // toggle solid fill (use instance colors)
    // type of primitive, how any indicies we want to draw, number of verticies from start we want to draw
    // glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

    int numSphereIndices = sphereIndices.size();
    glDrawElementsInstanced(GL_TRIANGLES, numSphereIndices, GL_UNSIGNED_INT, 0, 3);

    // --- Draw the Wireframe Edges ---
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    // Set color to Black (RGBA)
    glUniform1i(isWireframeLoc, 1); // Toggle wireframe mode
    glUniform4f(wireframeColorLoc, 0.0f, 0.0f, 0.0f, 1.0f); 
    
    // Apply depth bias to prevent Z-fighting
    glEnable(GL_POLYGON_OFFSET_LINE);
    glPolygonOffset(-1.0f, -1.0f); 
    
    glDrawElementsInstanced(GL_TRIANGLES, numSphereIndices, GL_UNSIGNED_INT, 0, 3);
    
    // Disable bias to prevent it from affecting the next frame's solid draw
    glDisable(GL_POLYGON_OFFSET_LINE);

    // --- swap buffer ---
    glfwSwapBuffers(window);
}

void moveCameraGL(glm::mat4 viewMat, glm::mat4 projectionMat) {
    glUseProgram(shaderProgram);
    // push to gpu
    // 4fv means 4x4, float, and vector (array pointer)
    //                (Uniform ID, Matrix Count, Transpose?, Pointer to raw float data)
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(viewMat));
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projectionMat));
}

void terminateOpenGL() {
    // end of script to safely terminate
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &geometryVBO);
    glDeleteBuffers(1, &instanceVBO);
    glDeleteBuffers(1, &EBO);
    glDeleteProgram(shaderProgram);

    glfwDestroyWindow(window);
    glfwTerminate();
}

#endif