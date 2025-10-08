#include "Game.h"
#include <iostream>
#include <random>
#include <glm/gtc/matrix_transform.hpp>

// Статические переменные для callbacks
Game* Game::instance = nullptr;

Game::Game() 
    : window(nullptr), camera(glm::vec3(0.0f, 5.0f, 10.0f)),
      mainShader(nullptr), postprocessShader(nullptr), worm(nullptr),
      framebuffer(0), colorBuffer(0), rbo(0), quadVAO(0), quadVBO(0),
      defaultDiffuse(nullptr), defaultNormal(nullptr), defaultSpecular(nullptr),
      lastTime(0.0f), deltaTime(0.0f), gameRunning(true), score(0),
      firstMouse(true), lastX(SCR_WIDTH / 2.0f), lastY(SCR_HEIGHT / 2.0f) {
    
    // Инициализируем массив клавиш
    for (int i = 0; i < 1024; ++i) {
        keys[i] = false;
    }
    
    instance = this;
}

Game::~Game() {
    cleanup();
}

bool Game::init() {
    // Инициализация GLFW
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW!" << std::endl;
        return false;
    }
    
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
    
    // Создание окна
    window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "3D Worm Game", nullptr, nullptr);
    if (window == nullptr) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return false;
    }
    
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetKeyCallback(window, key_callback);
    
    // Захват мыши
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    
    // Инициализация GLEW
    if (glewInit() != GLEW_OK) {
        std::cerr << "Failed to initialize GLEW" << std::endl;
        return false;
    }
    
    // Настройка OpenGL
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    
    // Создание шейдеров
    try {
        mainShader = new Shader("resources/shaders/vertex.glsl", "resources/shaders/fragment.glsl");
        postprocessShader = new Shader("resources/shaders/postprocess_vertex.glsl", "resources/shaders/postprocess_fragment.glsl");
    } catch (const std::exception& e) {
        std::cerr << "Failed to create shaders: " << e.what() << std::endl;
        return false;
    } catch (...) {
        std::cerr << "Failed to create shaders: Unknown error" << std::endl;
        return false;
    }
    
    // Создание текстур по умолчанию
    createDefaultTextures();
    
    // Создание червяка
    worm = new Worm();
    
    // Настройка FBO
    setupFramebuffer();
    setupQuad();
    
    // Создание еды
    spawnFood();
    return true;
}

