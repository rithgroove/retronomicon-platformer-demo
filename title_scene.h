#pragma once

#include "retronomicon/asset/font_asset.h"
#include "retronomicon/component/menu_list_component.h"
#include "retronomicon/component/text_label_component.h"
#include "retronomicon/component/transform_component.h"
#include "retronomicon/engine/game_engine.h"
#include "retronomicon/manager/texture_manager.h"
#include "retronomicon/platformer/sprite_catalog.h"
#include "retronomicon/scene/scene.h"

#include <functional>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace platformer_demo {

/// The first screen: the title and a menu in front of the moving city.
class TitleScene : public retronomicon::scene::Scene {
public:
    struct Item {
        std::string text;
        std::function<void()> onChosen;
    };

    struct Panel {
        float top = 230;
        float width = 220;
        float header = 0;     ///< Space above the first item.
        bool centered = true; ///< Items start at the left otherwise.
    };

    struct Text {
        std::string title;
        std::string subtitle;
        std::string hint; ///< Below the menu.
        Panel panel{};
    };

    /// @param selectSound Loaded and played when the selection moves or is confirmed.
    TitleScene(std::shared_ptr<retronomicon::engine::GameEngine> engine,
               std::shared_ptr<retronomicon::manager::TextureManager> textures,
               std::shared_ptr<retronomicon::asset::FontAsset> font,
               retronomicon::platformer::SpriteCatalog sprites,
               std::string selectSound, Text text, std::vector<Item> items);

    void start() override;
    void update(float dt) override;
    void shutdown() override;

protected:
    using Label = std::shared_ptr<retronomicon::component::TextLabelComponent>;

    /// For more text in the panel. Called by start() before the scene begins.
    virtual void addToPanel(const std::shared_ptr<retronomicon::entity::Entity>&) {}

    /// Text that starts at x. It can be changed with setText().
    Label addText(const std::shared_ptr<retronomicon::entity::Entity>& parent, const std::string& text,
                  float x, float y, const retronomicon::graphics::Color& color = retronomicon::graphics::Color::White());
    void setText(const Label& label, const std::string& text);

    float rowY(int index) const; ///< Top of a menu item in the panel.
    std::shared_ptr<retronomicon::engine::GameEngine> getEngine() const { return m_engine.lock(); }
    void moveBackground(float dt);
    void playSelectSound();

private:
    Label addLabel(const std::shared_ptr<retronomicon::entity::Entity>& parent,
                   const std::string& text, float centerX, float y, float scale = 1,
                   const retronomicon::graphics::Color& color = retronomicon::graphics::Color::White());
    Label addScaledText(const std::shared_ptr<retronomicon::entity::Entity>& parent, const std::string& text,
                        float x, float y, float scale, const retronomicon::graphics::Color& color);

    /// White text that stays readable in front of any picture.
    void addTitle(const std::shared_ptr<retronomicon::entity::Entity>& parent,
                  const std::string& text, float centerX, float y, float scale);

    std::weak_ptr<retronomicon::engine::GameEngine> m_engine; // The engine owns the scenes.
    std::shared_ptr<retronomicon::manager::TextureManager> m_textures;
    std::shared_ptr<retronomicon::asset::FontAsset> m_font;
    retronomicon::platformer::SpriteCatalog m_sprites;
    std::string m_selectSound;
    Text m_text;
    std::vector<Item> m_items;
    std::shared_ptr<retronomicon::component::TransformComponent> m_camera;
    std::shared_ptr<retronomicon::component::MenuListComponent> m_menu;
    float m_time = 0;
};

} // namespace platformer_demo
