#pragma once

#include "camera.hpp"

struct Texture
{
    GLuint id = 0;
    int width = 0, height = 0;

    Texture() = default;
    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    ~Texture() { glDeleteTextures(1, &id); }
};

inline void createTexture(Texture& texture, const Image& image)
{
    texture.width = image.width;
    texture.height = image.height;

     // GPU 텍스처 객체 생성
    glCreateTextures(GL_TEXTURE_2D, 1, &texture.id);

    // 이미지 저장 공간 할당
    glTextureStorage2D(
        texture.id,
        1,
        GL_RGB8,
        texture.width,
        texture.height
    );

    // RGB 데이터 정렬
    GLint previousAlignment = 4;
    glGetIntegerv(GL_UNPACK_ALIGNMENT, &previousAlignment);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    // 이미지 데이터 GPU 업로드
    glTextureSubImage2D(
        texture.id,
        0, 0, 0,
        texture.width,
        texture.height,
        GL_RGB,
        GL_UNSIGNED_BYTE,
        image.rgb.data()
    );

    // 정렬 설정 복구
    glPixelStorei(GL_UNPACK_ALIGNMENT, previousAlignment);

    // 기본 필터 설정
    glTextureParameteri(
        texture.id,
        GL_TEXTURE_MIN_FILTER,
        GL_NEAREST
    );
}

inline void textureSettings(const Texture& texture, bool linear, bool repeat)
{
    if (!texture.id) return;

    // 텍스처 필터 설정
    GLint filter = linear ? GL_LINEAR : GL_NEAREST;

    glTextureParameteri(
        texture.id,
        GL_TEXTURE_MIN_FILTER,
        filter
    );

    glTextureParameteri(
        texture.id,
        GL_TEXTURE_MAG_FILTER,
        filter
    );

    // 텍스처 반복 설정
    GLint wrap = repeat ? GL_REPEAT : GL_CLAMP_TO_EDGE;

    glTextureParameteri(
        texture.id,
        GL_TEXTURE_WRAP_S,
        wrap
    );

    glTextureParameteri(
        texture.id,
        GL_TEXTURE_WRAP_T,
        wrap
    );

}

inline void createTexturedQuad(Mesh& mesh)
{

    // 정점 4개 생성 (위치, 색상, UV 좌표)
    std::vector<Vertex> vertices =
    {
        // x,    y,    r, g, b,   u, v
        {-0.5f, -0.5f, 1, 1, 1,  0, 1}, // 왼쪽 아래
        { 0.5f, -0.5f, 1, 1, 1,  1, 1}, // 오른쪽 아래
        { 0.5f,  0.5f, 1, 1, 1,  1, 0}, // 오른쪽 위
        {-0.5f,  0.5f, 1, 1, 1,  0, 0}  // 왼쪽 위
    };

    // 삼각형 2개를 구성하는 인덱스 6개
    std::vector<unsigned> indices =
    {
        0, 1, 2,
        2, 3, 0
    };

    // A1에서 구현한 Mesh 생성 함수 사용
    createMesh(mesh, vertices, indices);

    if (!mesh.vao) return;

    // UV attribute 연결 (location = 2)
    glVertexArrayAttribFormat(
        mesh.vao,
        2,
        2,
        GL_FLOAT,
        GL_FALSE,
        offsetof(Vertex, u)
    );

    // UV attribute를 VBO binding 0에 연결
    glVertexArrayAttribBinding(
        mesh.vao,
        2,
        0
    );

    // UV attribute 활성화
    glEnableVertexArrayAttrib(
        mesh.vao,
        2
    );

}



struct UvRect
{
    Vec2 offset{0, 0};
    Vec2 scale{1, 1};
};

// Provided: keep LINEAR sampling inside a single atlas tile.
inline UvRect insetTile(UvRect uv, int width, int height)
{
    uv.offset.x += .5f / width;
    uv.offset.y += .5f / height;
    uv.scale.x -= 1.0f / width;
    uv.scale.y -= 1.0f / height;
    return uv;
}

inline UvRect atlasRect(int tile, int columns, int rows, int width, int height)
{
    // 타일 번호를 행과 열로 변환
    int column = tile % columns;
    int row = tile / columns;

    // 타일 하나의 UV 크기 계산
    UvRect uv;

    uv.offset.x = static_cast<float>(column) / columns;
    uv.offset.y = static_cast<float>(row) / rows;

    uv.scale.x = 1.0f / columns;
    uv.scale.y = 1.0f / rows;

    // LINEAR 필터링 시 타일 경계가 섞이지 않도록 보정
    return insetTile(uv, width, height);
}

struct Sprite
{
    Object object;
    const Texture* texture = nullptr;
    int tile = 0;
};

inline void drawSprite(const Sprite& sprite, GLuint program, UvRect uv)
{
    if (!sprite.texture || !sprite.texture->id) return;

        // 텍스처를 texture unit 0에 연결
    glBindTextureUnit(0, sprite.texture->id);

    // sampler uniform 위치 찾기
    GLint samplerLocation =
        glGetUniformLocation(program, "uTexture");

    // sampler에 texture unit 0 전달
    glProgramUniform1i(
        program,
        samplerLocation,
        0
    );

    // 텍스처 사용 모드 활성화
    GLint texturedLocation =
        glGetUniformLocation(program, "uTextured");

    glProgramUniform1i(
        program,
        texturedLocation,
        GL_TRUE
    );

    // UV offset 전달
    GLint uvOffsetLocation =
        glGetUniformLocation(program, "uUvOffset");

    glProgramUniform2f(
        program,
        uvOffsetLocation,
        uv.offset.x,
        uv.offset.y
    );

    // UV scale 전달
    GLint uvScaleLocation =
        glGetUniformLocation(program, "uUvScale");

    glProgramUniform2f(
        program,
        uvScaleLocation,
        uv.scale.x,
        uv.scale.y
    );

    drawObject(sprite.object, program);
};