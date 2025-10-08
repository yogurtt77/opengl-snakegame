#version 330 core

out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord;
in vec3 Tangent;
in vec3 Bitangent;
in mat3 TBN;

// Текстуры
uniform sampler2D diffuseTexture;
uniform sampler2D normalTexture;
uniform sampler2D specularTexture;

// Материал
uniform vec3 materialColor;
uniform float shininess;

// Освещение
uniform vec3 lightPos;
uniform vec3 lightColor;
uniform vec3 viewPos;

// Настройки
uniform bool useNormalMap;
uniform bool useSpecularMap;

void main()
{
    // Базовый цвет из диффузной текстуры
    vec3 color = texture(diffuseTexture, TexCoord).rgb * materialColor;
    
    // Нормали
    vec3 norm;
    if (useNormalMap) {
        // Получаем нормаль из нормальной карты
        vec3 normalMap = texture(normalTexture, TexCoord).rgb * 2.0 - 1.0;
        norm = normalize(TBN * normalMap);
    } else {
        norm = normalize(Normal);
    }
    
    // Направление света
    vec3 lightDir = normalize(lightPos - FragPos);
    
    // Диффузное освещение
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * lightColor;
    
    // Спекулярное освещение
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
    
    vec3 specular;
    if (useSpecularMap) {
        specular = spec * lightColor * texture(specularTexture, TexCoord).rgb;
    } else {
        specular = spec * lightColor * 0.5;
    }
    
    // Атмосферное освещение
    vec3 ambient = 0.1 * lightColor;
    
    // Финальный цвет
    vec3 result = (ambient + diffuse + specular) * color;
    FragColor = vec4(result, 1.0);
}
