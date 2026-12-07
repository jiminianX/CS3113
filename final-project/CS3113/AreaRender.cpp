/**
* Author: Joseph Jiminian
* Assignment: CS3113 final project
* Date due: 12/7/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

// Area's drawing: the world (lit by the lecture 10 lighting shader in dark
// areas), then the HUD, banners and pause screen on top. Gameplay is in Area.cpp.

#include "Area.h"

/*
    ----------- WORLD -----------
*/

void Area::renderAura()
{
    Vector2 centre = mGameState.hero->getPosition();
    float   pulse  = 4.0f * sin(mTime * 14.0f);

    DrawPoly(centre, 8, 36.0f + pulse,  mTime * 90.0f,  Fade(GOLD,   0.35f));
    DrawPoly(centre, 8, 26.0f - pulse, -mTime * 120.0f, Fade(YELLOW, 0.35f));
}

void Area::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

    // In the dark, the light follows the hero (as in lecture 10).
    if (isDark())
    {
        mLighting.begin();
        mLighting.setVector2("lightPosition", mGameState.hero->getPosition());
        mLighting.setFloat("minBrightness", mConfig.ambientLight);
    }

    mGroundMap->render();
    mGameState.map->render();

    // The way out glows once the gate is open.
    if (mIsGateOpen)
    {
        for (Vector2 tile : mConfig.exitTiles)
        {
            Vector2 centre = tilePosition(tile);
            DrawRectangle((int) (centre.x - AREA_TILE_SIZE / 2.0f),
                          (int) (centre.y - AREA_TILE_SIZE / 2.0f),
                          (int) AREA_TILE_SIZE, (int) AREA_TILE_SIZE,
                          Fade(GOLD, 0.25f + 0.15f * sin(mTime * 4.0f)));
        }
    }

    for (Entity *orb   : mOrbs)    orb->render();
    for (Entity *enemy : mEnemies) enemy->render();
    if (mBoss) mBoss->render();

    if (mIsCharging) renderAura();
    mGameState.hero->render();

    for (Entity *blast : mBlasts)     blast->render();
    for (Entity *shot  : mEnemyShots) shot->render();
    for (Entity *shot  : mBossShots)  shot->render();

    mEffects.render();

    if (isDark()) mLighting.end();
}

/*
    ----------- SCREEN -----------
*/

void Area::renderHud()
{
    // Hearts (hearts.png: 5 frames, empty -> full) and lives.
    DrawRectangle(16, 16, 300, 100, Fade(BLACK, 0.6f));

    for (int i = 0; i < MAX_HEALTH; i++)
    {
        int frame = i < mHealth ? 4 : 0;
        DrawTexturePro(mHeartTexture, getUVRectangle(&mHeartTexture, frame, 1, 5),
                       { 30.0f + i * 34.0f, 26.0f, 32.0f, 32.0f }, { 0.0f, 0.0f }, 0.0f, WHITE);
    }

    DrawTexturePro(mFaceTexture,
                   { 0.0f, 0.0f, (float) mFaceTexture.width, (float) mFaceTexture.height },
                   { 204.0f, 23.0f, 38.0f, 38.0f }, { 0.0f, 0.0f }, 0.0f, WHITE);
    DrawText(("x" + std::to_string(mProgress->lives)).c_str(), 248, 34, 20, RAYWHITE);

    // Ki bar. The black tick marks the cost of one blast.
    bool  isWarningOn = mKiWarningTimer > 0.0f && (int) (mTime * 12.0f) % 2 == 0;
    Color barColour   = mIsCharging ? YELLOW : GOLD;

    DrawText("KI", 30, 76, 20, isWarningOn ? RED : RAYWHITE);
    DrawRectangle(64, 78, 200, 16, DARKGRAY);
    DrawRectangle(64, 78, (int) (200 * mKi / MAX_KI), 16, barColour);
    DrawRectangle(64 + (int) (200 * BLAST_KI_COST / MAX_KI), 78, 2, 16, BLACK);
    DrawRectangleLines(64, 78, 200, 16, isWarningOn ? RED : LIGHTGRAY);
    if (mIsCharging) DrawText("CHARGING", 272, 79, 16, YELLOW);

    // Orb counter, area name and how many orbs are left here.
    DrawRectangle(SCREEN_WIDTH - 236, 16, 220, 96, Fade(BLACK, 0.6f));
    DrawTexturePro(mOrbIcon,
                   { 0.0f, 0.0f, (float) mOrbIcon.width, (float) mOrbIcon.height },
                   { SCREEN_WIDTH - 222.0f, 26.0f, 28.0f, 28.0f }, { 0.0f, 0.0f }, 0.0f, WHITE);
    DrawText((std::to_string(mProgress->orbs) + " / " +
              std::to_string(Progress::TOTAL_ORBS)).c_str(),
             SCREEN_WIDTH - 182, 30, 24, RAYWHITE);
    DrawText(mConfig.name, SCREEN_WIDTH - 222, 66, 16, LIGHTGRAY);

    std::string status;
    Color       statusColour = GOLD;
    int         orbsLeft     = (int) mOrbs.size() - mOrbsHere;

    if (mBoss && !mBoss->isDefeated()) { status = "Defeat Warlord Vex!";  statusColour = ORANGE; }
    else if (orbsLeft > 0)             { status = std::to_string(orbsLeft) + " orb(s) left here"; }
    else                               { status = "Gate open!";           statusColour = GREEN;  }
    DrawText(status.c_str(), SCREEN_WIDTH - 222, 88, 16, statusColour);

    if (mBoss) mBoss->renderHealthBar();
}

void Area::renderMessages()
{
    if (mBannerTimer > 0.0f)
    {
        float alpha = mBannerTimer < 0.5f ? mBannerTimer / 0.5f : 1.0f;
        DrawRectangle(200, 132, 880, 52, Fade(BLACK, 0.6f * alpha));
        DrawText(mBanner.c_str(), 220, 144, 28, Fade(GOLD, alpha));
    }

    // The controls reminder sits where the boss's health bar goes, so the
    // throne room skips it.
    if (mTime < HINT_TIME && mBoss == nullptr)
    {
        float alpha = HINT_TIME - mTime < 2.0f ? (HINT_TIME - mTime) / 2.0f : 1.0f;
        DrawRectangle(250, SCREEN_HEIGHT - 52, 780, 34, Fade(BLACK, 0.6f * alpha));
        DrawText("WASD / Arrows: move    J / Space: ki blast    Hold K: charge ki    P: pause",
                 266, SCREEN_HEIGHT - 43, 16, Fade(RAYWHITE, alpha));
    }
}

void Area::renderPause()
{
    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.6f));
    DrawText("PAUSED", SCREEN_WIDTH / 2 - MeasureText("PAUSED", 64) / 2, 260, 64, GOLD);

    const char *help = "P: resume      Q: quit";
    DrawText(help, SCREEN_WIDTH / 2 - MeasureText(help, 24) / 2, 350, 24, RAYWHITE);
}

void Area::renderUI()
{
    renderHud();
    renderMessages();
    if (mIsPaused) renderPause();
}
