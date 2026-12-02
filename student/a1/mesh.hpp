#pragma once
#include "course.hpp"
using namespace course;

struct Mesh
{
    GLuint vao = 0, vbo = 0, ebo = 0;
    GLsizei indexCount = 0;
    Mesh() = default;
    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;
    ~Mesh()
    {
        glDeleteVertexArrays(1, &vao);
        glDeleteBuffers(1, &vbo);
        glDeleteBuffers(1, &ebo);
    }
};

inline std::vector<Vertex> houseVertices()
{
    // TODO A1.1: build wall, roof, door, and window vertices (x,y,r,g,b).
    // 전체 바운딩 박스: X [-0.55f, 0.55f], Y [-0.65f, 0.65f] -> 중심 (0.0f, 0.0f) 정렬
    return {
        // 1. 벽 (Wall): 선명한 노란색 사각형 (인덱스 0 ~ 3)
        {-0.45f, -0.65f, 1.00f, 0.90f, 0.20f}, // 0: 좌하단
        { 0.45f, -0.65f, 1.00f, 0.90f, 0.20f}, // 1: 우하단
        { 0.45f,  0.15f, 1.00f, 0.90f, 0.20f}, // 2: 우상단
        {-0.45f,  0.15f, 1.00f, 0.90f, 0.20f}, // 3: 좌상단

        // 2. 지붕 (Roof): 붉은색 삼각형 (인덱스 4 ~ 6)
        {-0.55f,  0.15f, 0.85f, 0.25f, 0.25f}, // 4: 좌측 처마
        { 0.55f,  0.15f, 0.85f, 0.25f, 0.25f}, // 5: 우측 처마
        { 0.00f,  0.65f, 0.85f, 0.25f, 0.25f}, // 6: 지붕 꼭대기

        // 3. 문 (Door): 갈색 사각형 (인덱스 7 ~ 10)
       {-0.12f, -0.65f, 0.50f, 0.25f, 0.10f}, // 7: 좌하단
       { 0.12f, -0.65f, 0.50f, 0.25f, 0.10f}, // 8: 우하단
       { 0.12f, -0.20f, 0.50f, 0.25f, 0.10f}, // 9: 우상단
       {-0.12f, -0.20f, 0.50f, 0.25f, 0.10f}, // 10: 좌상단

       // 4. 창문 (Window): 하늘색 사각형 (인덱스 11 ~ 14)
       { 0.18f, -0.15f, 0.50f, 0.85f, 1.00f}, // 11: 좌하단
       { 0.36f, -0.15f, 0.50f, 0.85f, 1.00f}, // 12: 우하단
       { 0.36f,  0.03f, 0.50f, 0.85f, 1.00f}, // 13: 우상단
       { 0.18f,  0.03f, 0.50f, 0.85f, 1.00f}  // 14: 좌상단
    };
}

inline std::vector<unsigned> houseIndices()
{
    // TODO A1.2: add triangle indices for all four house parts.
    return {
        // 벽 (Wall)
        0, 1, 2,
        0, 2, 3,

        // 지붕 (Roof)
        4, 5, 6,

        // 문 (Door)
        7, 8, 9,
        7, 9, 10,

        // 창문 (Window)
        11, 12, 13,
        11, 13, 14
    };
}

inline void createMesh(Mesh& mesh, const std::vector<Vertex>& vertices, const std::vector<unsigned>& indices)
{
    require(mesh.vao == 0, "Create each immutable mesh only once");
    if (vertices.empty() || indices.empty())
        return;

    // TODO A1.3: glCreateBuffers + glNamedBufferStorage for VBO/EBO; byte sizes, flags=0.
    glCreateBuffers(1, &mesh.vbo);
    glNamedBufferStorage(mesh.vbo, vertices.size() * sizeof(Vertex), vertices.data(), 0);

    glCreateBuffers(1, &mesh.ebo);
    glNamedBufferStorage(mesh.ebo, indices.size() * sizeof(unsigned), indices.data(), 0);

    // TODO A1.4: create VAO, attach VBO to binding 0, attach EBO.
    glCreateVertexArrays(1, &mesh.vao);
    glVertexArrayVertexBuffer(mesh.vao, 0, mesh.vbo, 0, sizeof(Vertex));
    glVertexArrayElementBuffer(mesh.vao, mesh.ebo);

    // TODO A1.5: configure position (location 0, 2 floats) and color (location 1, 3 floats).
    glVertexArrayAttribFormat(mesh.vao, 0, 2, GL_FLOAT, GL_FALSE, offsetof(Vertex, x));
    glVertexArrayAttribBinding(mesh.vao, 0, 0);
    glEnableVertexArrayAttrib(mesh.vao, 0);

    glVertexArrayAttribFormat(mesh.vao, 1, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, r));
    glVertexArrayAttribBinding(mesh.vao, 1, 0);
    glEnableVertexArrayAttrib(mesh.vao, 1);

    mesh.indexCount = GLsizei(indices.size());
}

inline void drawMesh(const Mesh& mesh)
{
    if (!mesh.vao)
        return; // Keeps an unfinished starter runnable.

    // TODO A1.6: bind VAO and issue the indexed draw call.
    glBindVertexArray(mesh.vao);
    glDrawElements(GL_TRIANGLES, mesh.indexCount, GL_UNSIGNED_INT, nullptr);
}