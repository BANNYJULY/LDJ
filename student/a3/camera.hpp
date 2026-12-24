#pragma once

#include "objects.hpp"
#include <algorithm>
#include <cmath>
#include <vector>

struct Camera
{
    Vec2 position{};
    float angle = 0;
    float height = 6;
};

inline Mat3 viewMatrix(const Camera& c)
{
    // Inverse camera transform:
    // First inverse translation, then inverse rotation.
    return rotation(-c.angle) *
        translation(-c.position.x, -c.position.y);
}

inline Mat3 cameraToClipSpace(const Camera& c, float aspect)
{
    // Camera visible rectangle:
    // width  = height * aspect
    // height = c.height

    float halfWidth = c.height * aspect * 0.5f;
    float halfHeight = c.height * 0.5f;

    return scaling(1.0f / halfWidth,
        1.0f / halfHeight);
}

inline void updateCamera(Camera& c, const App& app)
{
    float moveSpeed = c.height;
    float rotateSpeed = 1.5f;
    float zoomSpeed = 3.0f;

    // Pan in world axes
    if (app.down(GLFW_KEY_LEFT))
        c.position.x -= moveSpeed * app.dt;

    if (app.down(GLFW_KEY_RIGHT))
        c.position.x += moveSpeed * app.dt;

    if (app.down(GLFW_KEY_UP))
        c.position.y += moveSpeed * app.dt;

    if (app.down(GLFW_KEY_DOWN))
        c.position.y -= moveSpeed * app.dt;

    // Rotate
    if (app.down(GLFW_KEY_U))
        c.angle += rotateSpeed * app.dt;

    if (app.down(GLFW_KEY_J))
        c.angle -= rotateSpeed * app.dt;

    // Zoom in : +
    if (app.down(GLFW_KEY_EQUAL) ||
        app.down(GLFW_KEY_KP_ADD))
    {
        c.height -= zoomSpeed * app.dt;
    }

    // Zoom out : -    
    if (app.down(GLFW_KEY_MINUS) ||
        app.down(GLFW_KEY_KP_SUBTRACT))
    {
        c.height += zoomSpeed * app.dt;
    }

    // Reset
    if (app.pressed(GLFW_KEY_C))
    {
        c.position = {};
        c.angle = 0.0f;
        c.height = 6.0f;
    }

    // Clamp camera height
    c.height = std::clamp(c.height, 2.0f, 20.0f);
}

inline std::vector<Object> makeWorld(const Mesh& mesh)
{
    std::vector<Object> objects;

    const Mesh* sharedMesh = &mesh;

    // Houses inside the initial camera view
    objects.push_back({ sharedMesh, {-2.0f, 0.0f}, 0.0f, {1.0f, 1.0f} });
    objects.push_back({ sharedMesh, { 0.0f, 0.0f}, 0.0f, {1.0f, 1.0f} });
    objects.push_back({ sharedMesh, { 2.0f, 0.0f}, 0.0f, {1.0f, 1.0f} });

    objects.push_back({ sharedMesh, {-2.0f, 2.0f}, 0.0f, {1.0f, 1.0f} });
    objects.push_back({ sharedMesh, { 2.0f, 2.0f}, 0.0f, {1.0f, 1.0f} });

    // Houses outside the initial camera view
    objects.push_back({ sharedMesh, {-8.0f, 0.0f}, 0.0f, {1.0f, 1.0f} });
    objects.push_back({ sharedMesh, { 8.0f, 0.0f}, 0.0f, {1.0f, 1.0f} });

    objects.push_back({ sharedMesh, {0.0f, 8.0f}, 0.0f, {1.0f, 1.0f} });
    objects.push_back({ sharedMesh, {0.0f,-8.0f}, 0.0f, {1.0f, 1.0f} });

    return objects;
}

inline void uploadCamera(GLuint program, const Camera& c,
    int width, int height)
{
    if (width <= 0 || height <= 0)
        return;

    // Calculate aspect ratio
    float aspect = static_cast<float>(width) /
        static_cast<float>(height);

    // Calculate matrices
    Mat3 view = viewMatrix(c);
    Mat3 projection = cameraToClipSpace(c, aspect);

    // Upload uView
    GLint viewLocation =
        glGetUniformLocation(program, "uView");

    glProgramUniformMatrix3fv(
        program,
        viewLocation,
        1,
        GL_FALSE,
        view.m.data()
    );

    // Upload uCameraToClipSpace
    GLint projectionLocation =
        glGetUniformLocation(program, "uCameraToClipSpace");

    glProgramUniformMatrix3fv(
        program,
        projectionLocation,
        1,
        GL_FALSE,
        projection.m.data()
    );
}