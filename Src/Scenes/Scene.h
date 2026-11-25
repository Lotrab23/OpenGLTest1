#pragma once
#include "imgui/imgui.h"
#include "SceneManager.h"
namespace Scenes
{
    class Scene
    {
    public:
        Scene() {}; 
        virtual ~Scene() {};
        
        virtual void OnUpdate(float deltaTime) {};
        virtual void OnRender() {};
        virtual void OnImGuiRender() {if (ImGui::Button("Return")) {}};
    private:
    };

}
