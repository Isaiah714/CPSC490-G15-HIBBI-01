#pragma once

#include <string>
#include <vector>
#include <glm/glm.hpp>
#include <string>
#include <unordered_map>

#include "engine/include/components/camera.hpp"
#include "engine/include/components/transform.hpp"
#include "engine/include/components/mesh.hpp"

// Stores Mesh data and their paths
struct MeshStorage {
    std::vector<float> vertices; 
    std::vector<unsigned int> indices; 
};

class ModelLoader {
    public:
        ModelLoader(unsigned int shader);
        ~ModelLoader();
        void DrawMesh(Transform& transform, Mesh& mesh, const Camera& camera);
        void LoadModel(const std::string& path, Mesh& mesh);

    private:
	unsigned int shaderProgram;
        void Cleanup();
        void SetupMesh(Mesh& mesh);

        glm::vec3 lightPos = glm::vec3(-3.0f, 3.0f, 2.0f);

        unsigned int modelLoc, viewLoc, projLoc;
        unsigned int colorLoc, lightPosLoc;
        
        //Just a way to cached all the models so it's slightlymore optimized
        std::unordered_map<std::string, MeshStorage> modelDictionary;
        //same thing for textures
        std::unordered_map<std::string, MeshStorage> textureDictionary;
};
