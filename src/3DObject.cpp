#include "3DObject.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

Object3D::Object3D() 
    : position(0.0f), rotation(0.0f), scale(1.0f), color(1.0f),
      mesh(nullptr), diffuseTexture(nullptr), normalTexture(nullptr), specularTexture(nullptr),
      useNormalMap(false), useSpecularMap(false), shininess(32.0f) {
}

Object3D::~Object3D() {
    // Не удаляем mesh и текстуры, так как они могут использоваться другими объектами
}

void Object3D::setMesh(Mesh* mesh) {
    this->mesh = mesh;
}

void Object3D::setTextures(Texture* diffuse, Texture* normal, Texture* specular) {
    this->diffuseTexture = diffuse;
    this->normalTexture = normal;
    this->specularTexture = specular;
    this->useNormalMap = (normal != nullptr);
    this->useSpecularMap = (specular != nullptr);
}

void Object3D::render(Shader* shader) {
    if (!mesh) return;
    
    // Устанавливаем матрицу модели
    shader->setMat4("model", getModelMatrix());
    shader->setVec3("materialColor", color);
    shader->setFloat("shininess", shininess);
    shader->setBool("useNormalMap", useNormalMap);
    shader->setBool("useSpecularMap", useSpecularMap);
    
    // Привязываем текстуры
    if (diffuseTexture) {
        diffuseTexture->bind(0);
        shader->setInt("diffuseTexture", 0);
    }
    
    if (normalTexture && useNormalMap) {
        normalTexture->bind(1);
        shader->setInt("normalTexture", 1);
    }
    
    if (specularTexture && useSpecularMap) {
        specularTexture->bind(2);
        shader->setInt("specularTexture", 2);
    }
    
    // Рендерим меш
    mesh->Draw();
}

