#pragma once

#include <vector>
#include <glm/glm.hpp>
#include "3DObject.h"

struct WormSegment {
    glm::vec3 position;
    glm::vec3 direction;
    float size;
};

class Worm {
public:
    std::vector<WormSegment> segments;
    glm::vec3 direction;
    float speed;
    float segmentSize;
    int maxSegments;
    
    Object3D* headObject;
    Object3D* bodyObject;
    
    Worm();
    ~Worm();
    
    void update(float deltaTime);
    void move(glm::vec3 newDirection);
    void grow();
    void render(Shader* shader);
    
    bool checkCollision(const glm::vec3& position, float radius);
    glm::vec3 getHeadPosition();
    
private:
    void updateSegments();
    void createWormObjects();
};
