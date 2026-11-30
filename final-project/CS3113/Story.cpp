/**
* Author: Joseph Jiminian
* Assignment: Seven Star Rising (CS3113 final project)
* Date due: 12/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "Story.h"

// Who's who. All original characters; sprites from the Ninja Adventure pack.
static const char *HERO    = "Kai";
static const char *MASTER  = "Master Ren";
static const char *GENERAL = "Captain Sora";

static const char *HERO_FACE    = "assets/sprites/hero_face.png";
static const char *MASTER_FACE  = "assets/sprites/face_master.png";
static const char *GENERAL_FACE = "assets/sprites/face_general.png";

static const char *HERO_SHEET    = "assets/sprites/hero.png";
static const char *MASTER_SHEET  = "assets/sprites/master.png";
static const char *GENERAL_SHEET = "assets/sprites/general.png";

static const char *VALLEY_TILES    = "assets/sprites/valley_tiles.png";
static const char *WASTELAND_TILES = "assets/sprites/wasteland_tiles.png";

static constexpr int VALLEY_COLUMNS    = 8,  VALLEY_GRASS   = 0;
static constexpr int WASTELAND_COLUMNS = 12, WASTELAND_SAND = 0;

// Two characters facing each other above the dialogue box.
static constexpr Vector2 STAGE_LEFT   = { 500.0f, 330.0f };
static constexpr Vector2 STAGE_RIGHT  = { 780.0f, 330.0f };
static constexpr Vector2 STAGE_CENTRE = { 640.0f, 330.0f };

CutsceneConfig introScene()
{
    CutsceneConfig scene;
    scene.backdropTileset = VALLEY_TILES;
    scene.backdropColumns = VALLEY_COLUMNS;
    scene.backdropTile    = VALLEY_GRASS;
    scene.nextScene       = VALLEY;

    scene.actors = {
        { MASTER, MASTER_SHEET, STAGE_LEFT,  RIGHT },
        { HERO,   HERO_SHEET,   STAGE_RIGHT, LEFT  },
    };

    scene.lines = {
        { MASTER, MASTER_FACE, "Kai! Wake up. Smoke is rising over the Mountain Valley." },
        { HERO,   HERO_FACE,   "Soldiers? Out here? Nobody ever comes to the valley, Master." },
        { MASTER, MASTER_FACE, "They wear the crest of Warlord Vex. He is hunting the seven star orbs." },
        { MASTER, MASTER_FACE, "Whoever gathers all seven may make a single wish. "
                               "In his hands, that wish would doom us all." },
        { HERO,   HERO_FACE,   "Then I'll find them first." },
        { MASTER, MASTER_FACE, "Three orbs rest in this valley. Collect them and the old stone gate "
                               "to the east will open." },
        { MASTER, MASTER_FACE, "Press J to fire a ki blast. When your ki runs low, hold K to charge - "
                               "but you cannot move while you do. Now go!" },
    };

    return scene;
}

CutsceneConfig wastelandIntroScene()
{
    CutsceneConfig scene;
    scene.backdropTileset = WASTELAND_TILES;
    scene.backdropColumns = WASTELAND_COLUMNS;
    scene.backdropTile    = WASTELAND_SAND;
    scene.nextScene       = WASTELAND;

    scene.actors = {
        { HERO,    HERO_SHEET,    STAGE_LEFT,  RIGHT },
        { GENERAL, GENERAL_SHEET, STAGE_RIGHT, LEFT  },
    };

    scene.lines = {
        { GENERAL, GENERAL_FACE, "So you're the brat who scattered my soldiers in the valley." },
        { HERO,    HERO_FACE,    "They were trampling my home. Who are you?" },
        { GENERAL, GENERAL_FACE, "Captain Sora, first blade of Warlord Vex. "
                                 "Past this canyon lies his fortress." },
        { GENERAL, GENERAL_FACE, "Two more orbs are hidden in these wastes, "
                                 "and my gunners hold every pass." },
        { HERO,    HERO_FACE,    "Gunners... I'll have to keep moving and use the rocks for cover." },
        { GENERAL, GENERAL_FACE, "Ha! Cross the chasms if you can. "
                                 "Lord Vex will hold five orbs by sundown." },
    };

    return scene;
}

CutsceneConfig wastelandOutroScene()
{
    CutsceneConfig scene;
    scene.backdropTileset = WASTELAND_TILES;
    scene.backdropColumns = WASTELAND_COLUMNS;
    scene.backdropTile    = WASTELAND_SAND;
    scene.nextScene       = PLAYTEST_END;

    scene.actors = {
        { HERO, HERO_SHEET, STAGE_CENTRE, UP },
    };

    scene.lines = {
        { HERO,   HERO_FACE,   "Five orbs... and there it is. Warlord Vex's fortress." },
        { MASTER, MASTER_FACE, "(Kai, can you hear me? Your ki is shining all the way to the valley.)" },
        { MASTER, MASTER_FACE, "(Vex holds the last two orbs inside. The fortress is dark - "
                               "your ki will be your only light.)" },
        { HERO,   HERO_FACE,   "Then I'd better charge up. I'm coming, Vex." },
    };

    return scene;
}
