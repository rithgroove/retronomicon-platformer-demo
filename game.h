#pragma once

#include "title_scene.h"

#include "retronomicon/asset/font_asset.h"
#include "retronomicon/engine/game_engine.h"
#include "retronomicon/manager/texture_manager.h"
#include "retronomicon/platformer/movement_settings.h"

#include <functional>
#include <memory>
#include <string>
#include <vector>

// Shared by SDL, OpenGL and the headless tests. Only main.cpp picks a driver.
namespace platformer_demo {

// The game is laid out in this size. The engine scales it to the window.
constexpr int width = 640;
constexpr int height = 480;
constexpr int fontSize = 20;

/**
 * Set the drawing size, bind the keys and register the level as "rooftops". It shows the
 * scene `next` when it closes. For games that contain this level.
 */
void addRooftops(const std::shared_ptr<retronomicon::engine::GameEngine>& engine,
                 const std::shared_ptr<retronomicon::manager::TextureManager>& textures,
                 const std::shared_ptr<retronomicon::asset::FontAsset>& font,
                 const std::string& root, const std::string& next);

/// How Miho moves: at full speed at once, with dashes, a double jump and wall jumps.
retronomicon::platformer::MovementSettings movement();

/// Register "title", the first screen, with the city of the level behind it.
void addTitle(const std::shared_ptr<retronomicon::engine::GameEngine>& engine,
              const std::shared_ptr<retronomicon::manager::TextureManager>& textures,
              const std::shared_ptr<retronomicon::asset::FontAsset>& font,
              const std::string& root, TitleScene::Text text, std::vector<TitleScene::Item> items);

/**
 * Register "controls", where the player chooses the keys of the moves, and bind the saved ones.
 * Call it after addRooftops(). It shows "title" when it closes.
 *
 * @param file Where the keys are saved. If empty, they last until the game closes.
 */
void addControls(const std::shared_ptr<retronomicon::engine::GameEngine>& engine,
                 const std::shared_ptr<retronomicon::manager::TextureManager>& textures,
                 const std::shared_ptr<retronomicon::asset::FontAsset>& font,
                 const std::string& root, const std::string& file);

/// A callback that shows a scene. It does not keep the engine alive.
std::function<void()> show(const std::shared_ptr<retronomicon::engine::GameEngine>& engine, std::string scene);

/// A callback that stops the engine, without keeping it alive.
std::function<void()> stop(const std::shared_ptr<retronomicon::engine::GameEngine>& engine);

/**
 * Bind the keys and show the title screen. Its last item stops the engine.
 *
 * @param root Folder that contains asset/ and level/.
 * @param controls File for the player's keys, or empty. See addControls().
 *
 * Throws std::exception if the level or a sprite is missing or invalid.
 */
void setup(const std::shared_ptr<retronomicon::engine::GameEngine>& engine,
           const std::shared_ptr<retronomicon::manager::TextureManager>& textures,
           const std::shared_ptr<retronomicon::asset::FontAsset>& font,
           const std::string& root, const std::string& controls = "");

} // namespace platformer_demo
