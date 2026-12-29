#include "controls_scene.h"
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
    static const LevelSearch result(rooftops(), platformer_demo::movement());
    return result;
}

struct Game {
    std::shared_ptr<fakes::Renderer> renderer = std::make_shared<fakes::Renderer>();
    std::shared_ptr<fakes::Input> keys = std::make_shared<fakes::Input>();
    std::shared_ptr<fakes::Audio> audio = std::make_shared<fakes::Audio>();
    fakes::Factory factory;
    std::shared_ptr<engine::GameEngine> engine = std::make_shared<engine::GameEngine>(
        std::make_shared<manager::RenderManager>(renderer), std::make_shared<scene::SceneManager>());

    explicit Game(const std::string& controls = "") {
        engine->setInputModule(std::make_shared<input::InputMap>(), keys);
        engine->setAudioPlayer(audio);
        platformer_demo::setup(engine, std::make_shared<graphics::TextureManager>(factory),
                               std::make_shared<fakes::Font>(), root, controls);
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
    const LevelSearch gap(level(R"(["..................", "P...............oX", "##..............##"])"), {});
    REQUIRE(gap.finish < 0);
    REQUIRE(gap.coins.empty());
    // A pit with a floor and walls that are too high.
    const LevelSearch pit(level(R"(["............", "P..........X", "###...######", "###...######", "###...######",
                                    "###...######", "############"])"), {});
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
    game.press(Key::Up);
    game.keys->pressed = {Key::Enter};
    game.engine->run();
}

TEST_CASE("Pictures of the moves match the rules", "[platformer][demo]") {
    const auto catalog = SpriteCatalog::loadFromFile(root + "/asset/platformer/sprites.json");
    REQUIRE(catalog.actions);
    const auto& actions = *catalog.actions;
    const AttackSettings rules;
    REQUIRE(actions.punch.length() == rules.punchSteps);
    REQUIRE(actions.punch.startOf(actions.punchContactFrom) == rules.punchHitFrom);
    REQUIRE(actions.punch.startOf(actions.punchContactTo + 1) == rules.punchHitTo);
    REQUIRE(actions.wallOffset == 10); // Half of the body, which is 20 wide.
    const auto& rocket = actions.rocketPunch;
    REQUIRE(rocket.startOf(actions.rocketLaunch) == rules.launchSteps);
    REQUIRE(rocket.startOf(actions.rocketWait) - rules.launchSteps == rules.recoilSteps);
    REQUIRE(rocket.length() - rocket.startOf(actions.rocketAttached) == rules.catchSteps);
    REQUIRE(actions.launchOffset.x == rules.launchOffset.x);
    REQUIRE(actions.launchOffset.y == rules.launchOffset.y);
    REQUIRE(actions.catchOffset.x == rules.catchOffset.x);
    REQUIRE(actions.catchOffset.y == rules.catchOffset.y);
}

TEST_CASE("Buttons start every move with its picture and sound", "[platformer][demo]") {
    Game game;
    game.press(Key::PadDown);
    game.press(Key::PadUp);
    game.press(Key::PadA);
    game.run(10);
    // The size of a sheet tells which one is drawn. The last one drawn is on top.
    const auto drawn = [&](int width, int height) {
        return std::any_of(game.renderer->draws.begin(), game.renderer->draws.end(), [&](const auto& draw) {
            return draw.texture->getWidth() == width && draw.texture->getHeight() == height;
        });
    };
    REQUIRE(drawn(384, 256)); // The normal sheet
    game.run(1, {Key::PadY});
    REQUIRE(drawn(384, 64));
    REQUIRE_FALSE(drawn(384, 256));
    REQUIRE(game.heard("punch.ogg"));
    game.run(20);
    REQUIRE(drawn(384, 256));
    game.run(3, {Key::PadB});
    REQUIRE(drawn(512, 128));
    REQUIRE(game.heard("dash.ogg"));
    REQUIRE(game.scene() == "PlatformerScene");
    game.run(30);
    game.run(10, {Key::PadA});
    game.run(2);
    game.run(2, {Key::PadA});
    REQUIRE(drawn(512, 64));
    REQUIRE(game.heard("boost.ogg"));
    game.run(80);
    game.run(1, {Key::PadX});
    REQUIRE(drawn(384, 128));
    REQUIRE_FALSE(drawn(128, 96));
    game.run(30, {Key::PadRight});
    REQUIRE(drawn(128, 96));  // The fist
    REQUIRE(drawn(512, 320)); // Miho without her glove
    REQUIRE(game.heard("rocket.ogg"));
    game.run(90);
    REQUIRE_FALSE(drawn(128, 96));
    REQUIRE(game.heard("catch.ogg"));
    REQUIRE(drawn(384, 256));
}

TEST_CASE("Miho dashes through the air and climbs a wall", "[platformer][demo]") {
    Game game;
    game.press(Key::PadDown);
    game.press(Key::PadUp);
    game.press(Key::PadA);
    game.run(10);
    const auto level = [&]() -> const PlayerController& { return game.world()->getController(); };
    const auto player = [&]() -> const Body& { return game.world()->getPlayer(); };
    // The left edge of the level is a wall.
    game.run(20, {Key::PadLeft});
    game.run(15, {Key::PadLeft, Key::PadA});
    int slides = 0, kicks = 0;
    float highest = player().position.y;
    for (int i = 0; i < 240; ++i) {
        const bool kick = level().isWallSliding() && level().getWallSlideStep() > 3;
        std::unordered_set<Key> held{Key::PadLeft};
        if (kick || level().getStepsSinceWallJump() < 18) held.insert(Key::PadA);
        const bool sliding = level().isWallSliding();
        game.run(1, held);
        slides += !sliding && level().isWallSliding();
        kicks += level().hasWallJumped();
        highest = std::min(highest, player().position.y);
    }
    REQUIRE(slides >= 3);
    REQUIRE(kicks >= 3);
    // Much higher than any other jump could take her.
    REQUIRE(highest < 19 * 32 - 300);
    REQUIRE(game.heard("kick.ogg"));

    for (int i = 0; i < 400 && !level().isOnGround(); ++i) game.run(1);
    game.run(14, {Key::PadA});
    game.run(1);
    const float height = player().position.y;
    game.run(1, {Key::PadR1, Key::PadRight});
    REQUIRE(level().isDashing());
    REQUIRE(level().isLastDashInAir());
    game.run(10, {Key::PadR1, Key::PadRight});
    REQUIRE(player().position.y == height);
}

TEST_CASE("Miho faces away from either wall through launch, flight and catch", "[platformer][demo]") {
    for (const int side : {-1, 1}) {
        CAPTURE(side);
        Game game;
        Level level;
        level.grid = TileGrid(20, 15);
        level.start = {side < 0 ? 10.0f : 630.0f, 96};
        level.exit = {320, 448};
        level.sprites = "asset/platformer/sprites.json";
        PlatformerStyle style;
        style.font = std::make_shared<fakes::Font>();
        style.movement = platformer_demo::movement();
        auto scene = std::make_shared<PlatformerScene>(game.engine,
            std::make_shared<graphics::TextureManager>(game.factory), level, style, root);
        game.engine->registerScene("wall", scene);
        game.engine->changeScene("wall");
        const auto toward = side < 0 ? Key::PadLeft : Key::PadRight;
        const auto drawn = [&](const std::string& name) {
            return std::any_of(game.renderer->draws.begin(), game.renderer->draws.end(), [&](const auto& draw) {
                const auto texture = std::dynamic_pointer_cast<fakes::Texture>(draw.texture);
                return texture && texture->name == name && draw.flipX == (side > 0);
            });
        };
        game.run(5, {toward});
        REQUIRE(game.world()->getController().isWallSliding());
        REQUIRE(drawn("hero-wall-slide.png"));
        game.run(1, {toward, Key::PadX});
        REQUIRE(drawn("hero-wall-rocket-punch.png"));
        game.run(AttackSettings{}.launchSteps, {toward});
        const auto& attack = game.world()->getAttack();
        REQUIRE(attack.getFist());
        REQUIRE(attack.getFist()->direction == -side);
        REQUIRE(drawn("rocket-fist.png"));
        REQUIRE(drawn("hero-wall-rocket-punch.png"));
        game.run(12, {toward});
        REQUIRE(drawn("hero-wall-slide.png"));
        REQUIRE(drawn("rocket-fist.png"));
        for (int i = 0; i < 90 && attack.getFist(); ++i) game.run(1, {toward});
        REQUIRE(attack.getState() == PlayerAttack::State::Catch);
        REQUIRE_FALSE(drawn("rocket-fist.png"));
        REQUIRE(drawn("hero-wall-rocket-punch.png"));
        game.run(AttackSettings{}.catchSteps, {toward});
        REQUIRE(drawn("hero-wall-slide.png"));
        game.run(1);
        REQUIRE(drawn("hero-wall-slide.png"));
    }
}

TEST_CASE("Player chooses other buttons, and the game remembers them", "[platformer][demo]") {
    const fakes::Folder folder;
    const auto file = (folder.path / "controls.json").string();
    const auto screen = [](Game& game) {
        return std::dynamic_pointer_cast<platformer_demo::ControlsScene>(game.engine->getCurrentScene());
    };
    const auto keys = [&](Game& game, Controls::Move move) { return screen(game)->getControls().getKeys(move); };
    const auto jumps = [](Game& game, Key key) {
        game.run(30);
        game.run(2, {key});
        const bool jumped = !game.world()->getController().isOnGround();
        game.run(90);
        return jumped;
    };
    {
        Game game(file);
        game.press(Key::PadDown);
        game.press(Key::PadA);
        REQUIRE(screen(game));
        REQUIRE_FALSE(std::filesystem::exists(file));

        // The button that chose the move does not count while it is held.
        game.run(20, {Key::PadA});
        REQUIRE(screen(game)->isWaitingForKey());
        // Neither do directions, and Start gives up.
        game.press(Key::PadLeft);
        REQUIRE(screen(game)->isWaitingForKey());
        game.press(Key::PadStart);
        REQUIRE_FALSE(screen(game)->isWaitingForKey());
        REQUIRE(screen(game)->getControls() == Controls{});

        // B jumps instead of A. It also cancels menus, but not here.
        game.press(Key::PadA);
        game.press(Key::PadB);
        REQUIRE(screen(game));
        REQUIRE_FALSE(screen(game)->isWaitingForKey());
        REQUIRE(keys(game, Controls::Jump) == std::vector{Key::Space, Key::Z, Key::PadB});
        REQUIRE(keys(game, Controls::Dash) == std::vector{Key::LeftShift, Key::V, Key::PadR1});

        game.press(Key::PadDown);
        game.press(Key::PadDown);
        game.press(Key::PadA);
        game.press(Key::PadA);
        REQUIRE(keys(game, Controls::Punch) == std::vector{Key::X, Key::PadA});

        game.press(Key::PadB);
        REQUIRE(game.scene() == "TitleScene");
        REQUIRE_FALSE(screen(game));
        game.press(Key::PadA);
        REQUIRE(game.world());
        REQUIRE(jumps(game, Key::PadB));
        REQUIRE_FALSE(jumps(game, Key::PadA));
        REQUIRE(game.heard("punch.ogg"));
        // The menus work as before.
        game.press(Key::PadStart);
        game.press(Key::PadUp);
        game.press(Key::PadA);
        REQUIRE(game.scene() == "TitleScene");
    }
    {
        Game game(file);
        game.press(Key::PadA);
        REQUIRE(jumps(game, Key::PadB));
    }
    {
        Game game(file);
        game.press(Key::PadDown);
        game.press(Key::PadA);
        game.press(Key::PadUp);
        game.press(Key::PadUp);
        game.press(Key::PadA);
        REQUIRE(screen(game)->getControls() == Controls{});
        REQUIRE(Controls::load(file) == Controls{});
        game.press(Key::PadDown);
        game.press(Key::PadA);
        REQUIRE_FALSE(screen(game));
    }
    // A broken file does not stop the game.
    folder.text("controls.json", "{");
    Game game(file);
    game.press(Key::PadA);
    REQUIRE(jumps(game, Key::PadA));
}

TEST_CASE("Every sound of the game exists", "[platformer][demo]") {
    for (const char* name : {"jump", "coin", "stomp", "checkpoint", "hurt", "complete", "select", "boost", "dash", "punch", "rocket", "catch", "kick"}) {
        CAPTURE(name);
        std::ifstream file(root + "/asset/sound/foley/" + name + ".ogg", std::ios::binary);
        std::string start(4, ' ');
        file.read(start.data(), 4);
        REQUIRE(start == "OggS");
    }
}
