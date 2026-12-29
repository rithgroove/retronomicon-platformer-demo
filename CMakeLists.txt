cmake_minimum_required(VERSION 3.15)
project(retronomicon-platformer-demo LANGUAGES CXX)

# Cross-built tests run in a container that has the sources at the same path.
set(DEMO_ROOT "${CMAKE_CURRENT_SOURCE_DIR}")

# The game itself needs no driver, so its tests run in every build.
add_library(platformer-demo-game STATIC controls_scene.cpp game.cpp title_scene.cpp)
target_include_directories(platformer-demo-game PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(platformer-demo-game PUBLIC retronomicon-platformer)

if(TARGET Catch2::Catch2WithMain)
    add_executable(platformer-demo-tests test_game.cpp)
    target_link_libraries(platformer-demo-tests PRIVATE platformer-demo-game Catch2::Catch2WithMain)
    # The stand-ins for a window, keys and sound belong to the module's tests.
    get_target_property(PLATFORMER_SOURCE retronomicon-platformer SOURCE_DIR)
    target_include_directories(platformer-demo-tests PRIVATE ${PLATFORMER_SOURCE}/tests)
    target_compile_definitions(platformer-demo-tests PRIVATE DEMO_ROOT="${DEMO_ROOT}")
    retronomicon_register_tests(platformer-demo-tests)
endif()

if(NOT RETRONOMICON_GRAPHICS_BACKEND MATCHES "^(SDL|OPENGL)$")
    return()
endif()

add_executable(platformer-demo main.cpp)
target_link_libraries(platformer-demo PRIVATE
    platformer-demo-game Retronomicon::Graphics
    ${RETRONOMICON_GRAPHICS_TARGET} ${RETRONOMICON_AUDIO_TARGET})
target_compile_definitions(platformer-demo PRIVATE
    DEMO_${RETRONOMICON_GRAPHICS_BACKEND} DEMO_ROOT="${DEMO_ROOT}")
if(RETRONOMICON_GRAPHICS_BACKEND STREQUAL "SDL")
    target_link_libraries(platformer-demo PRIVATE SDL2 SDL2_ttf)
    target_compile_definitions(platformer-demo PRIVATE SDL_MAIN_HANDLED)
else()
    target_link_libraries(platformer-demo PRIVATE glad glfw)
endif()
