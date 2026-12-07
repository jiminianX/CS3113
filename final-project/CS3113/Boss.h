/**
* Author: Joseph Jiminian
* Assignment: CS3113 final project
* Date due: 12/7/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#ifndef BOSS_H
#define BOSS_H

#include "Entity.h"

// Warlord Vex, the final boss (the pack's Giant Red Samurai, 96x48 frames).
//
// He stomps after the hero and attacks on a timer: he glows orange for a
// moment (the wind-up, so you can see it coming), then throws a fan of
// fireballs at you or a ring of them in every direction. At half health he
// becomes enraged: faster, more fireballs, and every third attack he calls
// scouts to help.
//
// The boss only decides what to do. The area fires the shots and spawns the
// scouts, so it can reuse its own projectiles and enemy code.
class Boss
{
private:
    Entity *mBody;

    float mAttackTimer;
    int   mAttackCount     = 0;
    bool  mIsEnraged       = false;
    bool  mHasJustEnraged  = false;
    int   mSummonRequests  = 0;

    std::vector<Vector2> mShotRequests; // directions to fire this step

    void walkTowards(Vector2 target);
    void attack(Vector2 target);
    void fireSpread(Vector2 aim, int count);
    void fireRing(int count, float offsetAngle);

public:
    static constexpr int   MAX_HEALTH         = 36,
                           WALK_SPEED         = 55,
                           ENRAGED_SPEED      = 90,
                           SPREAD_SHOTS       = 3,
                           ENRAGED_SPREAD     = 5,
                           RING_SHOTS         = 10,
                           ENRAGED_RING_SHOTS = 14,
                           SUMMON_COUNT       = 2,
                           FRAME_COUNT        = 6;

    static constexpr float WIDTH              = 240.0f, // 96x48 frames at 2.5x
                           HEIGHT             = 120.0f,
                           FIRST_ATTACK_DELAY = 2.5f,
                           ATTACK_INTERVAL    = 2.2f,
                           ENRAGED_INTERVAL   = 1.5f,
                           WINDUP_TIME        = 0.55f,
                           SPREAD_ANGLE       = 0.28f,  // radians between shots in a fan
                           KEEP_DISTANCE      = 90.0f,  // stops walking when this close
                           HEALTH_BAR_WIDTH   = 560.0f;

    Boss(Vector2 position);
    ~Boss();

    void update(float deltaTime, Entity *hero, Map *map);
    void takeHit();

    bool isDefeated()      const { return !mBody->isActive(); }
    bool isEnraged()       const { return mIsEnraged;         }
    bool isWindingUp()     const { return mAttackTimer < WINDUP_TIME; }
    Entity *getBody()      const { return mBody;              }

    // Each of these hands over what built up this step and clears it.
    bool                 takeJustEnraged();
    int                  takeSummonRequests();
    std::vector<Vector2> takeShotRequests();

    void render() const;
    void renderHealthBar() const; // on the screen, not in the world
};

#endif // BOSS_H
