#include "ThreeCubes.h"

#include <iostream>
#include <ostream>

#include "VertexArray.h"
#include "VertexBufferLayout.h"
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "imgui/imgui.h"

Scenes::ThreeCubes::ThreeCubes(Renderer renderer, bool colored) : colored(colored), shader("Res/Shaders/Basic.shader"),ib(indices, sizeof(indices) / sizeof(unsigned int)), renderer(renderer), texture("Res/Textures/Toto.png")
{
    VertexBuffer vb(position, sizeof(position));
    VertexBufferLayout layout;
    layout.Push<float>(2);
    layout.Push<float>(2);
    
    va.AddBuffer(vb, layout);
    
    proj = glm::ortho(0.0f, 960.0f, 0.0f, 540.0f, -1.f, 1.f);
    view = glm::translate(glm::mat4 (1.0f), glm::vec3(0, 0, 0));
    
    shader.Bind();
    shader.SetUniform4f("u_Color", 0.2f, 0.2f, 0.2f, 1.0f); 
    va.Unbind();
    vb.Unbind();
    ib.Unbind();
    shader.Unbind();
    newCubePosition = glm::vec3(0.0f, 0.0f, 0.0f);

}
Scenes::ThreeCubes::~ThreeCubes()
{
}
void Scenes::ThreeCubes::OnImGuiRender()
{
    Scene::OnImGuiRender();
    ImGui::Begin("Create");
    CreateSliders("NewCubePosition", &newCubePosition, &newColored, &newTexture);
    {
        if (ImGui::Button("Add", ImVec2(80, 50)))
        {
            AddObjectToScene(newCubePosition);
        }
        ImGui::End();
    }
    for (int i = 0; i < translations.size(); i++)
    {
        CreateSliders(("Square" + std::to_string(i) + "Position").c_str(), &translations[i], reinterpret_cast<bool*>(&colored[i]), reinterpret_cast<bool*>(&textured[i]));
        if (!colored[i] && !textured[i])
        {
            ImGui::ColorEdit4(("Color" + std::to_string(i)).c_str(), glm::value_ptr(colors[i]));
        }
    }
}

void Scenes::ThreeCubes::OnUpdate(float deltaTime)
{
    Scene::OnUpdate(deltaTime);
    m_time += deltaTime;
}

void Scenes::ThreeCubes::OnRender()
{
    Scene::OnRender();
    shader.Bind();
    for (int i = 0; i < translations.size(); i++)
    {
        glm::mat4 model = glm::translate(glm::mat4 (1.0f), translations[i]);
        glm::mat4 mvp = proj * view * model;
        shader.SetUniform4f("u_Color", colors[i][0], colors[i][1], colors[i][2], colors[i][3]);
        if (textured[i])
        {
            shader.SetUniform1i("u_Texture", 0);
            shader.SetUniform4f("u_Color", 0.f, 0.f, 0.f, 0.f);
            colors[i][3] = 0.0f;
        }
        else
        {
            shader.SetUniform1i("u_Texture", 1);
        }
        if (colored[i])
        {
            //Random colors
            colors[i] = GetRainbowSine(m_time, 0.15f, colors[i][3]);
            shader.SetUniform4f("u_Color", colors[i][0], colors[i][1], colors[i][2], colors[i][3]);
        }
        
        shader.SetUniformMat4f("u_MVP", mvp);
        renderer.Draw(va, ib, shader);
    }
}

void Scenes::ThreeCubes::AddObjectToScene(glm::vec3 position)
{
    translations.push_back(position);
    colored.push_back(newColored);
    textured.push_back(newTexture);
    colors.push_back(glm::vec4(1.0f));
}

void Scenes::ThreeCubes::CreateSliders(const char* str, glm::vec3* l_position, bool* colored, bool* textured)
{
    
    ImGui::BeginGroup(); // Treats the row as one combined item
    ImGui::PushID(str); // Prevents ID collisions if you use this multiple times

    // Calculate the exact width each slider needs to match SliderFloat2
    float fullWidth = ImGui::CalcItemWidth();
    float spacing = ImGui::GetStyle().ItemInnerSpacing.x;
    float halfWidth = (fullWidth - spacing) * 0.5f;

    // 1. X Slider (Hidden label using ##)
    ImGui::SetNextItemWidth(halfWidth);
    ImGui::SliderFloat("##X", &l_position->x, 0.0f, 960.0f, "X: %.1f");

    // 2. Y Slider on the same line with tight inner spacing
    ImGui::SameLine(0.0f, spacing);
    ImGui::SetNextItemWidth(halfWidth);
    ImGui::SliderFloat("##Y", &l_position->y, 0.0f, 540.0f, "Y: %.1f");

    // 3. Shared Label on the far right (matches standard ImGui widget alignment)
    ImGui::SameLine(0.0f, spacing);
    ImGui::Checkbox("##Color", colored);
    ImGui::SameLine(0.0f, spacing);
    ImGui::Checkbox("##Texture", textured);
    
    ImGui::PopID();
    ImGui::EndGroup();
}

glm::vec4 Scenes::ThreeCubes::GetRainbowSine(float time, float speed, float alpha)
{
    float t = time * speed;
    float r = 0.5f + 0.5f * std::sin(t);
    float g = 0.5f + 0.5f * std::sin(t + 2.0943951f); // + 2*PI / 3
    float b = 0.5f + 0.5f * std::sin(t + 4.1887902f); // + 4*PI / 3

    return glm::vec4(r, g, b, alpha);
}