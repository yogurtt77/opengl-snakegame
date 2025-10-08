#include "Worm.h"
#include <algorithm>
#include <cmath>

Worm::Worm() 
    : direction(0.0f, 0.0f, 0.0f), speed(2.0f), segmentSize(0.3f), maxSegments(10) {
    // Создаем начальные сегменты червяка в центре поля
    for (int i = 0; i < 3; ++i) {
        WormSegment segment;
        segment.position = glm::vec3(0.0f, 0.0f, i * segmentSize);
        segment.direction = glm::vec3(0.0f, 0.0f, 0.0f);
        segment.size = segmentSize;
        segments.push_back(segment);
    }
    
    createWormObjects();
}

Worm::~Worm() {
    delete headObject;
    delete bodyObject;
}

void Worm::update(float deltaTime) {
    if (segments.empty()) return;
    
    // Обновляем позицию головы только если есть направление
    if (glm::length(direction) > 0.1f) {
        segments[0].position += direction * speed * deltaTime;
        segments[0].direction = direction;
        
        // Обновляем остальные сегменты
        updateSegments();
    }
}

void Worm::move(glm::vec3 newDirection) {
    // Если направление нулевое, останавливаем червяка
    if (glm::length(newDirection) < 0.1f) {
        direction = glm::vec3(0.0f);
        return;
    }
    
    // Нормализуем направление
    newDirection = glm::normalize(newDirection);
    
    // Если это первое движение (direction = 0), принимаем любое направление
    if (glm::length(direction) < 0.1f) {
        direction = newDirection;
        return;
    }
    
    // Не позволяем червяку двигаться назад (угол больше 90 градусов)
    if (glm::dot(newDirection, direction) < 0.0f) {
        return;
    }
    
    // Не позволяем резкие повороты (угол больше 45 градусов)
    if (glm::dot(newDirection, direction) < 0.7f) {
        return;
    }
    
    direction = newDirection;
}

void Worm::grow() {
    if (segments.size() >= static_cast<size_t>(maxSegments)) return;
    
    WormSegment newSegment;
    if (segments.size() > 0) {
        newSegment.position = segments.back().position - segments.back().direction * segmentSize;
        newSegment.direction = segments.back().direction;
    } else {
        newSegment.position = glm::vec3(0.0f, 0.0f, 0.0f);
        newSegment.direction = direction;
    }
    newSegment.size = segmentSize;
    segments.push_back(newSegment);
}

void Worm::render(Shader* shader) {
    if (!headObject || !bodyObject) return;
    
    // Рендерим голову
    if (!segments.empty()) {
        headObject->position = segments[0].position;
        headObject->rotation.y = glm::degrees(std::atan2(direction.z, direction.x));
        headObject->scale = glm::vec3(segmentSize * 1.2f);
        headObject->render(shader);
    }
    
    // Рендерим тело
    for (size_t i = 1; i < segments.size(); ++i) {
        bodyObject->position = segments[i].position;
        bodyObject->rotation.y = glm::degrees(std::atan2(segments[i].direction.z, segments[i].direction.x));
        bodyObject->scale = glm::vec3(segmentSize);
        bodyObject->render(shader);
    }
}

bool Worm::checkCollision(const glm::vec3& position, float radius) {
    for (const auto& segment : segments) {
        float distance = glm::length(segment.position - position);
        if (distance < (segment.size + radius)) {
            return true;
        }
    }
    return false;
}

glm::vec3 Worm::getHeadPosition() {
    if (segments.empty()) {
        return glm::vec3(0.0f);
    }
    return segments[0].position;
}

void Worm::updateSegments() {
    for (size_t i = 1; i < segments.size(); ++i) {
        glm::vec3 targetPosition = segments[i - 1].position;
        glm::vec3 currentPosition = segments[i].position;
        
        // Вычисляем направление к предыдущему сегменту
        glm::vec3 directionToTarget = targetPosition - currentPosition;
        float distance = glm::length(directionToTarget);
        
        if (distance > segmentSize * 1.5f) {
            // Если расстояние слишком большое, перемещаем сегмент ближе
            directionToTarget = glm::normalize(directionToTarget);
            segments[i].position = targetPosition - directionToTarget * segmentSize;
            segments[i].direction = directionToTarget;
        }
    }
}

void Worm::createWormObjects() {
    headObject = new Object3D();
    headObject->setMesh(Object3D::createSphere(16));
    headObject->color = glm::vec3(0.8f, 0.2f, 0.2f); // Красный цвет для головы
    
    bodyObject = new Object3D();
    bodyObject->setMesh(Object3D::createCylinder(8));
    bodyObject->color = glm::vec3(0.2f, 0.8f, 0.2f); // Зеленый цвет для тела
}
