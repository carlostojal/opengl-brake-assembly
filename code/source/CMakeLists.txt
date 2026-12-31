cmake_minimum_required(VERSION 3.20)
project(opengl_brake_assembly VERSION 0.1.0 LANGUAGES C CXX)

find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(assimp CONFIG REQUIRED)

option(BRAKE_ASSEMBLY_USE_SPDLOG "Use spdlog for application logging" OFF)

set(SOURCES
	src/main.cpp
	src/brake_assembly/BrakeAssemblyScene.cpp
	src/brake_assembly/BrakeAssemblyApplication.cpp
	src/brake_assembly/BoltAnimation.cpp
	src/brake_assembly/BrakeDiskAnimation.cpp
	src/physics/BoltKinematics.cpp
	src/physics/RigidRotorDynamics.cpp
	src/physics/BrakeDiskDynamics.cpp
	src/physics/BrakeCaliperDynamics.cpp
	src/interaction/Application.cpp
	src/graphics/SceneObject.cpp
	src/graphics/Scene.cpp
	src/graphics/Mesh.cpp
	src/graphics/IMeshLoader.cpp
	src/graphics/AssimpMeshLoader.cpp
	src/graphics/Shader.cpp
	src/graphics/Camera.cpp
	src/graphics/OrbitCameraController.cpp
	src/graphics/Material.cpp
	src/graphics/Light.cpp
	src/graphics/Texture.cpp
	src/graphics/ITextureLoader.cpp
	src/graphics/StbImageTextureLoader.cpp
	src/graphics/Sampler.cpp
)

add_executable(brake_assembly ${SOURCES})

# Keep the deliverable separate from CMake's temporary build files, for every configuration.
get_filename_component(BRAKE_ASSEMBLY_RELEASE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../release" ABSOLUTE)
set_target_properties(brake_assembly PROPERTIES
	RUNTIME_OUTPUT_DIRECTORY "${BRAKE_ASSEMBLY_RELEASE_DIR}"
)
foreach(config IN ITEMS DEBUG RELEASE RELWITHDEBINFO MINSIZEREL)
	set_target_properties(brake_assembly PROPERTIES
		RUNTIME_OUTPUT_DIRECTORY_${config} "${BRAKE_ASSEMBLY_RELEASE_DIR}"
	)
endforeach()
target_compile_features(brake_assembly PRIVATE cxx_std_17)
target_include_directories(brake_assembly PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
# Git checkout: shared thirdparty directory. Source archive: bundled header under code/source.
find_path(STB_INCLUDE_DIR stb_image.h PATHS
	"${CMAKE_CURRENT_SOURCE_DIR}/../../thirdparty/stb"
	"${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/stb"
	NO_DEFAULT_PATH)
if(NOT STB_INCLUDE_DIR)
	message(FATAL_ERROR "Missing stb submodule. Run git submodule update --init --recursive from the repository root.")
endif()
target_include_directories(brake_assembly SYSTEM PRIVATE "${STB_INCLUDE_DIR}")
if(BRAKE_ASSEMBLY_USE_SPDLOG)
	# Git checkout: shared thirdparty directory. Source archives omit spdlog; the default OFF build does not need it.
	set(SPDLOG_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../thirdparty/spdlog")
	if(NOT EXISTS "${SPDLOG_SOURCE_DIR}/CMakeLists.txt")
		message(FATAL_ERROR "Missing spdlog submodule. Run git submodule update --init thirdparty/spdlog from the repository root.")
	endif()
	add_subdirectory("${SPDLOG_SOURCE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/thirdparty/spdlog" EXCLUDE_FROM_ALL)
	target_sources(brake_assembly PRIVATE src/logging/LoggerSpdlog.cpp)
	target_link_libraries(brake_assembly PRIVATE spdlog::spdlog_header_only)
else()
	target_sources(brake_assembly PRIVATE src/logging/LoggerStandard.cpp)
endif()

target_link_libraries(brake_assembly PRIVATE
	OpenGL::GL
	GLEW::GLEW
	glfw
	glm::glm
	assimp::assimp
)

# Run on every build so shader/texture-only changes also reach the release directory.
# This directory is generated entirely from source assets; replace it to remove stale files.
add_custom_target(brake_assembly_assets ALL
	COMMAND ${CMAKE_COMMAND} -E rm -rf "${BRAKE_ASSEMBLY_RELEASE_DIR}/assets"
	COMMAND ${CMAKE_COMMAND} -E copy_directory
		"${CMAKE_CURRENT_SOURCE_DIR}/assets"
		"${BRAKE_ASSEMBLY_RELEASE_DIR}/assets"
	COMMENT "Synchronizing brake assembly release assets"
	VERBATIM
)
add_dependencies(brake_assembly brake_assembly_assets)
