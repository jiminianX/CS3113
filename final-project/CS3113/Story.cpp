/**
* Author: Joseph Jiminian
* Assignment: CS3113 final project
* Date due: 12/7/2026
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
static const char *VEX     = "Warlord Vex";

static const char *HERO_FACE    = "assets/sprites/hero_face.png";
static const char *MASTER_FACE  = "assets/sprites/face_master.png";
static const char *GENERAL_FACE = "assets/sprites/face_general.png";
static const char *VEX_FACE     = "assets/sprites/face_vex.png";

static const char *HERO_SHEET    = "assets/sprites/hero.png";
static const char *MASTER_SHEET  = "assets/sprites/master.png";
static const char *GENERAL_SHEET = "assets/sprites/general.png";
static const char *VEX_SHEET     = "assets/sprites/vex.png"; // 6 wide frames in one row

static const char *VALLEY_TILES    = "assets/sprites/valley_tiles.png";
static const char *WASTELAND_TILES = "assets/sprites/wasteland_tiles.png";
static const char *FORTRESS_TILES  = "assets/sprites/fortress_tiles.png";

static constexpr int VALLEY_COLUMNS    = 8,  VALLEY_GRASS   = 0;
static constexpr int WASTELAND_COLUMNS = 12, WASTELAND_SAND = 0;
static constexpr int FORTRESS_COLUMNS  = 12, FORTRESS_BRICK = 3;

static constexpr int   VEX_COLUMNS = 6, VEX_ROWS = 1;
static constexpr float VEX_SIZE    = 160.0f; // a head taller than everyone else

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

CutsceneConfig fortressIntroScene()
{
    CutsceneConfig scene;
    scene.backdropTileset = WASTELAND_TILES;
    scene.backdropColumns = WASTELAND_COLUMNS;
    scene.backdropTile    = WASTELAND_SAND;
    scene.nextScene       = FORTRESS;

    scene.actors = {
        { HERO, HERO_SHEET, STAGE_CENTRE, UP },
    };

    scene.lines = {
        { HERO,   HERO_FACE,   "Five orbs... and there it is. Warlord Vex's fortress." },
        { MASTER, MASTER_FACE, "(Kai, can you hear me? Your ki is shining all the way to the valley.)" },
        { MASTER, MASTER_FACE, "(Vex holds the last two orbs inside. The fortress is dark - "
                               "your ki will be your only light.)" },
        { MASTER, MASTER_FACE, "(His soldiers know those halls far better than you. Watch the "
                               "shadows, and keep your ki charged.)" },
        { HERO,   HERO_FACE,   "Then I'd better be ready. I'm coming, Vex." },
    };

    return scene;
}

CutsceneConfig bossIntroScene()
{
    CutsceneConfig scene;
    scene.backdropTileset = FORTRESS_TILES;
    scene.backdropColumns = FORTRESS_COLUMNS;
    scene.backdropTile    = FORTRESS_BRICK;
    scene.nextScene       = THRONE_ROOM;

    scene.actors = {
        { HERO, HERO_SHEET, STAGE_LEFT,  RIGHT },
        { VEX,  VEX_SHEET,  STAGE_RIGHT, DOWN, VEX_COLUMNS, VEX_ROWS, VEX_SIZE },
    };

    scene.lines = {
        { VEX,    VEX_FACE,    "So the valley brat crawled all the way to my throne." },
        { VEX,    VEX_FACE,    "Six star orbs... how kind of you to carry them to my door." },
        { HERO,   HERO_FACE,   "Your army is scattered, Vex. Hand over the seventh orb." },
        { VEX,    VEX_FACE,    "The seventh orb is mine. Take yours from your ashes - "
                               "and tonight I make my wish!" },
        { MASTER, MASTER_FACE, "(Kai! His flames break on stone. Hide behind the pillars, and "
                               "strike while he glows to gather his power.)" },
        { HERO,   HERO_FACE,   "Let's finish this." },
    };

    return scene;
}

CutsceneConfig endingScene()
{
    CutsceneConfig scene;
    scene.backdropTileset = VALLEY_TILES;
    scene.backdropColumns = VALLEY_COLUMNS;
    scene.backdropTile    = VALLEY_GRASS;
    scene.nextScene       = VICTORY;

    scene.actors = {
        { MASTER, MASTER_SHEET, STAGE_LEFT,  RIGHT },
        { HERO,   HERO_SHEET,   STAGE_RIGHT, LEFT  },
    };

    scene.lines = {
        { MASTER, MASTER_FACE, "Kai... all seven star orbs. You did it." },
        { HERO,   HERO_FACE,   "Vex's soldiers ran the moment he fell. The valley is safe, Master." },
        { MASTER, MASTER_FACE, "Seven orbs, one wish. Choose with care." },
        { HERO,   HERO_FACE,   "Then I wish for the land Vex burned to grow green again - "
                               "and for the orbs to scatter, so no warlord can ever gather them." },
        { MASTER, MASTER_FACE, "A wise wish. Look up, Kai. The seven stars are rising." },
    };

    return scene;
}
