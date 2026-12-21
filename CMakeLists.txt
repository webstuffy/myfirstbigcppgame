cmake_minimum_required(VERSION 3.16)

set(CMAKE_CXX_STANDARD 17)

#set this to on or off to switch to or from production build
set(PRODUCTION_BUILD OFF CACHE BOOL "Make this a production build" FORCE)

if(MSVC)
	set(CMAKE_MSVC_RUNTIME_LIBRARY MultiThreaded$<$<CONFIG:RELEASE>:Release>)
	set(CMAKE_MSVC_RUNTIME_LIBRARY MultiThreaded$<$<CONFIG:DEBUG>:DEBUG>)
	add_compile_options(/arch:AVX2)
else()
	add_compile_options(-maxv2 -mfma)
endif()

set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build Raylib statically" FORCE)

project(mygame)

add_subdirectory(thirdparty/raylib-5.0)
add_subdirectory(thirdparty/imgui-docking)
add_subdirectory(thirdparty/rlImGui)

file(GLOB_RECURSE MY_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/gameLayer/*.cpp")
file(GLOB_RECURSE MY_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/platform/*.cpp")

add_executable(mygame)

set_property(TARGET "${CMAKE_PROJECT_NAME}" PROPERTY CXX_STANDARD 17)

if(PRODUCTION_BUILD)
	target_compile_definitions("${CMAKE_PROJECT_NAME}" PUBLIC RESOURCES_PATH="./resources/")

	target_compile_definitions("${CMAKE_PROJECT_NAME}" PUBLIC PRODUCTION_BUILD=1)
else()
	target_compile_definitions("${CMAKE_PROJECT_NAME}" PUBLIC RESOURCES_PATH="${CMAKE_CURRENT_SOURCE_DIR}/resources/")

	target_compile_definitions("${CMAKE_PROJECT_NAME}" PUBLIC PRODUCTION_BUILD=0)
endif()

target_sources(${CMAKE_PROJECT_NAME} PRIVATE ${MY_SOURCES} "src/gameLayer/gameMain.cpp")

if (MSVC)
	target_compile_definitions("${CMAKE_PROJECT_NAME}" PUBLIC _CRT_SECURE_NO_WARNINGS)

	if(PRODUCTION_BUILD)
		set_target_properties(${CMAKE_PROJECT_NAME} PROPERTIES LINK_FLAGS "/SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup")
	endif()
elseif(MINGW)
	if(PRODUCTION_BUILD)
		target_link_options(${CMAKE_PROJECT_NAME} PRIVATE -mwindows)
	endif()
elseif(APPLE OR UNIX)
	if(PRODUCTION_BUILD)
		target_link_options(${CMAKE_PROJECT_NAME} PRIVATE -s)
	endif()
endif()

target_include_directories(${CMAKE_PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src/)

target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE raylib_static imgui rlimgui)