glm::mat4 Object3D::getModelMatrix() {
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, position);
    model = glm::rotate(model, glm::radians(rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
    model = glm::rotate(model, glm::radians(rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::rotate(model, glm::radians(rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
    model = glm::scale(model, scale);
    return model;
}

Mesh* Object3D::createCube() {
    std::vector<Vertex> vertices = {
        // Передняя грань
        {{-0.5f, -0.5f,  0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}},
        {{ 0.5f, -0.5f,  0.5f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}},
        {{ 0.5f,  0.5f,  0.5f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}},
        {{-0.5f,  0.5f,  0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}},
        
        // Задняя грань
        {{-0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}},
        {{ 0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}},
        {{ 0.5f,  0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}},
        {{-0.5f,  0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 1.0f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}},
        
        // Левая грань
        {{-0.5f,  0.5f,  0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f, 0.0f}},
        {{-0.5f,  0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f, 0.0f}},
        {{-0.5f, -0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f, 0.0f}},
        {{-0.5f, -0.5f,  0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f, 0.0f}},
        
        // Правая грань
        {{ 0.5f,  0.5f,  0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f, 0.0f}},
        {{ 0.5f, -0.5f,  0.5f}, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f, 0.0f}},
        {{ 0.5f, -0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f, 0.0f}},
        {{ 0.5f,  0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f, 0.0f}},
        
        // Верхняя грань
        {{-0.5f,  0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}},
        {{ 0.5f,  0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}},
        {{ 0.5f,  0.5f,  0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}},
        {{-0.5f,  0.5f,  0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}},
        
        // Нижняя грань
        {{-0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 1.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, -1.0f}},
        {{-0.5f, -0.5f,  0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 1.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, -1.0f}},
        {{ 0.5f, -0.5f,  0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, -1.0f}},
        {{ 0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, -1.0f}}
    };
    
    std::vector<unsigned int> indices = {
        0, 1, 2, 2, 3, 0,       // Передняя грань
        4, 5, 6, 6, 7, 4,       // Задняя грань
        8, 9, 10, 10, 11, 8,    // Левая грань
        12, 13, 14, 14, 15, 12, // Правая грань
        16, 17, 18, 18, 19, 16, // Верхняя грань
        20, 21, 22, 22, 23, 20  // Нижняя грань
    };
    
    return new Mesh(vertices, indices);
}

Mesh* Object3D::createSphere(int segments) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    
    for (int i = 0; i <= segments; ++i) {
        float lat = glm::pi<float>() * (-0.5f + (float)i / segments);
        float y = std::sin(lat);
        float xy = std::cos(lat);
        
        for (int j = 0; j <= segments; ++j) {
            float lng = 2.0f * glm::pi<float>() * (float)j / segments;
            float x = xy * std::cos(lng);
            float z = xy * std::sin(lng);
            
            Vertex vertex;
            vertex.Position = glm::vec3(x, y, z);
            vertex.Normal = glm::normalize(vertex.Position);
            vertex.TexCoords = glm::vec2((float)j / segments, (float)i / segments);
            
            // Вычисляем тангент и битангент
            glm::vec3 tangent = glm::normalize(glm::vec3(-std::sin(lng), 0.0f, std::cos(lng)));
            glm::vec3 bitangent = glm::cross(vertex.Normal, tangent);
            
            vertex.Tangent = tangent;
            vertex.Bitangent = bitangent;
            
            vertices.push_back(vertex);
        }
    }
    
    for (int i = 0; i < segments; ++i) {
        for (int j = 0; j < segments; ++j) {
            int first = i * (segments + 1) + j;
            int second = first + segments + 1;
            
            indices.push_back(first);
            indices.push_back(second);
            indices.push_back(first + 1);
            
            indices.push_back(second);
            indices.push_back(second + 1);
            indices.push_back(first + 1);
        }
    }
    
    return new Mesh(vertices, indices);
}

Mesh* Object3D::createCylinder(int segments) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    
    // Центральные точки верхней и нижней граней
    Vertex topCenter;
    topCenter.Position = glm::vec3(0.0f, 0.5f, 0.0f);
    topCenter.Normal = glm::vec3(0.0f, 1.0f, 0.0f);
    topCenter.TexCoords = glm::vec2(0.5f, 0.5f);
    topCenter.Tangent = glm::vec3(1.0f, 0.0f, 0.0f);
    topCenter.Bitangent = glm::vec3(0.0f, 0.0f, 1.0f);
    vertices.push_back(topCenter);
    
    Vertex bottomCenter;
    bottomCenter.Position = glm::vec3(0.0f, -0.5f, 0.0f);
    bottomCenter.Normal = glm::vec3(0.0f, -1.0f, 0.0f);
    bottomCenter.TexCoords = glm::vec2(0.5f, 0.5f);
    bottomCenter.Tangent = glm::vec3(1.0f, 0.0f, 0.0f);
    bottomCenter.Bitangent = glm::vec3(0.0f, 0.0f, -1.0f);
    vertices.push_back(bottomCenter);
    
    // Боковые вершины
    for (int i = 0; i <= segments; ++i) {
        float angle = 2.0f * glm::pi<float>() * i / segments;
        float x = std::cos(angle);
        float z = std::sin(angle);
        
        // Верхняя вершина
        Vertex topVertex;
        topVertex.Position = glm::vec3(x, 0.5f, z);
        topVertex.Normal = glm::vec3(x, 0.0f, z);
        topVertex.TexCoords = glm::vec2((float)i / segments, 1.0f);
        topVertex.Tangent = glm::vec3(-std::sin(angle), 0.0f, std::cos(angle));
        topVertex.Bitangent = glm::vec3(0.0f, 1.0f, 0.0f);
        vertices.push_back(topVertex);
        
        // Нижняя вершина
        Vertex bottomVertex;
        bottomVertex.Position = glm::vec3(x, -0.5f, z);
        bottomVertex.Normal = glm::vec3(x, 0.0f, z);
        bottomVertex.TexCoords = glm::vec2((float)i / segments, 0.0f);
        bottomVertex.Tangent = glm::vec3(-std::sin(angle), 0.0f, std::cos(angle));
        bottomVertex.Bitangent = glm::vec3(0.0f, -1.0f, 0.0f);
        vertices.push_back(bottomVertex);
    }
    
    // Индексы для боковых граней
    for (int i = 0; i < segments; ++i) {
        int top1 = 2 + i * 2;
        int top2 = 2 + (i + 1) * 2;
        int bottom1 = 3 + i * 2;
        int bottom2 = 3 + (i + 1) * 2;
        
        // Боковые треугольники
        indices.push_back(top1);
        indices.push_back(bottom1);
        indices.push_back(top2);
        
        indices.push_back(top2);
        indices.push_back(bottom1);
        indices.push_back(bottom2);
    }
    
    // Индексы для верхней и нижней граней
    for (int i = 0; i < segments; ++i) {
        int top1 = 2 + i * 2;
        int top2 = 2 + (i + 1) * 2;
        int bottom1 = 3 + i * 2;
        int bottom2 = 3 + (i + 1) * 2;
        
        // Верхняя грань
        indices.push_back(0);
        indices.push_back(top2);
        indices.push_back(top1);
        
        // Нижняя грань
        indices.push_back(1);
        indices.push_back(bottom1);
        indices.push_back(bottom2);
    }
    
    return new Mesh(vertices, indices);
}
