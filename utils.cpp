#include <fstream>
#include <sstream>
#include <string>

#include "stb_image.h"

#include "utils.h"

unsigned char* load_image(const std::string& filepath, int& width, int& height, int& n_channels)
{
    return stbi_load(filepath.c_str(), &width, &height, &n_channels, 0);
}

std::string read_file(const std::string& filename)
{
    std::ifstream file(filename);
    
    if (!file.is_open()) return "";

    std::stringstream stream;
    stream << file.rdbuf();
    file.close();
    
    return stream.str();
}