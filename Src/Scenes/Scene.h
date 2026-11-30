#pragma once
#include "imgui/imgui.h"
namespace Scenes
{
    class Scene
    {
    public:
        Scene() {}; 
        virtual ~Scene() {};
        
        virtual void OnUpdate(float deltaTime) {};
        virtual void OnRender() {};
        virtual void OnImGuiRender() {ImGui::SetNextWindowPos(ImVec2(10, 10));ImGui::SetNextWindowSize(ImVec2(100, 50));ImGui::Begin("Close", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove | !ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoScrollbar); if (ImGui::Button("Return", ImVec2(100,50))) {Close();} ImGui::End();};
        virtual void Close(){shouldEnd = true;};
        bool shouldEnd = false;
    };

}
