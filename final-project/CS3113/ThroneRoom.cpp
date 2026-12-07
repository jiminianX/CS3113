/**
* Author: Joseph Jiminian
* Assignment: Seven Star Rising (CS3113 final project)
* Date due: 12/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "ThroneRoom.h"

/*
    Tiles come from assets/sprites/fortress_tiles.png, cut from the Ninja
    Adventure tilesets: 1-2 stone floor, 3 carved floor, 4-5 dark brick
    carpet, 6 wall, 7 wall base, 8 brazier, 9 brick pillar, 10 orb
    pedestal, 11 spikes (unused), 12 iron gate.
*/
static constexpr int          WIDTH           = 28,
                              HEIGHT          = 18,
                              TILESET_COLUMNS = 12;
static constexpr float        DARKNESS        = 0.35f; // brightness far from the hero's light
static constexpr const char  *BG_COLOUR       = "#0B0D12";

static const unsigned int GROUND_DATA[WIDTH * HEIGHT] = {
     1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  5,  4,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,
     1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  4,  5,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,
     1,  1,  2,  1,  1,  1,  1,  2,  1,  1,  1,  1,  2,  5,  4,  1,  1,  2,  1,  1,  1,  1,  2,  1,  1,  1,  1,  1,
     1,  1,  1,  2,  1,  1,  1,  1,  3,  3,  3,  3,  3,  4,  5,  3,  3,  3,  3,  3,  1,  1,  1,  2,  1,  1,  1,  1,
     1,  1,  1,  1,  2,  1,  1,  1,  3,  3,  3,  3,  3,  5,  4,  3,  3,  3,  3,  3,  1,  1,  1,  1,  2,  1,  1,  1,
     1,  1,  1,  1,  1,  2,  1,  1,  3,  3,  3,  3,  3,  4,  5,  3,  3,  3,  3,  3,  2,  1,  1,  1,  1,  2,  1,  1,
     1,  2,  1,  1,  1,  1,  2,  1,  3,  3,  3,  3,  3,  5,  4,  3,  3,  3,  3,  3,  1,  2,  1,  1,  1,  1,  2,  1,
     1,  1,  2,  1,  1,  1,  1,  2,  3,  3,  3,  3,  3,  4,  5,  3,  3,  3,  3,  3,  1,  1,  2,  1,  1,  1,  1,  1,
     1,  1,  1,  2,  1,  1,  1,  1,  2,  1,  1,  1,  1,  5,  4,  1,  1,  1,  2,  1,  1,  1,  1,  2,  1,  1,  1,  1,
     1,  1,  1,  1,  2,  1,  1,  1,  1,  2,  1,  1,  1,  4,  5,  1,  1,  1,  1,  2,  1,  1,  1,  1,  2,  1,  1,  1,
     1,  1,  1,  1,  1,  2,  1,  1,  1,  1,  2,  1,  1,  5,  4,  2,  1,  1,  1,  1,  2,  1,  1,  1,  1,  2,  1,  1,
     1,  2,  1,  1,  1,  1,  2,  1,  1,  1,  1,  2,  1,  4,  5,  1,  2,  1,  1,  1,  1,  2,  1,  1,  1,  1,  2,  1,
     1,  1,  2,  1,  1,  1,  1,  2,  1,  1,  1,  1,  2,  5,  4,  1,  1,  2,  1,  1,  1,  1,  2,  1,  1,  1,  1,  1,
     1,  1,  1,  2,  1,  1,  1,  1,  2,  1,  1,  1,  1,  4,  5,  1,  1,  1,  2,  1,  1,  1,  1,  2,  1,  1,  1,  1,
     1,  1,  1,  1,  2,  1,  1,  1,  1,  2,  1,  1,  1,  5,  4,  1,  1,  1,  1,  2,  1,  1,  1,  1,  2,  1,  1,  1,
     1,  1,  1,  1,  1,  2,  1,  1,  1,  1,  2,  1,  1,  4,  5,  2,  1,  1,  1,  1,  2,  1,  1,  1,  1,  2,  1,  1,
     1,  2,  1,  1,  1,  1,  2,  1,  1,  1,  1,  2,  1,  5,  4,  1,  2,  1,  1,  1,  1,  2,  1,  1,  1,  1,  2,  1,
     1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,
};

static const unsigned int SOLID_DATA[WIDTH * HEIGHT] = {
     6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  0,  0,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,
     6,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7, 12, 12,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  6,
     6,  0,  0,  0,  0,  0, 10,  0,  0,  0,  0,  8,  0,  0,  0,  0,  8,  0,  0,  0,  0, 10,  0,  0,  0,  0,  0,  6,
     6,  8,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  8,  6,
     6,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  6,
     6,  0,  0,  0,  0,  9,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  9,  0,  0,  0,  0,  6,
     6,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  6,
     6,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  6,
     6,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  6,
     6,  8,  0,  0,  0,  0,  0,  0,  0,  9,  0,  0,  0,  0,  0,  0,  0,  0,  9,  0,  0,  0,  0,  0,  0,  0,  8,  6,
     6,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  6,
     6,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  6,
     6,  0,  0,  0,  0,  9,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  9,  0,  0,  0,  0,  6,
     6,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  6,
     6,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  6,
     6,  8,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  8,  6,
     6,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  6,
     6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,
};

static AreaConfig makeConfig()
{
    AreaConfig config;
    config.name           = "Throne Room";
    config.startBanner    = "Warlord Vex! Hide behind the pillars from his fireballs";
    config.gateBanner     = "All seven star orbs! The gate behind the throne is open!";
    config.tilesetPath    = "assets/sprites/fortress_tiles.png";
    config.tilesetColumns = TILESET_COLUMNS;
    config.width          = WIDTH;
    config.height         = HEIGHT;
    config.groundData     = GROUND_DATA;
    config.solidData      = SOLID_DATA;
    config.heroTile       = { 13, 13 };

    // No orbs to find here: Vex drops the last one when he falls.
    config.gateTiles = { { 13, 1 }, { 14, 1 } };
    config.exitTiles = { { 13, 0 }, { 14, 0 } };
    config.nextScene = ENDING;

    config.ambientLight = DARKNESS;
    config.hasBoss      = true;
    config.bossTile     = { 13, 6 };
    return config;
}

ThroneRoom::ThroneRoom(Progress *progress) : Area{ makeConfig(), progress, BG_COLOUR } {}
