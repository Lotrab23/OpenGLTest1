#pragma once
#include "Scene.h"
namespace Scenes
{
    enum CreatedScene
    {
        ClearColor, ThreeCubes
    };
    class SceneManager
    {
    public:
        Scene* currentScene;
        CreatedScene currentCreatedScene;
        SceneManager();
        ~SceneManager();
        
    };
}
