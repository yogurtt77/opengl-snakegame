#version 330 core

out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord;
in vec3 Tangent;
in vec3 Bitangent;
in mat3 TBN;
in vec4 FragPosLightSpace;

// Текстуры
uniform sampler2D diffuseTexture;
uniform sampler2D normalTexture;
uniform sampler2D specularTexture;
uniform sampler2D shadowMap;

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
uniform bool useShadows;

float calculateShadow(vec4 fragPosLightSpace, vec3 normal, vec3 lightDir)
{
    // Преобразуем в NDC координаты
    vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
    
    // Преобразуем в диапазон [0,1]
    projCoords = projCoords * 0.5 + 0.5;
    
    // Получаем ближайшую глубину из карты теней
    float closestDepth = texture(shadowMap, projCoords.xy).r;
    
    // Текущая глубина
    float currentDepth = projCoords.z;
    
    // Проверяем в тени или нет (с bias для избежания shadow acne)
    float bias = max(0.005 * (1.0 - dot(normal, lightDir)), 0.001);
    
    // PCF для мягких теней
    float shadow = 0.0;
    vec2 texelSize = 1.0 / textureSize(shadowMap, 0);
    for(int x = -1; x <= 1; ++x)
    {
        for(int y = -1; y <= 1; ++y)
        {
            float pcfDepth = texture(shadowMap, projCoords.xy + vec2(x, y) * texelSize).r;
            shadow += currentDepth - bias > pcfDepth ? 1.0 : 0.0;
        }
    }
    shadow /= 9.0;
    
    // Вне области тени
    if(projCoords.z > 1.0)
        shadow = 0.0;
    
    return shadow;
}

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
    
    // Вычисляем тень
    float shadow = 0.0;
    if (useShadows) {
        shadow = calculateShadow(FragPosLightSpace, norm, lightDir);
    }
    
    // Финальный цвет (тени не влияют на ambient освещение)
    vec3 result = (ambient + (1.0 - shadow) * (diffuse + specular)) * color;
    FragColor = vec4(result, 1.0);
}
