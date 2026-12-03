#pragma once

#include <glad/glad.h>
#include <stb_image/stb_image.h>
#include <string>

class Texture
{
        public:
                GLuint ID;
                GLenum type;
                std::string path;
                Texture(const char* image, GLenum texType, GLenum slot, GLenum format, GLenum pixleType);

                void texUnit(GLuint shader, const char* uniform, GLuint unit);
                void Bind();
                void Unbind();
                void Delete();
};
