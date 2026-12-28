#include "game.h"
#include "level_search.h"
#include "test_fakes.h"

#include "retronomicon/platformer/level_loader.h"
#include "retronomicon/platformer/platformer_scene.h"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <string>

using namespace retronomicon;
using namespace retronomicon::platformer;
using input::Key;

namespace {

const std::string root = DEMO_ROOT;

const Level& rooftops() {
    static const Level level = LevelLoader::loadFromFile(root + "/level/rooftop_run.json");
    return level;
}

const LevelSearch& search() {
    static const LevelSearch result(rooftops());
    return result;
}

struct Game {
    std::shared_ptr<fakes::Renderer> renderer = std::make_shared<fakes::Renderer>();
    std::shared_ptr<fakes::Input> keys = std::make_shared<fakes::Input>();
    std::shared_ptr<fakes::Audio> audio = std::make_shared<fakes::Audio>();
    fakes::Factory factory;
    std::shared_ptr<engine::GameEngine> engine = std::make_shared<engine::GameEngine>(
        std::make_shared<manager::RenderManager>(renderer), std::make_shared<scene::SceneManager>());

    Game() {
        engine->setInputModule(std::make_shared<input::InputMap>(), keys);
        engine->setAudioPlayer(audio);
        platformer_demo::setup(engine, std::make_shared<graphics::TextureManager>(factory),
                               std::make_shared<fakes::Font>(), root);
    }

    void run(int frames, std::unordered_set<Key> held = {}) {
        keys->pressed = std::move(held);
        for (int i = 0; i < frames; ++i) engine->tick(stepSeconds);
    }
    void press(Key key) {
        run(1, {key});
        run(1);
    }
    std::string scene() const { return engine->getCurrentScene()->getName(); }
    const PlatformerWorld* world() const {
        const auto level = std::dynamic_pointer_cast<PlatformerScene>(engine->getCurrentScene());
        return level ? level->getWorld() : nullptr;
    }
    bool heard(const std::string& name) const {
        return std::any_of(audio->log.begin(), audio->log.end(), [&](const std::string& entry) {
            return entry.size() >= name.size() && entry.compare(entry.size() - name.size(), name.size(), name) == 0;
        });
    }
};

} // namespace

TEST_CASE("Rooftop Run can be finished with every coin in reach", "[platformer][demo]") {
    REQUIRE(search().finish >= 0);
    const float fastest = search().places[search().finish].world->getTime();
    INFO("fastest way found: " << fastest << " s");
    REQUIRE(fastest > 20);
    REQUIRE(fastest < 60);
    REQUIRE(search().coins.size() == rooftops().coins.size());
    for (int i = 0; i < int(rooftops().checkpoints.size()); ++i) {
        CAPTURE(i);
        REQUIRE(search().checkpoints.count(i) == 1);
    }
    for (const int place : search().traps()) {
        const auto& position = search().places[place].world->getPlayer().position;
        FAIL("stuck at column " << position.x / 32 << ", row " << position.y / 32);
    }
}

TEST_CASE("Search notices a level that cannot be finished", "[platformer][demo]") {
    const auto level = [](const std::string& map) {
        return LevelLoader::loadFromString(R"({"name": "Test", "map": )" + map + "}");
    };
    const LevelSearch gap(level(R"(["..................", "P...............oX", "##..............##"])"));
    REQUIRE(gap.finish < 0);
    REQUIRE(gap.coins.empty());
    // A pit with a floor and walls that are too high.
    const LevelSearch pit(level(R"(["............", "P..........X", "###...######", "###...######", "###...######",
                                    "###...######", "############"])"));
    REQUIRE(pit.finish >= 0);
    REQUIRE_FALSE(pit.traps().empty());
}

TEST_CASE("Game plays from the title to the end and back", "[platformer][demo]") {
    Game game;
    game.run(3);
    REQUIRE(game.scene() == "TitleScene");
    REQUIRE_FALSE(game.renderer->draws.empty());
    game.run(1, {Key::PadA});
    REQUIRE(game.scene() == "PlatformerScene");
    REQUIRE(game.heard("select.ogg"));

    // Press the keys of the way that the search found, one frame for each step.
    for (const auto& input : search().pathTo(search().finish)) {
        std::unordered_set<Key> held;
        if (input.move > 0) held.insert(Key::PadRight);
        if (input.move < 0) held.insert(Key::PadLeft);
        if (input.jumpHeld) held.insert(Key::PadA);
        game.run(1, held);
    }
    REQUIRE(game.world());
    REQUIRE(game.world()->isCompleted());
    REQUIRE(game.world()->getDeaths() == 0);
    for (const char* sound : {"jump.ogg", "coin.ogg", "checkpoint.ogg", "complete.ogg", "background_music.ogg"}) {
        CAPTURE(sound);
        REQUIRE(game.heard(sound));
    }
    game.run(40);
    game.press(Key::PadA);
    REQUIRE(game.scene() == "TitleScene");
    REQUIRE(game.audio->log.back() == "stop");

    // Leave a second visit through the pause menu, then exit. run() must return by itself.
    game.press(Key::Enter);
    REQUIRE(game.world());
    REQUIRE(game.world()->getCollectedCoins() == 0);
    game.press(Key::Escape);
    game.press(Key::Up);
    game.press(Key::Enter);
    REQUIRE(game.scene() == "TitleScene");
    game.press(Key::Down);
    game.keys->pressed = {Key::Enter};
    game.engine->run();
}

TEST_CASE("Every sound of the game exists", "[platformer][demo]") {
    for (const char* name : {"jump", "coin", "stomp", "checkpoint", "hurt", "complete", "select"}) {
        CAPTURE(name);
        std::ifstream file(root + "/asset/sound/foley/" + name + ".ogg", std::ios::binary);
        std::string start(4, ' ');
        file.read(start.data(), 4);
        REQUIRE(start == "OggS");
    }
}
