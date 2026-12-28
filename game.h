#pragma once

#include "retronomicon/asset/font_asset.h"
#include "retronomicon/engine/game_engine.h"
#include "retronomicon/manager/texture_manager.h"

#include <memory>
#include <string>

// Shared by SDL, OpenGL and the headless tests. Only main.cpp picks a driver.
namespace platformer_demo {

// The game is laid out in this size. The engine scales it to the window.
constexpr int width = 640;
constexpr int height = 480;
constexpr int fontSize = 20;

/**
 * Bind the keys and show the title screen. Its last item stops the engine.
 *
 * @param root Folder that contains asset/ and level/.
 *
 * Throws std::exception if the level or a sprite is missing or invalid.
 */
void setup(const std::shared_ptr<retronomicon::engine::GameEngine>& engine,
           const std::shared_ptr<retronomicon::manager::TextureManager>& textures,
           const std::shared_ptr<retronomicon::asset::FontAsset>& font,
           const std::string& root);

} // namespace platformer_demo
