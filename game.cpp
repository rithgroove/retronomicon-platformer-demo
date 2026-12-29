#include "game.h"

#include "controls_scene.h"

#include "retronomicon/platformer/level_loader.h"
#include "retronomicon/platformer/platformer_scene.h"

#include <utility>

namespace platformer_demo {
using namespace retronomicon;
using platformer::EventType;

namespace {
const std::string sounds = "asset/sound/foley/";
}

platformer::MovementSettings movement() {
    platformer::MovementSettings settings;
    settings.runSpeed = 240;
    settings.dashSpeed = 480;
    // More than any change of speed in one step, so she starts, stops and turns at once.
    settings.groundAcceleration = settings.groundBraking = settings.airAcceleration = 100000;
    // The same height as before in less time.
    settings.gravity = 2100;
    settings.jumpSpeed = 670;
    settings.maxFallSpeed = 720;
    settings.airJumps = 1;
    settings.airJumpSpeed = 600;
    settings.bounceSpeed = 460;
    settings.airDashes = 1;
    settings.wallSlideSpeed = 130;
    settings.wallJumpSpeed = 640;
    return settings;
}

std::function<void()> show(const std::shared_ptr<engine::GameEngine>& engine, std::string scene) {
    return [weak = std::weak_ptr(engine), scene = std::move(scene)] {
        if (const auto game = weak.lock()) game->changeScene(scene);
    };
}

std::function<void()> stop(const std::shared_ptr<engine::GameEngine>& engine) {
    return [weak = std::weak_ptr(engine)] {
        if (const auto game = weak.lock()) game->stop();
    };
}

void addRooftops(const std::shared_ptr<engine::GameEngine>& engine,
                 const std::shared_ptr<manager::TextureManager>& textures,
                 const std::shared_ptr<asset::FontAsset>& font,
                 const std::string& root, const std::string& next) {
    engine->getRenderingServer()->setLogicalSize(width, height);
    platformer::bindPlatformerActions(*engine->getInputMap());

    platformer::PlatformerStyle style;
    style.font = font;
    style.movement = movement();
    style.sounds = {{EventType::Jumped, sounds + "jump.ogg"},
                    {EventType::AirJumped, sounds + "boost.ogg"},
                    {EventType::WallJumped, sounds + "kick.ogg"},
                    {EventType::Dashed, sounds + "dash.ogg"},
                    {EventType::Punched, sounds + "punch.ogg"},
                    {EventType::RocketLaunched, sounds + "rocket.ogg"},
                    {EventType::GloveCaught, sounds + "catch.ogg"},
                    {EventType::CoinCollected, sounds + "coin.ogg"},
                    {EventType::EnemyDefeated, sounds + "stomp.ogg"},
                    {EventType::CheckpointReached, sounds + "checkpoint.ogg"},
                    {EventType::Died, sounds + "hurt.ogg"},
                    {EventType::LevelCompleted, sounds + "complete.ogg"}};
    auto level = std::make_shared<platformer::PlatformerScene>(
        engine, textures, platformer::LevelLoader::loadFromFile(root + "/level/rooftop_run.json"), style, root);
    level->setOnClosed(show(engine, next));
    engine->registerScene("rooftops", level);
}

void addTitle(const std::shared_ptr<engine::GameEngine>& engine,
              const std::shared_ptr<manager::TextureManager>& textures,
              const std::shared_ptr<asset::FontAsset>& font,
              const std::string& root, TitleScene::Text text, std::vector<TitleScene::Item> items) {
    engine->registerScene("title", std::make_shared<TitleScene>(
        engine, textures, font, platformer::SpriteCatalog::loadFromFile(root + "/asset/platformer/sprites.json"),
        root + "/" + sounds + "select.ogg", std::move(text), std::move(items)));
}

void addControls(const std::shared_ptr<engine::GameEngine>& engine,
                 const std::shared_ptr<manager::TextureManager>& textures,
                 const std::shared_ptr<asset::FontAsset>& font,
                 const std::string& root, const std::string& file) {
    engine->registerScene("controls", std::make_shared<ControlsScene>(
        engine, textures, font, platformer::SpriteCatalog::loadFromFile(root + "/asset/platformer/sprites.json"),
        root + "/" + sounds + "select.ogg", file, show(engine, "title")));
}

void setup(const std::shared_ptr<engine::GameEngine>& engine,
           const std::shared_ptr<manager::TextureManager>& textures,
           const std::shared_ptr<asset::FontAsset>& font,
           const std::string& root, const std::string& controls) {
    addRooftops(engine, textures, font, root, "title");
    addControls(engine, textures, font, root, controls);
    addTitle(engine, textures, font, root, {"Miho", "Rooftop Run", "Reach the door at the end of the roofs!"},
             {{"Play", show(engine, "rooftops")}, {"Controls", show(engine, "controls")}, {"Exit", stop(engine)}});
    engine->changeScene("title");
}

} // namespace platformer_demo
