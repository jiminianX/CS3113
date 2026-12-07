/**
* Author: Joseph Jiminian
* Assignment: CS3113 final project
* Date due: 12/7/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "Boss.h"

// The sheet is one row of 6 walking frames, always facing the camera.
static const std::vector<int> WALK_FRAMES = { 0, 1, 2, 3, 4, 5 };

static const std::map<Direction, std::vector<int>> VEX_ATLAS = {
    { DOWN, WALK_FRAMES }, { UP, WALK_FRAMES }, { LEFT, WALK_FRAMES }, { RIGHT, WALK_FRAMES },
};

static const Color WINDUP_TINT = { 255, 170, 80, 255 };

Boss::Boss(Vector2 position)
    : mBody{ new Entity(position, { WIDTH, HEIGHT }, "assets/sprites/vex.png",
                        ATLAS, { 1, FRAME_COUNT }, VEX_ATLAS, BOSS) },
      mAttackTimer{ FIRST_ATTACK_DELAY }
{
    mBody->setColliderDimensions({ 80.0f, 96.0f }); // his body, not his swords
    mBody->setSpeed(WALK_SPEED);
    mBody->setHealth(MAX_HEALTH);
    mBody->setFrameSpeed(10);
}

Boss::~Boss() { delete mBody; }

void Boss::update(float deltaTime, Entity *hero, Map *map)
{
    if (isDefeated()) return;

    mAttackTimer -= deltaTime;

    // He stands still and glows while winding up an attack.
    mBody->setTint(isWindingUp() ? WINDUP_TINT : WHITE);
    if (isWindingUp()) mBody->resetMovement();
    else               walkTowards(hero->getPosition());

    if (mAttackTimer <= 0.0f) attack(hero->getPosition());

    mBody->update(deltaTime, nullptr, map);
}

void Boss::walkTowards(Vector2 target)
{
    Vector2 offset = Vector2Subtract(target, mBody->getPosition());

    if (GetLength(offset) < KEEP_DISTANCE)
    {
        mBody->resetMovement();
        return;
    }

    Normalise(&offset);
    mBody->setMovement(offset);
}

void Boss::attack(Vector2 target)
{
    Vector2 aim = Vector2Subtract(target, mBody->getPosition());
    if (GetLength(aim) == 0.0f) aim = { 0.0f, 1.0f };
    Normalise(&aim);

    mAttackCount++;

    if (!mIsEnraged)
    {
        // Fan, ring, fan, ring...
        if (mAttackCount % 2 == 1) fireSpread(aim, SPREAD_SHOTS);
        else                       fireRing(RING_SHOTS, 0.0f);
    }
    else
    {
        // Fan, ring, then a ring and two scouts.
        switch (mAttackCount % 3)
        {
        case 1:  fireSpread(aim, ENRAGED_SPREAD);                 break;
        case 2:  fireRing(ENRAGED_RING_SHOTS, 0.0f);              break;
        default:
            fireRing(ENRAGED_RING_SHOTS, PI / ENRAGED_RING_SHOTS); // the gaps of the last ring
            mSummonRequests += SUMMON_COUNT;
            break;
        }
    }

    mAttackTimer = mIsEnraged ? ENRAGED_INTERVAL : ATTACK_INTERVAL;
}

// `count` shots centred on `aim`, SPREAD_ANGLE apart. Each shot is `aim`
// rotated by its angle (the rotation formula from the transformations lecture).
void Boss::fireSpread(Vector2 aim, int count)
{
    float firstAngle = -SPREAD_ANGLE * (count - 1) / 2.0f;

    for (int i = 0; i < count; i++)
    {
        float angle = firstAngle + i * SPREAD_ANGLE;
        mShotRequests.push_back({ aim.x * cos(angle) - aim.y * sin(angle),
                                  aim.x * sin(angle) + aim.y * cos(angle) });
    }
}

// `count` shots spread evenly all the way around.
void Boss::fireRing(int count, float offsetAngle)
{
    for (int i = 0; i < count; i++)
    {
        float angle = offsetAngle + i * 2.0f * PI / count;
        mShotRequests.push_back({ cos(angle), sin(angle) });
    }
}

void Boss::takeHit()
{
    mBody->takeDamage(1);
    mBody->flashRed(0.12f);

    if (!mIsEnraged && mBody->getHealth() <= MAX_HEALTH / 2)
    {
        mIsEnraged      = true;
        mHasJustEnraged = true;
        mBody->setSpeed(ENRAGED_SPEED);
    }
}

bool Boss::takeJustEnraged()
{
    bool hasJustEnraged = mHasJustEnraged;
    mHasJustEnraged     = false;
    return hasJustEnraged;
}

int Boss::takeSummonRequests()
{
    int requests    = mSummonRequests;
    mSummonRequests = 0;
    return requests;
}

std::vector<Vector2> Boss::takeShotRequests()
{
    std::vector<Vector2> requests = mShotRequests;
    mShotRequests.clear();
    return requests;
}

void Boss::render() const
{
    if (isDefeated()) return;

    mBody->render();
}

void Boss::renderHealthBar() const
{
    if (isDefeated()) return;

    float x = (SCREEN_WIDTH - HEALTH_BAR_WIDTH) / 2.0f;
    float y = SCREEN_HEIGHT - 64.0f;
    float healthRatio = (float) mBody->getHealth() / MAX_HEALTH;

    DrawRectangle((int) x - 12, (int) y - 30, (int) HEALTH_BAR_WIDTH + 24, 62, Fade(BLACK, 0.65f));
    DrawText(mIsEnraged ? "WARLORD VEX  (ENRAGED)" : "WARLORD VEX",
             (int) x, (int) y - 24, 20, mIsEnraged ? ORANGE : RAYWHITE);
    DrawRectangle((int) x, (int) y, (int) HEALTH_BAR_WIDTH, 18, DARKGRAY);
    DrawRectangle((int) x, (int) y, (int) (HEALTH_BAR_WIDTH * healthRatio), 18,
                  mIsEnraged ? ORANGE : RED);
    DrawRectangleLines((int) x, (int) y, (int) HEALTH_BAR_WIDTH, 18, LIGHTGRAY);
}
