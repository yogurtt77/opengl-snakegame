#!/bin/bash

echo "Installing dependencies for 3D Worm Game..."

# Проверяем наличие Homebrew
if ! command -v brew &> /dev/null; then
    echo "Installing Homebrew..."
    /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
else
    echo "Homebrew already installed"
fi

# Устанавливаем зависимости
echo "Installing OpenGL libraries..."
brew install glfw glew glm cmake

# Проверяем установку Xcode Command Line Tools
if ! xcode-select -p &> /dev/null; then
    echo "Installing Xcode Command Line Tools..."
    xcode-select --install
    echo "Please complete the Xcode Command Line Tools installation and run this script again."
    exit 1
else
    echo "Xcode Command Line Tools already installed"
fi

echo "All dependencies installed successfully!"
echo "You can now build the project with:"
echo "  mkdir -p build && cd build && cmake .. && make"
