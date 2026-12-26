cmake_minimum_required(VERSION 4.3)

set(PROJECT_NAME "terrain-retry")

project("${PROJECT_NAME}" LANGUAGES CXX VERSION 0.1)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/")
set(BUILD_TESTING OFF)

file(GLOB_RECURSE SOURCES
	"${CMAKE_CURRENT_SOURCE_DIR}/src/${PROJECT_NAME}/*.hpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/${PROJECT_NAME}/*.cpp"
)

add_subdirectory("third-party/glm")
add_subdirectory("third-party/glad")
add_subdirectory("third-party/glfw")
add_subdirectory("third-party/imgui")
add_subdirectory("third-party/imguizmo-cmake")
add_subdirectory("third-party/spdlog")
add_subdirectory("third-party/stb_image")


add_executable("${PROJECT_NAME}" "${SOURCES}")

target_include_directories("${PROJECT_NAME}" PRIVATE
	"${CMAKE_CURRENT_SOURCE_DIR}/src/${PROJECT_NAME}/include"
)

target_link_libraries("${PROJECT_NAME}"
	glm
	glad
	glfw
	imgui
	imguizmo
	spdlog
	stb_image
)

target_compile_definitions("${PROJECT_NAME}" PUBLIC
	$<$<CONFIG:Debug>:TR_DEBUG>
	$<$<CONFIG:Release>:TR_RELEASE>
)

add_compile_definitions(RESOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets/")
