#version 330 core

out vec4 FragColor;

in vec4 ParticleColor;

void main()
{
    // Создаем круглую форму частицы
    vec2 coord = gl_PointCoord - vec2(0.5);
    float dist = length(coord);
    
    if (dist > 0.5) {
        discard;
    }
    
    // Мягкие края
    float alpha = 1.0 - smoothstep(0.3, 0.5, dist);
    FragColor = vec4(ParticleColor.rgb, ParticleColor.a * alpha);
}