void Game::run() {
    // Пауза в начале игры
    std::cout << "Game starting in 3 seconds..." << std::endl;
    float startTime = glfwGetTime();
    while (glfwGetTime() - startTime < 3.0f) {
        glfwPollEvents();
        if (glfwWindowShouldClose(window)) return;
    }
    
    std::cout << "Game started! Use arrow keys or IJKL to control the worm." << std::endl;
    
    while (!glfwWindowShouldClose(window) && gameRunning) {
        float currentTime = glfwGetTime();
        deltaTime = currentTime - lastTime;
        lastTime = currentTime;
        
        processInput();
        update();
        render();
        
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}

void Game::cleanup() {
    delete mainShader;
    delete postprocessShader;
    delete worm;
    delete defaultDiffuse;
    delete defaultNormal;
    delete defaultSpecular;
    
    for (auto* food : this->food) {
        delete food;
    }
    for (auto* obstacle : obstacles) {
        delete obstacle;
    }
    
    if (framebuffer) glDeleteFramebuffers(1, &framebuffer);
    if (colorBuffer) glDeleteTextures(1, &colorBuffer);
    if (rbo) glDeleteRenderbuffers(1, &rbo);
    if (quadVAO) glDeleteVertexArrays(1, &quadVAO);
    if (quadVBO) glDeleteBuffers(1, &quadVBO);
    
    glfwTerminate();
}

void Game::processInput() {
    if (keys[GLFW_KEY_ESCAPE]) {
        glfwSetWindowShouldClose(window, true);
    }
    
    // Управление камерой
    if (keys[GLFW_KEY_W]) camera.ProcessKeyboard(0, deltaTime);
    if (keys[GLFW_KEY_S]) camera.ProcessKeyboard(1, deltaTime);
    if (keys[GLFW_KEY_A]) camera.ProcessKeyboard(2, deltaTime);
    if (keys[GLFW_KEY_D]) camera.ProcessKeyboard(3, deltaTime);
    if (keys[GLFW_KEY_SPACE]) camera.ProcessKeyboard(4, deltaTime);
    if (keys[GLFW_KEY_LEFT_SHIFT]) camera.ProcessKeyboard(5, deltaTime);
    
    // Управление червяком - только при нажатии клавиш
    glm::vec3 wormDirection(0.0f);
    
    // Проверяем нажатие клавиш для червяка
    if (keys[GLFW_KEY_UP]) {
        wormDirection = glm::vec3(0.0f, 0.0f, -1.0f);
    } else if (keys[GLFW_KEY_DOWN]) {
        wormDirection = glm::vec3(0.0f, 0.0f, 1.0f);
    } else if (keys[GLFW_KEY_LEFT]) {
        wormDirection = glm::vec3(-1.0f, 0.0f, 0.0f);
    } else if (keys[GLFW_KEY_RIGHT]) {
        wormDirection = glm::vec3(1.0f, 0.0f, 0.0f);
    } else if (keys[GLFW_KEY_I]) {
        wormDirection = glm::vec3(0.0f, 0.0f, -1.0f);
    } else if (keys[GLFW_KEY_K]) {
        wormDirection = glm::vec3(0.0f, 0.0f, 1.0f);
    } else if (keys[GLFW_KEY_J]) {
        wormDirection = glm::vec3(-1.0f, 0.0f, 0.0f);
    } else if (keys[GLFW_KEY_L]) {
        wormDirection = glm::vec3(1.0f, 0.0f, 0.0f);
    }
    
    // Всегда передаем направление червяку (может быть нулевым для остановки)
    worm->move(wormDirection);
    
    // Сброс игры
    if (keys[GLFW_KEY_R]) {
        resetGame();
    }
}

void Game::update() {
    if (!worm) return;
    
    // Обновляем червяка
    worm->update(deltaTime);
    
    // Отладочная информация отключена
    // static int debugCounter = 0;
    // debugCounter++;
    // if (debugCounter % 60 == 0) { // Каждую секунду
    //     glm::vec3 headPos = worm->getHeadPosition();
    //     std::cout << "Worm head position: (" << headPos.x << ", " << headPos.y << ", " << headPos.z << ")" << std::endl;
    // }
    
    // Проверяем коллизии
    checkCollisions();
    
    // Случайно добавляем еду
    static float foodTimer = 0.0f;
    foodTimer += deltaTime;
    if (foodTimer > 2.0f && food.size() < 10) {
        spawnFood();
        foodTimer = 0.0f;
    }
}

void Game::render() {
    // Простой рендеринг без FBO для отладки
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glClearColor(0.1f, 0.1f, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    renderScene();
    
    // Проверяем ошибки OpenGL
    GLenum error = glGetError();
    if (error != GL_NO_ERROR) {
        std::cerr << "OpenGL Error during render: " << error << std::endl;
    }
}

void Game::renderScene() {
    if (!mainShader) return;
    
    mainShader->use();
    
    // Матрицы проекции и вида
    glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
    glm::mat4 view = camera.GetViewMatrix();
    
    mainShader->setMat4("projection", projection);
    mainShader->setMat4("view", view);
    
    // Освещение
    glm::vec3 lightPos = camera.Position + glm::vec3(2.0f, 2.0f, 2.0f);
    mainShader->setVec3("lightPos", lightPos);
    mainShader->setVec3("lightColor", glm::vec3(1.0f, 1.0f, 1.0f));
    mainShader->setVec3("viewPos", camera.Position);
    
    // Привязываем текстуры по умолчанию
    if (defaultDiffuse) {
        defaultDiffuse->bind(0);
        mainShader->setInt("diffuseTexture", 0);
    }
    if (defaultNormal) {
        defaultNormal->bind(1);
        mainShader->setInt("normalTexture", 1);
    }
    if (defaultSpecular) {
        defaultSpecular->bind(2);
        mainShader->setInt("specularTexture", 2);
    }
    
    // Рендерим червяка
    if (worm) {
        worm->render(mainShader);
    }
    
    // Рендерим еду
    for (auto* food : this->food) {
        if (food) {
            food->render(mainShader);
        }
    }
    
    // Рендерим препятствия
    for (auto* obstacle : obstacles) {
        if (obstacle) {
            obstacle->render(mainShader);
        }
    }
}

void Game::renderPostprocess() {
    if (!postprocessShader) return;
    
    postprocessShader->use();
    postprocessShader->setFloat("time", glfwGetTime());
    
    glBindVertexArray(quadVAO);
    glDisable(GL_DEPTH_TEST);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glEnable(GL_DEPTH_TEST);
}

void Game::setupFramebuffer() {
    glGenFramebuffers(1, &framebuffer);
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
    
    // Создаем цветовую текстуру
    glGenTextures(1, &colorBuffer);
    glBindTexture(GL_TEXTURE_2D, colorBuffer);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, SCR_WIDTH, SCR_HEIGHT, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, colorBuffer, 0);
    
    // Создаем буфер глубины
    glGenRenderbuffers(1, &rbo);
    glBindRenderbuffer(GL_RENDERBUFFER, rbo);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, SCR_WIDTH, SCR_HEIGHT);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, rbo);
    
    GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    if (status != GL_FRAMEBUFFER_COMPLETE) {
        std::cerr << "ERROR::FRAMEBUFFER:: Framebuffer is not complete! Status: " << status << std::endl;
        // Не критично, продолжаем без FBO
    } else {
        std::cout << "Framebuffer setup successful" << std::endl;
    }
    
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Game::setupQuad() {
    float quadVertices[] = {
        -1.0f,  1.0f, 0.0f, 0.0f, 1.0f,
        -1.0f, -1.0f, 0.0f, 0.0f, 0.0f,
         1.0f, -1.0f, 0.0f, 1.0f, 0.0f,
        
        -1.0f,  1.0f, 0.0f, 0.0f, 1.0f,
         1.0f, -1.0f, 0.0f, 1.0f, 0.0f,
         1.0f,  1.0f, 0.0f, 1.0f, 1.0f
    };
    
    glGenVertexArrays(1, &quadVAO);
    glGenBuffers(1, &quadVBO);
    glBindVertexArray(quadVAO);
    glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), &quadVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
}

