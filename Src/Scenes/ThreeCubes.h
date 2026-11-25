#pragma once
#include "IndexBuffer.h"
#include "Renderer.h"
#include "Scene.h"
#include "Shader.h"
#include "Texture.h"
#include "VertexArray.h"
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

namespace Scenes
{
    class ThreeCubes : public Scene
    {
    public:
        ThreeCubes(Renderer renderer, bool colored = false);
        ~ThreeCubes();
        
        void OnImGuiRender() override;
        void OnUpdate(float deltaTime) override;
        void OnRender() override;
        
        
    private:
        Renderer renderer;
        
        glm::vec3 translation1;
        glm::vec3 translation2;
        glm::vec3 translation3;
        glm::mat4 proj;
        glm::mat4 view;
        std::vector<glm::vec3> translations;
        float position[16] = {
            -50.0f, -50.0f, 0.f, 0.f,
             50.0f, -50.0f, 1.f, 0.f,
             50.0f,  50.0f, 1.f, 1.f,
            -50.0f,  50.0f, 0.f, 1.f
        };
        unsigned int indices[6] = {
            0,1,2,
            2,3,0
        };
        float m_time = 0.0f;
        Shader shader;
        VertexArray va;
        IndexBuffer ib;
        glm::vec3 newCubePosition;
        bool newColored = false;
        bool newTexture = false;
        std::vector<uint8_t> colored;
        std::vector<uint8_t> textured;
        Texture texture;
        std::vector<glm::vec4> colors;
        void AddObjectToScene(glm::vec3 position);
        void CreateSliders(const char* str, glm::vec3* l_position, bool* colored, bool* textured);
        glm::vec4 GetRainbowSine(float time, float speed = 1.0f, float alpha = 1.0f);
    };
}
