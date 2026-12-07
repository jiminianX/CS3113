/**
* Author: Joseph Jiminian
* Assignment: Seven Star Rising (CS3113 final project)
* Date due: 12/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "CS3113/Audio.h"
#include "CS3113/EndScreen.h"
#include "CS3113/Fortress.h"
#include "CS3113/Menu.h"
#include "CS3113/Story.h"
#include "CS3113/ThroneRoom.h"
#include "CS3113/Valley.h"
#include "CS3113/Wasteland.h"

// Global Constants
constexpr int FPS = 120;

constexpr Vector2 ORIGIN = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 };

constexpr float FIXED_TIMESTEP = 1.0f / 60.0f;

constexpr float SHAKE_PIXELS     = 9.0f;  // how far the camera jumps at full shake
constexpr float FULL_SHAKE_AFTER = 0.3f;  // seconds of shake left for the full jump
constexpr float SHAKE_SPEED      = 70.0f; // how fast it wobbles back and forth

// The track each scene plays. Scenes next to each other that share a track
// (an ending and the victory screen) keep it going without restarting.
std::map<SceneID, const char *> SCENE_MUSIC = {
    { MENU,            "assets/audio/music_menu.ogg"      },
    { INTRO,           "assets/audio/music_story.ogg"     },
    { VALLEY,          "assets/audio/music_valley.ogg"    },
    { WASTELAND_INTRO, "assets/audio/music_story.ogg"     },
    { WASTELAND,       "assets/audio/music_wasteland.ogg" },
    { FORTRESS_INTRO,  "assets/audio/music_story.ogg"     },
    { FORTRESS,        "assets/audio/music_fortress.ogg"  },
    { BOSS_INTRO,      "assets/audio/music_fortress.ogg"  },
    { THRONE_ROOM,     "assets/audio/music_boss.ogg"      },
    { ENDING,          "assets/audio/music_victory.ogg"   },
    { VICTORY,         "assets/audio/music_victory.ogg"   },
    { GAME_OVER,       "assets/audio/music_game_over.ogg" },
};

// Global Variables
AppStatus gAppStatus   = RUNNING;
float gPreviousTicks   = 0.0f,
      gTimeAccumulator = 0.0f;

Scene                     *gCurrentScene = nullptr;
std::map<SceneID, Scene *> gLevels       = {};

Camera2D gCamera = { 0 };

Progress gProgress; // lives and orbs, carried between areas

// Function Declarations
void switchToScene(SceneID id);
void keepCameraInsideMap();
void initialise();
void processInput();
void update();
void render();
void shutdown();

void switchToScene(SceneID id)
{
    if (gCurrentScene) gCurrentScene->shutdown();
    gCurrentScene = gLevels[id];
    gCurrentScene->initialise();

    playMusic(SCENE_MUSIC[id]);

    // Menu screens have no hero, so the camera just looks at the screen.
    if (gCurrentScene->getState().hero)
    {
        gCamera.target = gCurrentScene->getState().hero->getPosition();
        keepCameraInsideMap();
    }
    else gCamera.target = ORIGIN;
}

// Stops the camera from showing anything past the edges of the map.
void keepCameraInsideMap()
{
    Map *map = gCurrentScene->getState().map;
    if (map == nullptr) return;

    float minX = map->getLeftBoundary()   + SCREEN_WIDTH  / 2.0f;
    float maxX = map->getRightBoundary()  - SCREEN_WIDTH  / 2.0f;
    float minY = map->getTopBoundary()    + SCREEN_HEIGHT / 2.0f;
    float maxY = map->getBottomBoundary() - SCREEN_HEIGHT / 2.0f;

    if (gCamera.target.x < minX) gCamera.target.x = minX;
    if (gCamera.target.x > maxX) gCamera.target.x = maxX;
    if (gCamera.target.y < minY) gCamera.target.y = minY;
    if (gCamera.target.y > maxY) gCamera.target.y = maxY;
}

void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Seven Star Rising");
    InitAudioDevice();
    loadAudio();

    gLevels[MENU]            = new Menu(ORIGIN, "#141B33", &gProgress);
    gLevels[INTRO]           = new Cutscene(introScene(),          "#10200F");
    gLevels[VALLEY]          = new Valley(&gProgress);
    gLevels[WASTELAND_INTRO] = new Cutscene(wastelandIntroScene(), "#2A1A10");
    gLevels[WASTELAND]       = new Wasteland(&gProgress);
    gLevels[FORTRESS_INTRO]  = new Cutscene(fortressIntroScene(),  "#2A1A10");
    gLevels[FORTRESS]        = new Fortress(&gProgress);
    gLevels[BOSS_INTRO]      = new Cutscene(bossIntroScene(),      "#0B0D12");
    gLevels[THRONE_ROOM]     = new ThroneRoom(&gProgress);
    gLevels[ENDING]          = new Cutscene(endingScene(),         "#10200F");
    gLevels[VICTORY]         = new EndScreen(
        ORIGIN, "#1E1433", "VICTORY!",
        "The seven stars rise over the valley once more. Thanks for playing!", GOLD
    );
    gLevels[GAME_OVER]       = new EndScreen(
        ORIGIN, "#3A1220", "GAME OVER",
        "The warlord gathers the orbs and makes his wish.", RED
    );

    gCamera.offset   = ORIGIN;
    gCamera.rotation = 0.0f;
    gCamera.zoom     = 1.0f;

    switchToScene(MENU);

    SetTargetFPS(FPS);
}

// Number keys jump straight to an area from any screen, for playtesting,
// with the orbs you would have found by then.
struct LevelShortcut
{
    KeyboardKey key;
    SceneID     scene;
    int         orbs;
};

const LevelShortcut LEVEL_SHORTCUTS[] = {
    { KEY_ONE,   VALLEY,      0 },
    { KEY_TWO,   WASTELAND,   3 },
    { KEY_THREE, FORTRESS,    5 },
    { KEY_FOUR,  THRONE_ROOM, 6 },
};

// True if a number key was pressed and the game jumped to that area.
bool switchLevelOnKeyPress()
{
    for (const LevelShortcut &shortcut : LEVEL_SHORTCUTS)
    {
        if (!IsKeyPressed(shortcut.key)) continue;

        gProgress.reset();
        gProgress.orbs = shortcut.orbs;
        switchToScene(shortcut.scene);
        playSound(SFX_ACCEPT);
        return true;
    }
    return false;
}

void processInput()
{
    if (IsKeyPressed(KEY_Q) || WindowShouldClose()) gAppStatus = TERMINATED;

    if (switchLevelOnKeyPress()) return;

    gCurrentScene->processInput();
}

void update()
{
    float ticks     = (float) GetTime();
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks  = ticks;

    deltaTime += gTimeAccumulator;

    if (deltaTime < FIXED_TIMESTEP)
    {
        gTimeAccumulator = deltaTime;
        return;
    }

    while (deltaTime >= FIXED_TIMESTEP)
    {
        gCurrentScene->update(FIXED_TIMESTEP);

        if (gCurrentScene->getState().hero)
        {
            Vector2 cameraTarget = gCurrentScene->getState().hero->getPosition();
            panCamera(&gCamera, &cameraTarget);
            keepCameraInsideMap();
        }

        deltaTime -= FIXED_TIMESTEP;

        // The scene is done; don't keep simulating it before the switch.
        if (gCurrentScene->getState().nextSceneID != NO_SCENE) break;
    }

    gTimeAccumulator = deltaTime;
}

// A copy of the camera, wobbled a few pixels while the scene wants it shaking.
Camera2D shakenCamera()
{
    Camera2D camera = gCamera;
    float    shake  = gCurrentScene->getState().cameraShake;
    if (shake <= 0.0f) return camera;

    float strength = SHAKE_PIXELS * (shake < FULL_SHAKE_AFTER ? shake / FULL_SHAKE_AFTER : 1.0f);
    float time = (float) GetTime();
    camera.offset.x += sin(time * SHAKE_SPEED)        * strength;
    camera.offset.y += cos(time * SHAKE_SPEED * 1.3f) * strength;
    return camera;
}

void render()
{
    BeginDrawing();

    BeginMode2D(shakenCamera());
    gCurrentScene->render();
    EndMode2D();

    gCurrentScene->renderUI();

    EndDrawing();
}

void shutdown()
{
    for (std::pair<const SceneID, Scene *> &entry : gLevels)
        delete entry.second;
    gLevels.clear();

    unloadAudio();
    CloseAudioDevice();
    CloseWindow();
}

int main(void)
{
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();
        updateAudio();

        if (gCurrentScene->getState().nextSceneID != NO_SCENE)
            switchToScene(gCurrentScene->getState().nextSceneID);

        render();
    }

    shutdown();

    return 0;
}
