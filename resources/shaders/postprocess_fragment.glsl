#version 330 core

out vec4 FragColor;

in vec2 TexCoord;

uniform sampler2D screenTexture;
uniform float time;

void main()
{
    vec3 color = texture(screenTexture, TexCoord).rgb;
    
    // Простая постобработка - добавление виньетки и цветовой коррекции
    vec2 center = vec2(0.5, 0.5);
    float dist = distance(TexCoord, center);
    float vignette = 1.0 - smoothstep(0.3, 0.8, dist);
    
    // Небольшое изменение яркости со временем
    float brightness = 0.8 + 0.2 * sin(time * 2.0);
    
    color *= vignette * brightness;
    
    // Тоновая коррекция
    color = pow(color, vec3(1.2));
    
    FragColor = vec4(color, 1.0);
}
