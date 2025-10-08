#include "Game.h"
#include <iostream>

int main() {
    std::cout << "Starting 3D Worm Game..." << std::endl;
    std::cout << "Controls:" << std::endl;
    std::cout << "  WASD - Move camera" << std::endl;
    std::cout << "  Space/Shift - Move camera up/down" << std::endl;
    std::cout << "  Mouse - Look around" << std::endl;
    std::cout << "  Arrow Keys or IJKL - Control worm (START MOVING!)" << std::endl;
    std::cout << "  R - Reset game" << std::endl;
    std::cout << "  ESC - Exit" << std::endl;
    std::cout << std::endl;
    std::cout << "IMPORTANT: Press any arrow key or IJKL to start moving the worm!" << std::endl;
    std::cout << std::endl;
    
    try {
        Game game;
        
        if (!game.init()) {
            std::cerr << "Failed to initialize game!" << std::endl;
            return -1;
        }
        
        std::cout << "Game initialized successfully!" << std::endl;
        std::cout << "Eat the yellow spheres to grow!" << std::endl;
        std::cout << "Press ESC to exit or R to reset" << std::endl;
        std::cout << std::endl;
        
        game.run();
        
        std::cout << "Game ended. Thanks for playing!" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Exception caught: " << e.what() << std::endl;
        return -1;
    } catch (...) {
        std::cerr << "Unknown exception caught!" << std::endl;
        return -1;
    }
    
    return 0;
}
