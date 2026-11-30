#pragma once

#include <string>
#include <vector>
#include <glm/glm.hpp>
#include <string>

#include "engine/include/components/camera.hpp"
#include "engine/include/components/transform.hpp"
#include "engine/include/components/mesh.hpp"

class ModelLoader {
    public:
        ModelLoader(unsigned int shader);
        ~ModelLoader();
        void SetupMesh(Mesh& mesh);
        void DrawMesh(Transform& transform, Mesh& mesh, const Camera& camera, Texture& texture);
        void LoadModel(const std::string& path);
        unsigned int loadTexture(const char* path);

        /**
         * I declared this here as a temporary solution, delete if necessary.
         * - Isaiah
         */
        bool hasTexture;
    private:
	unsigned int shaderProgram;
        void Cleanup();

        glm::vec3 lightPos = glm::vec3(-3.0f, 3.0f, 2.0f);

        unsigned int modelLoc, viewLoc, projLoc;
        unsigned int colorLoc, lightPosLoc;
        unsigned int textureLoc, textureScaleLoc;
};
