

#pragma once

#include "mesh.hpp"

#include <algorithm>
#include <cmath>

// CPU scene data. Mesh is shared; each Object owns only its transform state.
struct Object
{
    const Mesh* mesh = nullptr;
    Vec2 position{};
    float angle = 0; // radians
    Vec2 size{ 1, 1 };
};

inline Mat3 translation(float x, float y)
{
    // A2.1a: Translation matrix
    return Mat3{
        1, 0, x,
        0, 1, y,
        0, 0, 1
    };
}

inline Mat3 rotation(float radians)
{
    // A2.1b: Counterclockwise rotation matrix
    float c = std::cos(radians);
    float s = std::sin(radians);

    return Mat3{
         c, -s, 0,
         s,  c, 0,
         0,  0, 1
    };
}

inline Mat3 scaling(float x, float y)
{
    // A2.1c: Scaling matrix
    return Mat3{
        x, 0, 0,
        0, y, 0,
        0, 0, 1
    };
}

inline Mat3 modelMatrix(const Object& o, bool useSRT = false)
{
    // A2.2: TRS normally, SRT when useSRT is true

    Mat3 T = translation(o.position.x, o.position.y);
    Mat3 R = rotation(o.angle);
    Mat3 S = scaling(o.size.x, o.size.y);

    if (useSRT)
        return S * R * T;

    return T * R * S;
}

inline std::vector<Object> makeObjects(const Mesh& mesh)
{
    // A2.3: Three objects sharing the same mesh

    return {
        {&mesh, {-0.5f,  0.0f}, 0.0f, {0.5f, 0.5f}},
        {&mesh, { 0.5f,  0.0f}, 0.5f, {0.7f, 0.7f}},
        {&mesh, { 0.0f, -0.5f}, 1.0f, {0.3f, 0.3f}}
    };
}

inline void updateObject(Object& o, const App& app)
{
    // A2.4: Keyboard controls

    const float moveSpeed = 1.0f;
    const float rotateSpeed = 2.0f;
    const float scaleSpeed = 1.0f;

    // Translation: WASD
    if (app.down(GLFW_KEY_W))
        o.position.y += moveSpeed * app.dt;

    if (app.down(GLFW_KEY_S))
        o.position.y -= moveSpeed * app.dt;

    if (app.down(GLFW_KEY_A))
        o.position.x -= moveSpeed * app.dt;

    if (app.down(GLFW_KEY_D))
        o.position.x += moveSpeed * app.dt;

    // Rotation: Q / E
    if (app.down(GLFW_KEY_Q))
        o.angle += rotateSpeed * app.dt;

    if (app.down(GLFW_KEY_E))
        o.angle -= rotateSpeed * app.dt;

    // Scaling: Z / X
    if (app.down(GLFW_KEY_Z))
    {
        o.size.x += scaleSpeed * app.dt;
        o.size.y += scaleSpeed * app.dt;
    }

    if (app.down(GLFW_KEY_X))
    {
        o.size.x -= scaleSpeed * app.dt;
        o.size.y -= scaleSpeed * app.dt;
    }

    // Reset: R
    if (app.pressed(GLFW_KEY_R))
    {
        o.position = { 0, 0 };
        o.angle = 0;
        o.size = { 1, 1 };
    }
    //Clamp object size
    o.size.x = std::max(o.size.x, 0.1f);
    o.size.y = std::max(o.size.y, 0.1f);
}

inline void drawObject(const Object& o, GLuint program, bool useSRT = false)
{
    if (!o.mesh) return;

    // A2.5: Compute and upload model matrix
    Mat3 m = modelMatrix(o, useSRT);

    GLint location = glGetUniformLocation(program, "uModel");

    glProgramUniformMatrix3fv(
        program,
        location,
        1,
        GL_FALSE,
        m.m.data()
    );

    drawMesh(*o.mesh);
}