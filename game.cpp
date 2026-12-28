#include "game.h"
#include "title_scene.h"

#include "retronomicon/platformer/level_loader.h"
#include "retronomicon/platformer/platformer_scene.h"

namespace platformer_demo {
using namespace retronomicon;
using platformer::EventType;

void setup(const std::shared_ptr<engine::GameEngine>& engine,
           const std::shared_ptr<manager::TextureManager>& textures,
           const std::shared_ptr<asset::FontAsset>& font,
           const std::string& root) {
    // The engine owns the scenes, so their callbacks must not own the engine.
    const auto show = [weak = std::weak_ptr(engine)](const char* scene) {
        return [weak, scene] {
            if (const auto game = weak.lock()) game->changeScene(scene);
        };
    };
    engine->getRenderingServer()->setLogicalSize(width, height);
    platformer::bindPlatformerActions(*engine->getInputMap());

    const std::string sounds = "asset/sound/foley/";
    platformer::PlatformerStyle style;
    style.font = font;
    style.sounds = {{EventType::Jumped, sounds + "jump.ogg"},
                    {EventType::CoinCollected, sounds + "coin.ogg"},
                    {EventType::EnemyDefeated, sounds + "stomp.ogg"},
                    {EventType::CheckpointReached, sounds + "checkpoint.ogg"},
                    {EventType::Died, sounds + "hurt.ogg"},
                    {EventType::LevelCompleted, sounds + "complete.ogg"}};
    const auto level = platformer::LevelLoader::loadFromFile(root + "/level/rooftop_run.json");
    auto rooftops = std::make_shared<platformer::PlatformerScene>(engine, textures, level, style, root);
    rooftops->setOnClosed(show("title"));
    engine->registerScene("rooftops", rooftops);

    engine->registerScene("title", std::make_shared<TitleScene>(
        engine, textures, font, platformer::SpriteCatalog::loadFromFile(root + "/" + level.sprites),
        root + "/" + sounds + "select.ogg",
        std::vector<TitleScene::Item>{{"Play", show("rooftops")}, {"Exit", [weak = std::weak_ptr(engine)] {
            if (const auto game = weak.lock()) game->stop();
        }}}));
    engine->changeScene("title");
}

} // namespace platformer_demo
