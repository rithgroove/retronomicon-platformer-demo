#include "game.h"

#include "retronomicon/graphics/texture/texture_manager.h"

#ifdef DEMO_SDL
#include "retronomicon/asset/sdl_font_asset.h"
#include "retronomicon/graphics/renderer/sdl_renderer.h"
#include "retronomicon/graphics/sdl_window.h"
#include "retronomicon/input/sdl_raw_input.h"
#include "retronomicon/manager/sdl_texture_manager.h"
#else
#include "retronomicon/asset/opengl_font_asset.h"
#include "retronomicon/graphics/opengl_window.h"
#include "retronomicon/graphics/renderer/opengl_renderer.h"
#include "retronomicon/input/glfw_raw_input.h"
#include "retronomicon/manager/opengl_texture_manager.h"
#endif

#if defined(RETRONOMICON_AUDIO_BACKEND_SDL_MIXER)
#include "retronomicon/audio/sdl_audio_player.h"
using AudioPlayer = retronomicon::sdl::audio::SDLAudioPlayer;
#elif defined(RETRONOMICON_AUDIO_BACKEND_OPENAL)
#include "retronomicon/audio/openal_audio_player.h"
using AudioPlayer = retronomicon::opengl::audio::OpenALAudioPlayer;
#endif

#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string_view>

namespace {
using namespace retronomicon;

// An installed game has its files next to the program. A build uses the source tree.
std::string findRoot(const char* program) {
    const auto folder = std::filesystem::absolute(program).parent_path();
    return std::filesystem::exists(folder / "level") ? folder.string() : DEMO_ROOT;
}

#ifdef DEMO_SDL
// The facts needed to understand a problem on a handheld from its log.
void logDevice(SDL_Renderer* renderer) {
    SDL_version version{};
    SDL_GetVersion(&version);
    SDL_RendererInfo info{};
    int outputWidth = 0, outputHeight = 0;
    SDL_GetRendererInfo(renderer, &info);
    SDL_GetRendererOutputSize(renderer, &outputWidth, &outputHeight);
    std::cout << "SDL " << int(version.major) << '.' << int(version.minor) << '.' << int(version.patch)
              << " video=" << SDL_GetCurrentVideoDriver() << " renderer=" << (info.name ? info.name : "unknown")
              << " output=" << outputWidth << 'x' << outputHeight << '\n';
    for (int i = 0; i < SDL_NumJoysticks(); ++i) {
        const char* name = SDL_JoystickNameForIndex(i);
        std::cout << "gamepad: " << (name ? name : "unnamed")
                  << (SDL_IsGameController(i) ? "" : " (no button mapping, cannot be used)") << '\n';
    }
    std::cout << std::flush;
}
#endif
} // namespace

int main(int argc, char** argv) try {
    const bool fullscreen = argc == 2 && std::string_view(argv[1]) == "--fullscreen";
    if (argc > 1 && !fullscreen) throw std::runtime_error("Usage: platformer-demo [--fullscreen]");
    const auto root = findRoot(argv[0]);
    const auto fontPath = root + "/asset/font/Code38-manaspace/manaspc.ttf";
    constexpr int windowWidth = 960, windowHeight = 720;

    // The window comes first, so that it outlives everything that uses it.
#ifdef DEMO_SDL
    SDL_SetMainReady();
    sdl::graphics::SDLWindow window("Miho: Rooftop Run", windowWidth, windowHeight);
    auto renderer = std::make_shared<sdl::graphics::renderer::SDLRenderer>(
        window.getSDLWindow(), window.getSDLRenderer(), windowWidth, windowHeight);
    sdl::manager::SDLTextureManager factory(window.getSDLRenderer());
    auto input = std::make_shared<sdl::input::SDLRawInput>(window.getSDLWindow());
    auto font = std::make_shared<sdl::asset::SDLFontAsset>(fontPath, platformer_demo::fontSize);
#else
    opengl::graphics::OpenGLWindow window("Miho: Rooftop Run", windowWidth, windowHeight);
    auto renderer = std::make_shared<opengl::graphics::renderer::OpenGLRenderer>(
        window.getGLFWwindow(), windowWidth, windowHeight);
    opengl::manager::OpenGLTextureManager factory;
    auto input = std::make_shared<opengl::input::GLFWRawInput>(window.getGLFWwindow());
    auto font = std::make_shared<opengl::asset::OpenGLFontAsset>(fontPath, platformer_demo::fontSize);
#endif
    if (fullscreen) window.toggleFullscreen();
    renderer->init();
#ifdef DEMO_SDL
    logDevice(window.getSDLRenderer());
#endif
    if (!font->load()) throw std::runtime_error("Could not load " + fontPath);

    auto textures = std::make_shared<graphics::TextureManager>(factory);
    auto engine = std::make_shared<engine::GameEngine>(
        std::make_shared<manager::RenderManager>(renderer), std::make_shared<scene::SceneManager>());
    engine->setInputModule(std::make_shared<input::InputMap>(), input);
#if defined(RETRONOMICON_AUDIO_BACKEND_SDL_MIXER) || defined(RETRONOMICON_AUDIO_BACKEND_OPENAL)
    auto audio = std::make_shared<AudioPlayer>();
    if (audio->init()) engine->setAudioPlayer(audio);
    else std::cerr << "platformer-demo: playing without sound\n";
#if defined(DEMO_SDL) && defined(RETRONOMICON_AUDIO_BACKEND_SDL_MIXER)
    const char* driver = SDL_GetCurrentAudioDriver();
    std::cout << "audio: " << (driver ? driver : "none") << std::endl;
#endif
#endif

    // Next to the program, in a build as well.
    const auto controls = std::filesystem::absolute(argv[0]).parent_path() / "controls.json";
    platformer_demo::setup(engine, textures, font, root, controls.string());
    engine->run();
    return 0;
} catch (const std::exception& error) {
    std::cerr << "platformer-demo: " << error.what() << '\n';
    return 1;
}
