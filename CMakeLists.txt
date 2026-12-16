cmake_minimum_required(VERSION 3.25)

project(
	TradeEmpire
	VERSION 0.1.0
	LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if("${PROJECT_SOURCE_DIR}" STREQUAL "${PROJECT_BINARY_DIR}")
	message(FATAL_ERROR "In-source builds are not allowed; use a build directory.")
endif()

# One DLL for Skyrim SE 1.5.97 and for the Anniversary layout (1.6.629+, including 1.7.104):
# CommonLibSSE-NG multi-targeting resolves every game address at run time through Address Library.
set(ENABLE_SKYRIM_SE ON CACHE BOOL "" FORCE)
set(ENABLE_SKYRIM_AE ON CACHE BOOL "" FORCE)
set(ENABLE_SKYRIM_VR OFF CACHE BOOL "" FORCE)
set(BUILD_TESTS OFF CACHE BOOL "" FORCE)

add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/lib/commonlibsse-ng" CommonLibSSE EXCLUDE_FROM_ALL)

set(SOURCES
	src/main.cpp
	src/Settings.cpp
	src/Catalog.cpp
	src/State.cpp
	src/Simulation.cpp
	src/Shops.cpp
	src/Menus.cpp
	src/Serialization.cpp
)

# Not add_commonlibsse_plugin(): it emits the new SKSE plugin API (SKSEPlugin_Query + PluginDeclaration),
# which only SKSE 2.2+ reads. The SKSE build for Skyrim 1.5.97 is 2.0.20 and only understands the
# legacy SKSEPlugin_Version (PluginVersionData), so that declaration is written in src/PluginVersion.cpp.
# Every SKSE version, old and new, accepts the legacy form.
add_library(${PROJECT_NAME} SHARED ${SOURCES} src/PluginVersion.cpp)
target_link_libraries(${PROJECT_NAME} PUBLIC CommonLibSSE::CommonLibSSE)

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_23)
target_compile_definitions(${PROJECT_NAME} PRIVATE
	WIN32_LEAN_AND_MEAN NOMINMAX UNICODE _UNICODE
	TRADEEMPIRE_VERSION_MAJOR=${PROJECT_VERSION_MAJOR}
	TRADEEMPIRE_VERSION_MINOR=${PROJECT_VERSION_MINOR}
	TRADEEMPIRE_VERSION_PATCH=${PROJECT_VERSION_PATCH})
target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include" "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_precompile_headers(${PROJECT_NAME} PRIVATE include/PCH.h)

if(MSVC)
	target_compile_options(${PROJECT_NAME} PRIVATE /permissive- /utf-8 /Zc:preprocessor /Zi)
	target_link_options(${PROJECT_NAME} PRIVATE /DEBUG:FULL /OPT:REF /OPT:ICF)
endif()

# Ready-to-install mod folder:
#   dist/Data/SKSE/Plugins/TradeEmpire.dll (+ .pdb)
#   dist/Data/MCM/Config/TradeEmpire/{config.json,settings.ini}
# CI adds dist/Data/TradeEmpire.esp (tools/make_esp.py) and dist/Data/Scripts/*.pex (papyrus/).
set(DIST_DATA "${CMAKE_CURRENT_SOURCE_DIR}/dist/Data")
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
	COMMAND "${CMAKE_COMMAND}" -E make_directory "${DIST_DATA}/SKSE/Plugins"
	COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE:${PROJECT_NAME}>" "${DIST_DATA}/SKSE/Plugins"
	COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_PDB_FILE:${PROJECT_NAME}>" "${DIST_DATA}/SKSE/Plugins"
	COMMAND "${CMAKE_COMMAND}" -E copy_directory "${CMAKE_CURRENT_SOURCE_DIR}/package/MCM" "${DIST_DATA}/MCM"
	VERBATIM
)
