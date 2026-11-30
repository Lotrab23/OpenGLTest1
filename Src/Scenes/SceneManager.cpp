#include "SceneManager.h"

#include "SceneClearColor.h"
#include "ThreeCubes.h"

Scenes::SceneManager::SceneManager() : m_renderer(nullptr), currentScene(nullptr), currentOpenScene(e_scenes::scene_None)
{
}

Scenes::SceneManager::~SceneManager()
{
}

void Scenes::SceneManager::OnUpdate(float deltaTime)
{
}

void Scenes::SceneManager::OnRender()
{
    if (currentScene != nullptr && currentScene->shouldEnd)
    {
        RemoveScene();
    }
    else
    {
        switch (currentOpenScene)
        {
        case e_scenes::scene_ThreeBody:
            currentScene->OnRender();
            return;
        case e_scenes::scene_ClearColor:
            currentScene->OnRender();
            return;
        case e_scenes::scene_None:
            return;
        }
    }
}

void Scenes::SceneManager::OnImGuiRender()
{
    if (currentScene == nullptr)
    {
        ImGui::Begin("Choose Scene");
        if (ImGui::Button("Clear color simulation"))
        {
            currentOpenScene = e_scenes::scene_ClearColor;
            currentScene = new SceneClearColor();
        }
        if (ImGui::Button("2D objects simulation") && m_renderer != nullptr)
        {
            currentOpenScene = e_scenes::scene_ThreeBody;
            currentScene = new ThreeCubes(*m_renderer);
        }
        ImGui::End();
    }
    else
    {
        currentScene->OnImGuiRender();
    }
    
}

void Scenes::SceneManager::SetRenderer(Renderer* renderer)
{
    if (m_renderer == nullptr && renderer != nullptr)
    {
        m_renderer = renderer;
    }
}

void Scenes::SceneManager::RemoveScene()
{
    currentScene = nullptr;
    currentOpenScene = e_scenes::scene_None;
}
