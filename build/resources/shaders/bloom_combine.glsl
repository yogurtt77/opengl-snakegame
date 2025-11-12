#version 330 core

out vec4 FragColor;

in vec2 TexCoord;

uniform sampler2D sceneTexture;
uniform sampler2D bloomTexture;
uniform float bloomIntensity;
uniform float exposure;
uniform float time;

void main()
{
    vec3 scene = texture(sceneTexture, TexCoord).rgb;
    vec3 bloom = texture(bloomTexture, TexCoord).rgb;
    
    // Комбинируем scene и bloom
    vec3 result = scene + bloom * bloomIntensity;
    
    // Tone mapping (HDR -> LDR)
    result = vec3(1.0) - exp(-result * exposure);
    
    // Gamma correction
    result = pow(result, vec3(1.0 / 2.2));
    
    // Виньетка
    vec2 center = vec2(0.5, 0.5);
    float dist = distance(TexCoord, center);
    float vignette = 1.0 - smoothstep(0.3, 0.8, dist);
    result *= vignette;
    
    FragColor = vec4(result, 1.0);
}

