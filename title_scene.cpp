#include "title_scene.h"

#include "retronomicon/asset/text_layout.h"
#include "retronomicon/component/bound_component.h"
#include "retronomicon/component/camera_component.h"
#include "retronomicon/component/nine_slice_panel_component.h"
#include "retronomicon/component/screen_space_component.h"
#include "retronomicon/platformer/tilemap_component.h"

#include <cmath>
#include <iostream>

namespace platformer_demo {
using namespace retronomicon;
using namespace retronomicon::component;
using entity::Entity;

namespace {
constexpr float rowHeight = 34, padding = 24;
}

TitleScene::TitleScene(std::shared_ptr<engine::GameEngine> engine,
                       std::shared_ptr<manager::TextureManager> textures,
                       std::shared_ptr<asset::FontAsset> font, platformer::SpriteCatalog sprites,
                       std::string selectSound, Text text, std::vector<Item> items)
    : Scene("TitleScene"), m_engine(engine), m_textures(std::move(textures)), m_font(std::move(font)),
      m_sprites(std::move(sprites)), m_selectSound(std::move(selectSound)),
      m_text(std::move(text)), m_items(std::move(items)) {}

void TitleScene::start() {
    const auto engine = m_engine.lock();
    if (!engine) return;
    const float width = engine->getRenderingServer()->getWidth();
    const float height = engine->getRenderingServer()->getHeight();
    m_time = 0;

    for (const auto& background : m_sprites.backgrounds) {
        auto entity = std::make_shared<Entity>("background");
        addChildEntity(entity);
        entity->addComponent<platformer::BackgroundComponent>(m_textures->createTexture(background.image),
                                                              background.scroll);
    }
    auto camera = std::make_shared<Entity>("camera");
    addChildEntity(camera);
    m_camera = camera->addComponent<TransformComponent>(width / 2, height / 2);
    camera->addComponent<CameraComponent>();

    auto screen = std::make_shared<Entity>("screen");
    addChildEntity(screen);
    screen->addComponent<ScreenSpaceComponent>();
    addTitle(screen, m_text.title, width / 2, 60, 3);
    addTitle(screen, m_text.subtitle, width / 2, 130, 2);
    addTitle(screen, m_text.hint, width / 2, 420, 1);

    const float panelWidth = m_text.panel.width;
    const float panelHeight = rowY(int(m_items.size())) + padding - 10;
    auto panel = std::make_shared<Entity>("panel");
    screen->addChildEntity(panel);
    panel->addComponent<TransformComponent>((width - panelWidth) / 2, m_text.panel.top)->setAnchor(0, 0);
    panel->addComponent<BoundComponent>(panelWidth, panelHeight);
    auto image = panel->addComponent<NineSlicePanelComponent>(m_sprites.panel);
    const int border = m_sprites.panelBorder;
    image->setSlices(border, border, border, border);
    image->setSize(panelWidth, panelHeight);
    image->generateTexture(m_textures);

    m_menu = panel->addComponent<MenuListComponent>();
    m_menu->setColors(std::make_shared<graphics::Color>(graphics::Color::White()),
                      std::make_shared<graphics::Color>(1.0f, 0.85f, 0.4f, 1.0f));
    for (std::size_t i = 0; i < m_items.size(); ++i) {
        m_menu->addItem(m_text.panel.centered ? addLabel(panel, m_items[i].text, panelWidth / 2, rowY(int(i)))
                                              : addText(panel, m_items[i].text, padding, rowY(int(i))));
    }
    addToPanel(panel);
    Scene::start();
    m_isActive = true;

    if (const auto audio = engine->getAudioPlayer(); audio && !audio->loadSoundEffect(m_selectSound, m_selectSound)) {
        std::cerr << "[TitleScene] Cannot load " << m_selectSound << '\n';
    }
}

void TitleScene::update(float dt) {
    const auto engine = m_engine.lock();
    if (!engine || !m_menu) return;
    moveBackground(dt);

    const auto input = engine->getInputState();
    const auto pressed = [&](const char* action) { return input->wasActionJustPressed(action); };
    if (pressed("up")) m_menu->selectPrevious();
    if (pressed("down")) m_menu->selectNext();
    const bool confirmed = pressed("confirm");
    if (confirmed || pressed("up") || pressed("down")) playSelectSound();
    if (confirmed) {
        // Copy the callback, because changing the scene clears this one.
        const auto onChosen = m_items[m_menu->getSelected()].onChosen;
        if (onChosen) onChosen();
    }
}

void TitleScene::moveBackground(float dt) {
    const auto engine = m_engine.lock();
    if (!engine || !m_camera) return;
    Scene::update(dt);
    if (const auto audio = engine->getAudioPlayer()) audio->update();
    m_time += dt;
    const float center = engine->getRenderingServer()->getWidth() / 2.0f;
    m_camera->setPosition(center + std::round(m_time * 40), m_camera->getY());
}

void TitleScene::playSelectSound() {
    const auto engine = m_engine.lock();
    if (const auto audio = engine ? engine->getAudioPlayer() : nullptr) audio->playSoundEffect(m_selectSound);
}

float TitleScene::rowY(int index) const { return padding + m_text.panel.header + index * rowHeight; }

void TitleScene::shutdown() {
    m_camera.reset();
    m_menu.reset();
    Scene::shutdown();
}

void TitleScene::addTitle(const std::shared_ptr<Entity>& parent, const std::string& text,
                          float centerX, float y, float scale) {
    const graphics::Color outline(0.08f, 0.07f, 0.18f, 1.0f);
    const float edge = scale > 1 ? scale : 2;
    for (const auto& [dx, dy] : {std::pair(-edge, 0.0f), std::pair(edge, 0.0f), std::pair(0.0f, -edge),
                                 std::pair(0.0f, edge), std::pair(edge, edge)}) {
        addLabel(parent, text, centerX + dx, y + dy, scale, outline);
    }
    addLabel(parent, text, centerX, y, scale);
}

TitleScene::Label TitleScene::addLabel(const std::shared_ptr<Entity>& parent, const std::string& text,
                                       float centerX, float y, float scale, const graphics::Color& color) {
    const float width = asset::layoutText(*m_font, text, 0, 0).width * scale;
    return addScaledText(parent, text, std::round(centerX - width / 2), y, scale, color);
}

TitleScene::Label TitleScene::addText(const std::shared_ptr<Entity>& parent, const std::string& text,
                                      float x, float y, const graphics::Color& color) {
    return addScaledText(parent, text, x, y, 1, color);
}

TitleScene::Label TitleScene::addScaledText(const std::shared_ptr<Entity>& parent, const std::string& text,
                                            float x, float y, float scale, const graphics::Color& color) {
    auto entity = std::make_shared<Entity>("label");
    parent->addChildEntity(entity);
    entity->addComponent<TransformComponent>(x, y, 0.0f, scale, scale)->setAnchor(0, 0);
    auto label = entity->addComponent<TextLabelComponent>(
        m_font, std::make_shared<graphics::Color>(color), text);
    label->generateTexture(m_textures);
    return label;
}

void TitleScene::setText(const Label& label, const std::string& text) {
    if (!label) return;
    label->setText(text);
    label->generateTexture(m_textures);
}

} // namespace platformer_demo
