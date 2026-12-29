#pragma once

#include "retronomicon/platformer/platformer_world.h"

#include <algorithm>
#include <map>
#include <memory>
#include <queue>
#include <set>
#include <tuple>
#include <vector>

/**
 * Plays a level in every way that a set of simple moves allows, with the real rules and
 * enemies. Each move starts and ends on the ground. A path that is found can be replayed.
 */
struct LevelSearch {
    using World = retronomicon::platformer::PlatformerWorld;
    using Input = retronomicon::platformer::PlayerInput;

    struct Place {
        std::shared_ptr<const World> world;
        int from = -1;
        std::vector<Input> inputs; ///< From the previous place to this one.
        std::vector<int> next;
    };

    std::vector<Place> places;
    std::set<std::size_t> coins;
    std::set<int> checkpoints;
    int finish = -1; ///< The first place that completes the level, or -1.

    LevelSearch(const retronomicon::platformer::Level& level,
                const retronomicon::platformer::MovementSettings& settings) {
        // The earliest place comes first, so the first finish is the fastest one known.
        using Entry = std::pair<float, int>;
        std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> open;
        std::map<std::tuple<int, int, int>, int> known;
        const auto visit = [&](std::shared_ptr<const World> world, int from, std::vector<Input> inputs) {
            const auto& body = world->getPlayer();
            const std::tuple key(int(body.position.x / 12), int(body.position.y), (body.velocity.x > 0) - (body.velocity.x < 0));
            for (std::size_t i = 0; i < world->getCoins().size(); ++i) {
                if (world->getCoins()[i].collected) coins.insert(i);
            }
            checkpoints.insert(world->getCheckpoint());
            const auto [found, added] = known.emplace(key, int(places.size()));
            if (added) {
                open.push({world->getTime(), found->second});
                places.push_back({std::move(world), from, std::move(inputs), {}});
            }
            if (from >= 0) places[from].next.push_back(found->second);
        };
        visit(std::make_shared<World>(level, settings), -1, {});
        while (!open.empty()) {
            const int current = open.top().second;
            open.pop();
            if (places[current].world->isCompleted()) {
                if (finish < 0) finish = current;
                continue;
            }
            for (const float move : {1.0f, -1.0f, 0.0f}) {
                for (const int hold : {0, 1, 8, 22}) {
                    if (move == 0 && hold == 8) continue;
                    auto world = std::make_shared<World>(*places[current].world);
                    std::vector<Input> inputs;
                    const auto step = [&](Input input) {
                        inputs.push_back(input);
                        world->step(input);
                    };
                    const int least = hold == 0 ? 6 : hold + 1;
                    while (world->getDeaths() == 0 && !world->isCompleted() && inputs.size() < 200 &&
                           (int(inputs.size()) < least || !world->getController().isOnGround())) {
                        const int i = int(inputs.size());
                        step({move, hold > 0 && i == 0, i < hold, false});
                    }
                    if (world->getDeaths() == 0) visit(world, current, std::move(inputs));
                }
            }
        }
    }

    /// Every input from the start to a place.
    std::vector<Input> pathTo(int place) const {
        std::vector<Input> path;
        for (; place >= 0; place = places[place].from) {
            path.insert(path.begin(), places[place].inputs.begin(), places[place].inputs.end());
        }
        return path;
    }

    /// Places where the player lives on but can no longer reach the end.
    std::vector<int> traps() const {
        std::vector<std::vector<int>> previous(places.size());
        std::vector<bool> good(places.size(), false);
        std::vector<int> open;
        for (std::size_t i = 0; i < places.size(); ++i) {
            for (const int next : places[i].next) previous[next].push_back(int(i));
            if (places[i].world->isCompleted()) open.push_back(int(i));
        }
        while (!open.empty()) {
            const int place = open.back();
            open.pop_back();
            if (good[place]) continue;
            good[place] = true;
            open.insert(open.end(), previous[place].begin(), previous[place].end());
        }
        std::vector<int> bad;
        for (std::size_t i = 0; i < places.size(); ++i) {
            if (!good[i] && !places[i].next.empty()) bad.push_back(int(i));
        }
        return bad;
    }
};
