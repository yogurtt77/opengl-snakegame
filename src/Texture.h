#pragma once

#include <GL/glew.h>
#include <string>

class Texture {
public:
    unsigned int ID;
    int width, height, nrChannels;
    
    Texture();
    ~Texture();
    
    void loadFromFile(const std::string& path);
    void bind(unsigned int slot = 0) const;
    void unbind() const;
    
private:
    void generateTexture();
};
