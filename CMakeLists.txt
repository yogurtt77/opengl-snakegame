cmake_minimum_required(VERSION 3.20)
project(WormGame)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Настройки для macOS M1
if(APPLE)
    set(CMAKE_OSX_ARCHITECTURES "arm64")
    set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0")
endif()

# Поиск OpenGL
find_package(OpenGL REQUIRED)

# Поиск GLFW
find_package(glfw3 REQUIRED)

# Поиск GLEW
find_package(GLEW REQUIRED)

# Поиск GLM
find_package(glm REQUIRED)

# stb_image находится в src директории
set(STB_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)

# Исходные файлы
set(SOURCES
    src/main.cpp
    src/Shader.cpp
    src/Worm.cpp
    src/Game.cpp
    src/Camera.cpp
    src/Texture.cpp
    src/Mesh.cpp
    src/3DObject.cpp
)

# Заголовочные файлы
set(HEADERS
    src/Shader.h
    src/Worm.h
    src/Game.h
    src/Camera.h
    src/Texture.h
    src/Mesh.h
    src/3DObject.h
)

# Создание исполняемого файла
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Включение директорий
target_include_directories(${PROJECT_NAME} PRIVATE
    src
    ${STB_INCLUDE_DIR}
)

# Подключение библиотек
target_link_libraries(${PROJECT_NAME}
    OpenGL::GL
    glfw
    GLEW::GLEW
    glm::glm
)

# Настройки компилятора
if(APPLE)
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra)
endif()

# Копирование ресурсов
file(COPY resources DESTINATION ${CMAKE_BINARY_DIR})
