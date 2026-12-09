#pragma once
#include <SDL3/SDL.h>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "engine/audio.h"
#include "engine/import_screen.h"
#include "engine/input.h"
#include "engine/launcher.h"
#include "engine/lang.h"
#include "engine/movieclip.h"
#include "engine/options_menu.h"
#include "engine/settings.h"
#include "engine/sheets.h"
#include "engine/stage.h"
#include "engine/symbols.h"
#include "engine/textures.h"
#include "game/obf_9G/obf_4R.h"

namespace engine {

// Owns the window and renderer and drives the fixed-timestep loop.
// Game logic advances exactly once per Flash frame (Stage::frameRate), whatever the display refresh rate;
// rendering runs at Settings::fpsCap and interpolates between logic steps when enabled.
class App {
public:
    ~App();

    SDL_AppResult init(int argc, char *argv[]);
    SDL_AppResult event(const SDL_Event &ev);
    SDL_AppResult iterate();

private:
    void tick();
    void render(float alpha);
    void renderOverlay();
    bool captureFrame();

    // DEV: symbol viewer and blit demo, used until the first game screen is ported.
    void loadGame(const std::string &game);
    void showSymbol(int index);
    void renderBlitDemo(float alpha);
    void nextMode();
    void switchRoom(int delta);
    void tickLevel();
    void parseInputScript(const char *script);
    void tap(float winX, float winY);
    bool optionsEvent(const SDL_Event &ev);
    bool launcherEvent(const SDL_Event &ev);
    SDL_AppResult goBack();
    SDL_Keycode gamepadKey(const SDL_Event &ev);
    void stageToPixels(float sx, float sy, float &px, float &py) const;
    void enterLauncher();
    void buildCovers();
    // The covers are read back from the screen, so they are made on a frame drawn in the foreground (an app
    // started with the phone's screen off has no real back buffer: the read-back was garbage).
    bool coversPending_ = false;
    bool background_ = false;
    void updateLauncherMusic(float dt);
    // The port's own screens (touch buttons, options, game picker), drawn in window pixels.
    void renderWindowLayer();
    // Port (widescreen): picks the logical size for this frame: wider than the stage in a level when the option
    // is on and the window is wider than 700:416, the stage (pillarboxed) otherwise.
    void updatePresentation();

    SDL_Window *window_ = nullptr;
    SDL_Renderer *renderer_ = nullptr;
    Stage stage_;
    Settings settings_;
    std::string dataDir_;
    bool hasData_ = false;

    uint64_t stepNs_ = 0;
    uint64_t lastNs_ = 0;
    uint64_t accumulatorNs_ = 0;
    uint64_t frame_ = 0;

    uint64_t startNs_ = 0;
    std::string capturePath_; // DEV: --capture <png>
    uint64_t captureFrame_ = 0; // DEV: --capture-frame N (app logic frame; 0 = after 3 s)
    uint64_t paradeFrame_ = 0;
    uint64_t killFrame_ = 0;    // DEV: --kill N, the player dies at logic frame N
    std::vector<uint64_t> backFrames_; // DEV: --back
    uint64_t winFrame_ = 0;     // DEV: --win N
    uint64_t fightFrame_ = 0;   // DEV: --fight N
    int turbo_ = 0;             // DEV: --turbo N
    unsigned monkey_ = 0;       // DEV: --monkey SEED (0: off), then the generator's state
    unsigned monkeyKeys_ = 0;
    int beatType_ = 0;          // DEV: --beat type@N, the enemies of that type die at logic frame N
    uint64_t beatFrame_ = 0;
    uint64_t reenterFrame_ = 0; // DEV: --reenter N, start the current level again at logic frame N
    bool quitRequested_ = false;
    uint64_t lastRenderNs_ = 0;
    uint64_t fpsWindowStartNs_ = 0;
    int fpsFrames_ = 0;
    float measuredFps_ = 0.0f;
    float displayHz_ = 0.0f;

    SymbolLibrary symbols_;
    ShapeTextures textures_;
    TextLibrary text_;
    std::vector<std::pair<std::string, uint16_t>> viewerList_;
    int viewerIndex_ = 0;
    std::unique_ptr<MovieClip> viewerClip_;
    Affine viewerFit_;
    SheetLibrary sheets_;
    Audio audio_;
    Lang lang_;
    MaskLayers masks_;
    PointerState pointer_;     // the pointer for the next logic frame (stage coordinates)
    float viewExtra_ = 0;      // widescreen: logical pixels shown left of the stage (and right of it)
    struct ScriptedTap {
        float x = 0, y = 0;
        uint64_t frame = 0;
    };
    std::vector<ScriptedTap> taps_; // DEV: --tap "x,y@frame;..." (stage coordinates, app logic frames)
    bool devDirect_ = false;   // DEV: a level test flag was given: start in the level, no menus
    std::string devGame_;      // DEV: --game <id> (or a level test flag): skip the game picker
    int customer_ = -1; // DEV: --customer N

    // What the app shows. Launcher = the port's game picker; Level = a game (its menus and levels); the others
    // are DEV views (Tab cycles through them).
    enum class Mode { Launcher, Level, BlitDemo, Viewer, Import };
    Mode mode_ = Mode::Launcher;
    std::unique_ptr<obf_9G::obf_4R> game_;
    std::unique_ptr<ImportScreen> importScreen_;
    std::unique_ptr<Launcher> launcher_;
    // The picker's music: the selected game's title track, cross-faded when the selection changes.
    std::shared_ptr<SoundChannel> menuMusic_, menuMusicOld_;
    std::string menuMusicGame_;
    int gamepadAxisX_ = 0, gamepadAxisY_ = 0; // the left stick's last direction, for menu steps (-1, 0, 1)
    float dragX_ = 0.0f, dragY_ = 0.0f; // pending camera pan from mouse/touch drags, applied in tick
    bool dragging_ = false;
    bool freeCam_ = false; // DEV: the camera stays where --cam / a room switch put it until the player moves
    Input input_;
    OptionsMenu options_{settings_, lang_, input_.touch};
    // DEV: scripted input (--input / --walk-test): actions held over logic-frame ranges; per-frame trace.
    struct ScriptedKey {
        Action action;
        int from, to;
    };
    std::vector<ScriptedKey> inputScript_;
    int scriptFrame_ = -1;
    bool trace_ = false;
    int quitAfterFrames_ = -1;

    // DEV: Enemy35 walking back and forth in the blit demo.
    double sargeX_ = 200.0;
    double sargePrevX_ = 200.0;
    int sargeDir_ = 1;
    int sargeCycle_ = 0;
};

} // namespace engine
