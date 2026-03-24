# 3-Body Problem Simulation

A C++ based numerical solver and interactive 3D visualizer for the N-body problem. This engine is custom-built from the ground up using modern OpenGL to simulate and render orbital mechanics in real-time. It is currently configured to demonstrate the highly sensitive, stable "Figure-8" orbital solution.

## Core Features
* **Decoupled Physics Engine:** Implements a fixed-timestep accumulator for the ODE integration step, completely separating the mathematical simulation from the variable framerate of the render loop to prevent truncation errors and energy drift.
* **Hardware-Optimized Rendering:** Utilizes OpenGL Instanced Rendering (`glDrawElementsInstanced`) and dynamic memory streaming (`glBufferSubData`) to push spatial matrices and color vectors to the GPU efficiently, completely avoiding CPU draw-call bottlenecks.
* **Algorithmic Geometry:** Replaces static meshes with algorithmically generated parametric UV spheres for dynamic resolution scaling.
* **Interactive Arcball Camera:** Features a spherical-coordinate camera system driven by hardware interrupt callbacks (GLFW), allowing for real-time 3D orbiting, panning, and zooming without gimbal lock.

## Dependencies
To build and run this project, you will need the following C++ libraries:
* **OpenGL** (via GLAD) - Hardware graphics API
* **GLFW3** - Windowing and hardware input handling
* **GLM** - OpenGL Mathematics library for linear algebra and affine transformations

## Controls
* **Left Click + Drag:** Orbit the camera around the focal point.
* **Scroll Wheel:** Zoom in and out.

## Project Structure
* `main.cpp`: The core execution loop, input callback registration, and physics integration.
* `config.h`: Global constants, normalized masses, and initial state vectors (Position/Velocity) for the ODE solver.
* `openGL.h`: Shader compilation, VAO/VBO memory mapping, and the GPU data-streaming pipeline.
* `objects.h`: Object state structs bridging physics properties with affine transformation matrices.
* `shapes.h`: Parametric mathematical generation of 3D topologies (Cubes, Spheres).
* `camera.h`: Interactive 3D viewing frustum and mouse-delta processing.
