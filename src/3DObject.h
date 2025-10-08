#pragma once

#include <glm/glm.hpp>
#include <vector>
#include "Mesh.h"
#include "Texture.h"
#include "Shader.h"

class Object3D {
public:
    glm::vec3 position;
    glm::vec3 rotation;
    glm::vec3 scale;
    glm::vec3 color;
    
    Mesh* mesh;
    Texture* diffuseTexture;
    Texture* normalTexture;
    Texture* specularTexture;
    
    bool useNormalMap;
    bool useSpecularMap;
    float shininess;
    
    Object3D();
    ~Object3D();
    
    void setMesh(Mesh* mesh);
    void setTextures(Texture* diffuse, Texture* normal = nullptr, Texture* specular = nullptr);
    void render(Shader* shader);
    glm::mat4 getModelMatrix();
    
    // Статические методы для создания примитивов
    static Mesh* createCube();
    static Mesh* createSphere(int segments = 32);
    static Mesh* createCylinder(int segments = 16);
};
