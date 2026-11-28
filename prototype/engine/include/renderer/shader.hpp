#pragma once

#include <string>

namespace Shader {
    unsigned int createShader(const std::string & vertexPath, const std::string & fragmentPath);
    unsigned int parseShader(const std::string & path, unsigned int type);
};
