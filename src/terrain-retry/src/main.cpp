#include "scene.hpp"

#include "logger.hpp"

#include <memory>

int main()
{
	TR::Logger::Init();

	INFO( "Hello, World! This is Terrain Retry" );

	std::unique_ptr<TR::Scene> scene = std::make_unique<TR::Scene>();

	auto initialized = scene->Init();
	if ( initialized == false ) return -1;

	scene->Run();
	scene->Destroy();
}
