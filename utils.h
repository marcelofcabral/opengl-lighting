#pragma once

#include <string>
#include <GLFW/glfw3.h>
#include <glm/fwd.hpp>

unsigned char* load_image(const std::string& filepath, int& width, int& height, int& n_channels);

std::string read_file(const std::string& filename);

