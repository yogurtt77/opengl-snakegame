#!/bin/bash

echo "Building 3D Worm Game..."

# Создаем директорию сборки
mkdir -p build
cd build

# Настраиваем CMake
echo "Configuring with CMake..."
cmake ..

# Собираем проект
echo "Building project..."
make -j$(nproc 2>/dev/null || sysctl -n hw.ncpu)

if [ $? -eq 0 ]; then
    echo "Build successful!"
    echo "Run the game with: ./WormGame"
else
    echo "Build failed!"
    exit 1
fi
