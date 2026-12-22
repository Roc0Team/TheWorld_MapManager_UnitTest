cmake_minimum_required(VERSION 3.21)

project(TheWorld_MapManager_UnitTest LANGUAGES CXX)

if(NOT WIN32 AND NOT CMAKE_SYSTEM_NAME STREQUAL "Linux")
	message(FATAL_ERROR "TheWorld_MapManager_UnitTest supports Windows and Linux.")
endif()

if(WIN32 AND NOT MSVC)
	message(FATAL_ERROR "TheWorld_MapManager_UnitTest requires MSVC on Windows.")
endif()

if(NOT DEFINED THEWORLD_EXTERNAL_ROOT)
	set(THEWORLD_EXTERNAL_ROOT "${PROJECT_SOURCE_DIR}/..")
endif()
if(NOT DEFINED THEWORLD_LIB_DIR)
	set(THEWORLD_LIB_DIR "${THEWORLD_EXTERNAL_ROOT}/build/x64")
endif()

if(NOT TARGET TheWorld_MapManager OR NOT TARGET TheWorld_Utils)
	message(FATAL_ERROR "Configure the solution's build directory to provide TheWorld_MapManager and TheWorld_Utils targets.")
endif()

add_executable(TheWorld_MapManager_UnitTest
	pch.cpp
	TheWorld_MapManager_UnitTest.cpp
)
target_include_directories(TheWorld_MapManager_UnitTest PRIVATE
	"${THEWORLD_EXTERNAL_ROOT}/cmake"
	"${THEWORLD_EXTERNAL_ROOT}/TheWorld_MapManager"
	"${THEWORLD_EXTERNAL_ROOT}/TheWorld_Utils"
	"${THEWORLD_EXTERNAL_ROOT}/TheWorld_MapManager/plog/include"
	"${THEWORLD_EXTERNAL_ROOT}/GSL/include"
	"${THEWORLD_EXTERNAL_ROOT}/eigen"
	"${THEWORLD_EXTERNAL_ROOT}/jsoncpp/include"
)
target_compile_features(TheWorld_MapManager_UnitTest PRIVATE cxx_std_20)
target_compile_definitions(TheWorld_MapManager_UnitTest PRIVATE
	"$<$<CONFIG:Debug>:_DEBUG>"
	"$<$<CONFIG:Release>:NDEBUG>"
)
if(WIN32)
	target_compile_definitions(TheWorld_MapManager_UnitTest PRIVATE UNICODE _UNICODE)
endif()
target_link_libraries(TheWorld_MapManager_UnitTest PRIVATE
	TheWorld_MapManager
	TheWorld_Utils
)
if(MSVC)
	target_compile_options(TheWorld_MapManager_UnitTest PRIVATE /W3 /sdl /permissive- /Zc:__cplusplus /utf-8)
else()
	target_compile_options(TheWorld_MapManager_UnitTest PRIVATE -Wno-unknown-pragmas)
endif()

set_target_properties(TheWorld_MapManager_UnitTest PROPERTIES
	CXX_EXTENSIONS OFF
	PREFIX ""
	OUTPUT_NAME "TheWorld_MapManager_UnitTest"
	DEBUG_POSTFIX "_d"
	RUNTIME_OUTPUT_DIRECTORY "${THEWORLD_LIB_DIR}/$<0:>"
	LIBRARY_OUTPUT_DIRECTORY "${THEWORLD_LIB_DIR}/$<0:>"
	ARCHIVE_OUTPUT_DIRECTORY "${THEWORLD_LIB_DIR}/$<0:>"
)
if(MSVC)
	set_target_properties(TheWorld_MapManager_UnitTest PROPERTIES
		MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL"
	)
endif()
if(UNIX AND NOT APPLE)
	set_target_properties(TheWorld_MapManager_UnitTest PROPERTIES
		BUILD_RPATH "$ORIGIN"
		INSTALL_RPATH "$ORIGIN"
	)
endif()

# MapManager reads its configuration next to the shared library, so provide the
# addon configuration in the build output directory for the native test.
set(_map_manager_config "${THEWORLD_EXTERNAL_ROOT}/TheWorld_Viewer/TheWorld/addons/twviewer/native/TheWorld_MapManager.json")
if(EXISTS "${_map_manager_config}")
	add_custom_command(TARGET TheWorld_MapManager_UnitTest POST_BUILD
		COMMAND "${CMAKE_COMMAND}" -E copy_if_different
			"${_map_manager_config}"
			"${THEWORLD_LIB_DIR}"
		COMMENT "Copying TheWorld_MapManager.json for native tests"
		VERBATIM
	)
endif()

enable_testing()
add_test(NAME TheWorld_MapManager_UnitTest
	COMMAND "$<TARGET_FILE:TheWorld_MapManager_UnitTest>")