void Game::spawnFood() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_real_distribution<float> dis(-10.0f, 10.0f);
    
    Object3D* food = new Object3D();
    food->setMesh(Object3D::createSphere(12));
    food->position = glm::vec3(dis(gen), 0.5f, dis(gen));
    food->scale = glm::vec3(0.4f);
    food->color = glm::vec3(1.0f, 0.8f, 0.2f); // Желтый цвет
    food->setTextures(defaultDiffuse, defaultNormal, defaultSpecular);
    
    this->food.push_back(food);
}

void Game::checkCollisions() {
    if (!worm) return;
    
    glm::vec3 headPos = worm->getHeadPosition();
    
    // Проверяем коллизии с едой
    for (auto it = food.begin(); it != food.end();) {
        Object3D* foodItem = *it;
        float distance = glm::length(headPos - foodItem->position);
        
        if (distance < 0.8f) {
            // Червяк съел еду
            worm->grow();
            score += 10;
            delete foodItem;
            it = food.erase(it);
        } else {
            ++it;
        }
    }
    
    // Проверяем коллизии с препятствиями
    for (auto* obstacle : obstacles) {
        if (worm->checkCollision(obstacle->position, 0.5f)) {
            // Игра окончена
            gameRunning = false;
            std::cout << "Game Over! Final Score: " << score << std::endl;
        }
    }
    
    // Проверяем границы мира
    if (abs(headPos.x) > 20.0f || abs(headPos.z) > 20.0f) {
        gameRunning = false;
        std::cout << "Game Over! Worm went out of bounds. Final Score: " << score << std::endl;
    }
}

void Game::resetGame() {
    delete worm;
    worm = new Worm();
    
    for (auto* food : this->food) {
        delete food;
    }
    food.clear();
    
    score = 0;
    gameRunning = true;
    spawnFood();
}

void Game::createDefaultTextures() {
    // Создаем простые текстуры по умолчанию
    defaultDiffuse = new Texture();
    defaultNormal = new Texture();
    defaultSpecular = new Texture();
    
    // Создаем простые текстуры программно
    unsigned char diffuseData[] = {255, 255, 255, 255}; // Белый
    unsigned char normalData[] = {128, 128, 255, 255};  // Синий (нормаль вверх)
    unsigned char specularData[] = {255, 255, 255, 255}; // Белый
    
    glGenTextures(1, &defaultDiffuse->ID);
    glBindTexture(GL_TEXTURE_2D, defaultDiffuse->ID);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, diffuseData);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    
    glGenTextures(1, &defaultNormal->ID);
    glBindTexture(GL_TEXTURE_2D, defaultNormal->ID);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, normalData);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    
    glGenTextures(1, &defaultSpecular->ID);
    glBindTexture(GL_TEXTURE_2D, defaultSpecular->ID);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, specularData);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}

// Callbacks
void Game::framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

void Game::mouse_callback(GLFWwindow* window, double xpos, double ypos) {
    if (instance) {
        if (instance->firstMouse) {
            instance->lastX = xpos;
            instance->lastY = ypos;
            instance->firstMouse = false;
        }
        
        float xoffset = xpos - instance->lastX;
        float yoffset = instance->lastY - ypos;
        
        instance->lastX = xpos;
        instance->lastY = ypos;
        
        instance->camera.ProcessMouseMovement(xoffset, yoffset);
    }
}

void Game::scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
    if (instance) {
        instance->camera.ProcessMouseScroll(yoffset);
    }
}

void Game::key_callback(GLFWwindow* window, int key, int scancode, int action, int mode) {
    if (instance) {
        if (key >= 0 && key < 1024) {
            if (action == GLFW_PRESS) {
                instance->keys[key] = true;
            } else if (action == GLFW_RELEASE) {
                instance->keys[key] = false;
            }
        }
    }
}
