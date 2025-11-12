#version 330 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec4 color;
layout (location = 2) in float size;

out vec4 ParticleColor;

uniform mat4 projection;
uniform mat4 view;

void main()
{
    ParticleColor = color;
    gl_Position = projection * view * vec4(position, 1.0);
    gl_PointSize = size * 100.0 / gl_Position.w; // Размер зависит от расстояния
}

