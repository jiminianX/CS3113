/**
* Author: Joseph Jiminian
* Assignment: CS3113 final project
* Date due: 12/7/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "Area.h"
#include "Audio.h"

/*
    ----------- BOSS -----------
*/

void Area::updateBoss(float deltaTime)
{
    if (mBoss == nullptr || mBoss->isDefeated()) return;

    mBoss->update(deltaTime, mGameState.hero, mGameState.map);

    if (mBoss->takeJustEnraged())
    {
        showBanner("Vex is enraged! He's calling for his scouts!");
        shakeCamera(0.4f);
    }

    Vector2 bossPosition = mBoss->getBody()->getPosition();
    bool    hasFired     = false;

    for (Vector2 direction : mBoss->takeShotRequests())
    {
        Vector2 spawnAt = Vector2Add(bossPosition, Vector2Scale(direction, BOSS_SHOT_OFFSET));
        if (fireShot(mBossShots, spawnAt, direction, BOSS_SHOT_LIFETIME)) hasFired = true;
    }
    if (hasFired) playSound(SFX_BOSS_SHOT);

    int summons = mBoss->takeSummonRequests();
    if (summons > 0) summonScouts(summons);
}

// Scouts appear on either side of Vex, already chasing the hero.
void Area::summonScouts(int count)
{
    int room   = MAX_SUMMONED - countActiveScouts();
    int toCall = count < room ? count : room;
    if (toCall <= 0) return;

    Vector2 bossPosition = mBoss->getBody()->getPosition();

    for (int i = 0; i < toCall; i++)
    {
        float   angle    = mTime + i * PI;
        Vector2 offset   = { cos(angle) * SUMMON_DISTANCE, sin(angle) * SUMMON_DISTANCE };
        Vector2 position = Vector2Add(bossPosition, offset);

        // Bring back a defeated scout if there is one, so nothing new loads mid-fight.
        Entity *scout = nullptr;
        for (Entity *enemy : mEnemies)
            if (!enemy->isActive() && enemy->getAIType() == FOLLOWER) { scout = enemy; break; }

        if (scout == nullptr)
        {
            scout = makeScout(position, FOLLOWING);
            mEnemies.push_back(scout);
        }

        scout->setPosition(position);
        scout->setHealth(SCOUT_HEALTH);
        scout->setKnockback({ 0.0f, 0.0f });
        scout->setAIState(FOLLOWING);
        scout->activate();
        mEffects.spawn(SMOKE_PUFF, position, SMOKE_SIZE);
    }

    playSound(SFX_BOSS_SUMMON);
}

int Area::countActiveScouts() const
{
    int count = 0;
    for (Entity *enemy : mEnemies)
        if (enemy->isActive() && enemy->getAIType() == FOLLOWER) count++;
    return count;
}

// Vex falls: explosions, his scouts vanish, and he drops the last star orb.
void Area::defeatBoss()
{
    Vector2 at = mBoss->getBody()->getPosition();

    const Vector2 BLAST_OFFSETS[] = { { 0, 0 }, { -44, -30 }, { 40, -24 }, { -30, 38 }, { 36, 42 } };
    const float   BLAST_SIZES[]   = { 170.0f, 110.0f, 110.0f, 96.0f, 96.0f };
    for (int i = 0; i < 5; i++)
        mEffects.spawn(EXPLOSION, Vector2Add(at, BLAST_OFFSETS[i]), BLAST_SIZES[i]);

    for (Entity *enemy : mEnemies)
    {
        if (!enemy->isActive()) continue;
        mEffects.spawn(SMOKE_PUFF, enemy->getPosition(), SMOKE_SIZE);
        enemy->deactivate();
    }
    for (Entity *shot : mBossShots) shot->deactivate();

    Entity *orb = new Entity(at, { 42.0f, 42.0f }, "assets/sprites/orb.png", ORB);
    orb->setColliderDimensions({ 30.0f, 30.0f });
    orb->setBobHeight(4.0f);
    mOrbs.push_back(orb);

    shakeCamera(BOSS_DOWN_SHAKE_TIME);
    playSound(SFX_BOSS_DOWN);
    showBanner("Warlord Vex is defeated! Take the last star orb!");
}
