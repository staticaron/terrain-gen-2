#include "scene.hpp"

#include "logger.hpp"

int main()
{
	TR::Logger::Init();

	INFO( "Hello, World! This is Terrain Retry" );

	auto& scene = TR::Scene::GetInstance();

	auto initialized = scene.Init();
	if ( initialized == false ) return -1;

	scene.Run();
	scene.Destroy();
}
