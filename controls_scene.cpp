#include "controls_scene.h"

#include "retronomicon/input/key_name.h"

#include <filesystem>
#include <iostream>
#include <stdexcept>

namespace platformer_demo {
using namespace retronomicon;
using input::Key;
using platformer::Controls;

namespace {
constexpr float keyboardColumn = 180, gamepadColumn = 390;

std::string list(const std::vector<Key>& keys, bool gamepad) {
    std::string text;
    for (const Key key : keys) {
        if (input::isGamepadKey(key) != gamepad) continue;
        // The column already says that it is a gamepad.
        text += (text.empty() ? "" : ", ") + input::keyName(key).substr(gamepad ? 4 : 0);
    }
    return text;
}
} // namespace

ControlsScene::ControlsScene(std::shared_ptr<engine::GameEngine> engine,
                             std::shared_ptr<manager::TextureManager> textures,
                             std::shared_ptr<asset::FontAsset> font, platformer::SpriteCatalog sprites,
                             std::string selectSound, std::string file, std::function<void()> onClosed)
    : TitleScene(engine, std::move(textures), std::move(font), std::move(sprites), std::move(selectSound),
                 {"Controls", "", "Choose a move, then press its new button", {130, 520, 34, false}},
                 {{"Jump", [this] { waitForKey(Controls::Jump); }},
                  {"Dash", [this] { waitForKey(Controls::Dash); }},
                  {"Punch", [this] { waitForKey(Controls::Punch); }},
                  {"Rocket", [this] { waitForKey(Controls::Rocket); }},
                  {"Reset", [this] { change({}); }},
                  {"Back", onClosed}}),
      m_file(std::move(file)), m_onClosed(onClosed) {
    if (!m_file.empty() && std::filesystem::exists(m_file)) {
        try {
            m_controls = Controls::load(m_file);
        } catch (const std::exception& error) {
            std::cerr << "[ControlsScene] Using the usual keys. " << error.what() << '\n';
        }
    }
    m_controls.bind(*engine->getInputMap());
}

void ControlsScene::addToPanel(const std::shared_ptr<entity::Entity>& panel) {
    const graphics::Color dim(0.65f, 0.7f, 0.85f, 1.0f);
    addText(panel, "Keyboard", keyboardColumn, rowY(-1), dim);
    addText(panel, "Gamepad", gamepadColumn, rowY(-1), dim);
    for (std::size_t i = 0; i < m_rows.size(); ++i) {
        m_rows[i] = {addText(panel, "", keyboardColumn, rowY(int(i))), addText(panel, "", gamepadColumn, rowY(int(i)))};
    }
    m_waiting.reset();
    updateRows();
}

void ControlsScene::update(float dt) {
    const auto engine = getEngine();
    if (!engine) return;
    if (!m_waiting) {
        if (engine->getInputState()->wasActionJustPressed("cancel")) {
            // Copy the callback, because changing the scene clears this one.
            const auto onClosed = m_onClosed;
            if (onClosed) onClosed();
            return;
        }
        TitleScene::update(dt);
        return;
    }

    moveBackground(dt);
    // The button that chose the move is still down, so only new presses count.
    const auto before = std::move(m_held);
    m_held = heldKeys();
    for (const Key key : m_held) {
        if (before.count(key)) continue;
        if (key == Key::Escape || key == Key::PadStart) {
            m_waiting.reset();
            updateRows();
            return;
        }
        auto controls = m_controls;
        if (!controls.assign(*m_waiting, key)) continue;
        m_waiting.reset();
        change(controls);
        playSelectSound();
        return;
    }
}

void ControlsScene::shutdown() {
    m_rows = {};
    TitleScene::shutdown();
}

void ControlsScene::waitForKey(Move move) {
    m_waiting = move;
    m_held = heldKeys();
    updateRows();
}

void ControlsScene::change(const Controls& controls) {
    m_controls = controls;
    if (const auto engine = getEngine()) m_controls.bind(*engine->getInputMap());
    updateRows();
    if (m_file.empty()) return;
    try {
        m_controls.save(m_file);
    } catch (const std::exception& error) {
        std::cerr << "[ControlsScene] The keys last until the game closes. " << error.what() << '\n';
    }
}

void ControlsScene::updateRows() {
    for (std::size_t i = 0; i < m_rows.size(); ++i) {
        const bool waits = m_waiting && *m_waiting == i;
        const auto& keys = m_controls.getKeys(Move(i));
        setText(m_rows[i].keyboard, waits ? "Press a key..." : list(keys, false));
        setText(m_rows[i].gamepad, waits ? "or button" : list(keys, true));
    }
}

std::unordered_set<Key> ControlsScene::heldKeys() const {
    std::unordered_set<Key> held;
    const auto engine = getEngine();
    if (!engine || !engine->getRawInput()) return held;
    for (int i = int(Key::Unknown) + 1; i < int(Key::Count); ++i) {
        if (engine->getRawInput()->isKeyPressed(Key(i))) held.insert(Key(i));
    }
    return held;
}

} // namespace platformer_demo
