#include "Game.h"
#include "Menu.h"
#include "SceneManager.h"

int main(int argc, char** argv)
{

    UseRandomNumber().GetRandomNumber<int>(0, 5);
    SceneManager scene(argv[0], 1920, 1080, "Game"/*,sf::State::Fullscreen*/);
    scene.AddScene(std::make_unique<Game>(scene.GetWindow(), 60, scene.GeTextureCash(), scene.GeFontCash(), scene.GeSoundCash(), scene.GetFileLoader()),true);
    //scene.AddScene(std::make_unique<Menu>(scene.GetWindow(), 60, scene.GeTextureCash(), scene.GeFontCash(), scene.GeSoundCash(), scene.GetFileLoader()),true);
   /* scene.AddScene(std::make_unique<SuperQuatTreeScene>(scene.GetWindow(), 60, scene.GeTextureCash(), scene.GeFontCash(), scene.GeSoundCash(), scene.GetFileLoader()), false);*/
    scene.Exe();

    return 0;
}
