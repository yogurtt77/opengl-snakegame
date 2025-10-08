#pragma once

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>
#include <memory>

#include "Shader.h"
#include "Camera.h"
#include "Worm.h"
#include "3DObject.h"
#include "Texture.h"

class Game {
public:
    static const int SCR_WIDTH = 1200;
    static const int SCR_HEIGHT = 800;
    static Game* instance;
    
    GLFWwindow* window;
    Camera camera;
    
    // Шейдеры
    Shader* mainShader;
    Shader* postprocessShader;
    
    // Игровые объекты
    Worm* worm;
    std::vector<Object3D*> food;
    std::vector<Object3D*> obstacles;
    
    // FBO для постобработки
    unsigned int framebuffer, colorBuffer, rbo;
    unsigned int quadVAO, quadVBO;
    
    // Текстуры
    Texture* defaultDiffuse;
    Texture* defaultNormal;
    Texture* defaultSpecular;
    
    // Игровые параметры
    float lastTime;
    float deltaTime;
    bool gameRunning;
    int score;
    
    // Управление
    bool keys[1024];
    bool firstMouse;
    float lastX, lastY;
    
    Game();
    ~Game();
    
    bool init();
    void run();
    void cleanup();
    
private:
    void processInput();
    void update();
    void render();
    void renderScene();
    void renderPostprocess();
    void setupFramebuffer();
    void setupQuad();
    void spawnFood();
    void checkCollisions();
    void resetGame();
    void createDefaultTextures();
    
    // Callbacks
    static void framebuffer_size_callback(GLFWwindow* window, int width, int height);
    static void mouse_callback(GLFWwindow* window, double xpos, double ypos);
    static void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
    static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mode);
};
