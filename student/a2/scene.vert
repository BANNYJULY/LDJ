
#version 450 core

layout(location=0) in vec2 aPosition;
layout(location=1) in vec3 aColor;

uniform mat3 uModel;

out vec3 vColor;

void main()
{
    // A2.6: Apply model transformation
    vec3 worldPosition = uModel * vec3(aPosition, 1.0);

    gl_Position = vec4(worldPosition.xy, 0.0, 1.0);

    vColor = aColor;
}
