#pragma once
#include "Scene.h"
namespace Scenes
{
    class SceneClearColor : public Scene
    {
    public:
        SceneClearColor();
        ~SceneClearColor();
        
        void  OnUpdate(float deltaTime) override;
        void  OnRender() override;
        void  OnImGuiRender() override;
        void Close() override;
    private:
        float m_ClearColor[4];
    };
}

