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

    /// @param selectSound Loaded and played when the selection moves or is confirmed.
    TitleScene(std::shared_ptr<retronomicon::engine::GameEngine> engine,
               std::shared_ptr<retronomicon::manager::TextureManager> textures,
               std::shared_ptr<retronomicon::asset::FontAsset> font,
               retronomicon::platformer::SpriteCatalog sprites,
               std::string selectSound, std::vector<Item> items);

    void start() override;
    void update(float dt) override;
    void shutdown() override;

private:
    std::shared_ptr<retronomicon::component::TextLabelComponent> addLabel(
        const std::shared_ptr<retronomicon::entity::Entity>& parent,
        const std::string& text, float centerX, float y, float scale = 1,
        const retronomicon::graphics::Color& color = retronomicon::graphics::Color::White());

    /// White text that stays readable in front of any picture.
    void addTitle(const std::shared_ptr<retronomicon::entity::Entity>& parent,
                  const std::string& text, float centerX, float y, float scale);

    std::weak_ptr<retronomicon::engine::GameEngine> m_engine; // The engine owns the scenes.
    std::shared_ptr<retronomicon::manager::TextureManager> m_textures;
    std::shared_ptr<retronomicon::asset::FontAsset> m_font;
    retronomicon::platformer::SpriteCatalog m_sprites;
    std::string m_selectSound;
    std::vector<Item> m_items;
    std::shared_ptr<retronomicon::component::TransformComponent> m_camera;
    std::shared_ptr<retronomicon::component::MenuListComponent> m_menu;
    float m_time = 0;
};

} // namespace platformer_demo
