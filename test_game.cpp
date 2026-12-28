#include "retronomicon/platformer/level_loader.h"
#include "retronomicon/platformer/platformer_world.h"
#include "retronomicon/platformer/sprite_catalog.h"

#include <catch2/catch_test_macros.hpp>

#include <string>

using namespace retronomicon::platformer;

namespace {

const std::string root = DEMO_ROOT;

/// Runs right and jumps at walls, before gaps and spikes, and when an enemy is close.
PlayerInput autopilot(const PlatformerWorld& world, bool& held) {
    const auto& player = world.getPlayer();
    const auto& grid = world.getLevel().grid;
    PlayerInput input{1, false, held};
    if (!world.getController().isOnGround()) return input;
    const int row = static_cast<int>(player.bottom() / 32);
    const int ahead = static_cast<int>((player.right() + 8) / 32);
    bool jump = grid.at(ahead, row) == Tile::Empty || grid.at(ahead, row - 1) == Tile::Solid ||
                grid.at(ahead, row - 1) == Tile::Hazard;
    for (const auto& enemy : world.getEnemies()) {
        const float distance = enemy.body.left() - player.right();
        jump = jump || (enemy.alive && distance > 0 && distance < 60 && enemy.body.bottom() == player.bottom());
    }
    input.jumpPressed = input.jumpHeld = held = jump;
    return input;
}

} // namespace

TEST_CASE("Demo sprites fit their catalog", "[platformer][demo]") {
    REQUIRE_NOTHROW(SpriteCatalog::loadFromFile(root + "/asset/platformer/sprites.json"));
}

TEST_CASE("Test course can be finished", "[platformer][demo]") {
    PlatformerWorld world(LevelLoader::loadFromFile(root + "/level/test_course.json"));
    bool held = false;
    while (!world.isCompleted() && world.getTime() < 120) world.step(autopilot(world, held));
    INFO("stopped at x " << world.getPlayer().position.x << " after " << world.getDeaths() << " deaths");
    REQUIRE(world.isCompleted());
    REQUIRE(world.getCheckpoint() == 0);
    REQUIRE(world.getDeaths() < 5);
}
