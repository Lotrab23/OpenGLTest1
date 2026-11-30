#pragma once
#include "Renderer.h"
#include "Scene.h"
namespace Scenes
{
    enum e_scenes
    {
        scene_ClearColor, scene_ThreeBody, scene_None
    };
    class SceneManager
    {
        
    public:
        SceneManager();
        ~SceneManager() ;
        
        void OnUpdate(float deltaTime) ;
        void OnRender() ;
        void OnImGuiRender() ;
        
        void SetRenderer(Renderer* renderer);
        void RemoveScene();
        
    private:
        /*void CreateThreeCubesSimulation(Renderer renderer);
        void CreateClearColorSimulation();*/
        Scene* currentScene;
        e_scenes currentOpenScene;
        Renderer* m_renderer;
    };
}
