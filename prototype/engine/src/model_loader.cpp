#include "glad/glad.h"

#include <assimp/aabb.h>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <string>
#include <vector>

#include "engine/include/renderer/model_loader.hpp"

#include "engine/include/components/transform.hpp"
#include "engine/include/components/mesh.hpp"

ModelLoader::ModelLoader(unsigned int shader) {
    shaderProgram = shader;
}

ModelLoader::~ModelLoader() {
    Cleanup();
}

/**
 * @brief Attaches mesh verticies data based on object
 * @param Path of the string
 * @param Mesh component
 */
void ModelLoader::LoadModel(const std::string& path, Mesh& mesh) {
    if(modelDictionary.find(path) == modelDictionary.end()) {
            Assimp::Importer importer;
            const aiScene* scene = importer.ReadFile(
                path,
                aiProcess_Triangulate |
                aiProcess_GenNormals |
                aiProcess_JoinIdenticalVertices |
                aiProcess_FlipUVs
            );

            if (!scene || !scene->mRootNode ||
                (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE)) {
                std::cerr << "Failed to load model: "
                          << importer.GetErrorString() << '\n';
                return;
            }

            for (unsigned int i = 0; i < scene->mNumMeshes; ++i) {
                aiMesh* importedMesh = scene->mMeshes[i];

                unsigned int vertexOffset =
                    static_cast<unsigned int>(modelDictionary[path].vertices.size() / 8);

                // Vertices
                for (unsigned int j = 0; j < importedMesh->mNumVertices; ++j) {
                    // Position
                    modelDictionary[path].vertices.push_back(importedMesh->mVertices[j].x);
                    modelDictionary[path].vertices.push_back(importedMesh->mVertices[j].y);
                    modelDictionary[path].vertices.push_back(importedMesh->mVertices[j].z);

                    // Normal
                    modelDictionary[path].vertices.push_back(importedMesh->mNormals[j].x);
                    modelDictionary[path].vertices.push_back(importedMesh->mNormals[j].y);
                    modelDictionary[path].vertices.push_back(importedMesh->mNormals[j].z);

                    // UV
                    if (importedMesh->HasTextureCoords(0))
                    {
                        modelDictionary[path].vertices.push_back(importedMesh->mTextureCoords[0][j].x);
                        modelDictionary[path].vertices.push_back(importedMesh->mTextureCoords[0][j].y);
                    }
                    else
                    {
                        modelDictionary[path].vertices.push_back(0.0f);
                        modelDictionary[path].vertices.push_back(0.0f);
                    }
                }

                // Indices
                for (unsigned int j = 0; j < importedMesh->mNumFaces; ++j) {
                    const aiFace& face = importedMesh->mFaces[j];

                    for (unsigned int k = 0; k < face.mNumIndices; ++k) {
                        modelDictionary[path].indices.push_back(face.mIndices[k] + vertexOffset);
                    }
                }
            }
        }

    mesh.vertices = &modelDictionary[path].vertices;
    mesh.indices = &modelDictionary[path].indices;

    SetupMesh(mesh);
}

/**
 * @brief Instantiate all the data needed for the mesh
 * @param Mesh component that is given data to be binded
 */
void ModelLoader::SetupMesh(Mesh& mesh) {
    glGenVertexArrays(1, &mesh.VAO);
    glGenBuffers(1, &mesh.VBO);
    glGenBuffers(1, &mesh.EBO);

    glBindVertexArray(mesh.VAO);

    glBindBuffer(GL_ARRAY_BUFFER, mesh.VBO);
    glBufferData(GL_ARRAY_BUFFER, mesh.vertices->size() * sizeof(float), mesh.vertices->data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, mesh.indices->size() * sizeof(unsigned int), mesh.indices->data(), GL_STATIC_DRAW);

    // Pass vertex position attribute with span and size matching the cube vertex layout
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*) 0);
    glEnableVertexAttribArray(0);

    // Pass vertex normal attribute with span and size matching the cube normal layout
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Pass UV
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindBuffer(GL_ARRAY_BUFFER, 0);

    glBindVertexArray(0);

    modelLoc = glGetUniformLocation(shaderProgram, "u_Model");
    viewLoc = glGetUniformLocation(shaderProgram, "u_View");
    projLoc = glGetUniformLocation(shaderProgram, "u_Projection");

    colorLoc = glGetUniformLocation(shaderProgram, "u_Color");
    lightPosLoc = glGetUniformLocation(shaderProgram, "u_LightPos");
}

/**
 * @brief Draws the mesh given components
 * @param Transform component for the mesh rendered
 * @param Mesh component for the actual apperance
 */
void ModelLoader::DrawMesh(Transform& transform, Mesh& mesh, const Camera& camera) {
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(transform.xPos, transform.yPos, transform.zPos));
    model = glm::rotate(model, glm::radians(transform.xRot), glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::rotate(model, glm::radians(transform.yRot), glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::rotate(model, glm::radians(transform.zRot), glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::scale(model, glm::vec3(transform.xScale, transform.yScale, transform.zScale));

    // Push matrices to shader
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(camera.projection));
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(camera.view));
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

    glUniform3fv(colorLoc, 1, glm::value_ptr(mesh.color));
    glUniform3fv(lightPosLoc, 1, glm::value_ptr(lightPos));

    glBindVertexArray(mesh.VAO);

    glDrawElements(GL_TRIANGLES, mesh.indices->size(), GL_UNSIGNED_INT, 0);
}

void ModelLoader::Cleanup() {
        modelDictionary.clear();
}

