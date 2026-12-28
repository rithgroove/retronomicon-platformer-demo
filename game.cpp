#include "game.h"

#include "retronomicon/platformer/level_loader.h"
#include "retronomicon/platformer/platformer_scene.h"

namespace platformer_demo {
using namespace retronomicon;
using platformer::EventType;

void setup(const std::shared_ptr<engine::GameEngine>& engine,
           const std::shared_ptr<manager::TextureManager>& textures,
           const std::shared_ptr<asset::FontAsset>& font,
           const std::string& root) {
    engine->getRenderingServer()->setLogicalSize(width, height);
    platformer::bindPlatformerActions(*engine->getInputMap());

    platformer::PlatformerStyle style;
    style.font = font;
    // The only effect so far. The others follow with the finished game.
    style.sounds = {{EventType::EnemyDefeated, "asset/sound/foley/funny_swish.ogg"},
                    {EventType::CheckpointReached, "asset/sound/foley/funny_swish.ogg"}};
    auto course = std::make_shared<platformer::PlatformerScene>(
        engine, textures, platformer::LevelLoader::loadFromFile(root + "/level/test_course.json"), style, root);
    course->setOnClosed([weak = std::weak_ptr(engine)] {
        if (const auto game = weak.lock()) game->stop();
    });
    engine->registerScene("course", course);
    engine->changeScene("course");
}

} // namespace platformer_demo
