#pragma once

#include "title_scene.h"

#include "retronomicon/input/key.h"
#include "retronomicon/platformer/controls.h"

#include <array>
#include <optional>
#include <string>
#include <unordered_set>

namespace platformer_demo {

/// Lets the player choose the keys and buttons of the moves.
class ControlsScene : public TitleScene {
public:
    /**
     * Binds the saved keys at once, or the usual ones if there is no usable file.
     *
     * @param file Where the keys are saved. If empty, they last until the game closes.
     * @param onClosed Called by "Back" and the cancel button.
     */
    ControlsScene(std::shared_ptr<retronomicon::engine::GameEngine> engine,
                  std::shared_ptr<retronomicon::manager::TextureManager> textures,
                  std::shared_ptr<retronomicon::asset::FontAsset> font,
                  retronomicon::platformer::SpriteCatalog sprites,
                  std::string selectSound, std::string file, std::function<void()> onClosed);

    void update(float dt) override;
    void shutdown() override;

    const retronomicon::platformer::Controls& getControls() const { return m_controls; }
    bool isWaitingForKey() const { return m_waiting.has_value(); }

protected:
    void addToPanel(const std::shared_ptr<retronomicon::entity::Entity>& panel) override;

private:
    using Move = retronomicon::platformer::Controls::Move;
    struct Row {
        std::shared_ptr<retronomicon::component::TextLabelComponent> keyboard, gamepad;
    };

    void waitForKey(Move move);
    void change(const retronomicon::platformer::Controls& controls);
    void updateRows();
    std::unordered_set<retronomicon::input::Key> heldKeys() const;

    std::string m_file;
    std::function<void()> m_onClosed;
    retronomicon::platformer::Controls m_controls;
    std::array<Row, retronomicon::platformer::Controls::moveCount> m_rows;
    std::optional<Move> m_waiting;
    std::unordered_set<retronomicon::input::Key> m_held; ///< Keys that were down in the last frame.
};

} // namespace platformer_demo
