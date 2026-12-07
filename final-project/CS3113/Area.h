/**
* Author: Joseph Jiminian
* Assignment: CS3113 final project
* Date due: 12/7/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#ifndef AREA_H
#define AREA_H

#include "Boss.h"
#include "Effects.h"
#include "Progress.h"
#include "Scene.h"
#include "ShaderProgram.h"

constexpr float AREA_TILE_SIZE = 48.0f; // 16 px pack tiles drawn at 3x

struct SoldierSpawn
{
    Vector2 tile;
    Vector2 patrolAxis; // { 1, 0 } walks left-right, { 0, 1 } walks up-down
};

// Everything that makes one area different from another. Valley, Wasteland,
// Fortress and ThroneRoom each fill one of these in; Area runs the gameplay.
struct AreaConfig
{
    const char *name;
    const char *startBanner;
    const char *gateBanner;
    const char *tilesetPath;
    int         tilesetColumns;

    int                 width, height;     // in tiles
    const unsigned int *groundData;        // drawn only
    const unsigned int *solidData;         // drawn and blocks movement

    Vector2                   heroTile;    // { column, row }
    std::vector<SoldierSpawn> soldiers;
    std::vector<Vector2>      scouts;
    std::vector<Vector2>      gunners;
    std::vector<Vector2>      orbs;
    std::vector<Vector2>      gateTiles;
    std::vector<Vector2>      exitTiles;

    SceneID nextScene;

    // Below 1 the area is dark: the lighting shader (lecture 10) lights the
    // hero, and everything else fades down to this brightness.
    float ambientLight = 1.0f;

    // The throne room: Warlord Vex drops the last orb when he falls.
    bool    hasBoss  = false;
    Vector2 bossTile = { 0.0f, 0.0f };
};

// A playable area: hero, enemies, ki blasts, orbs, a gate and the HUD.
// Gameplay is in Area.cpp, drawing in AreaRender.cpp.
class Area : public Scene
{
private:
    AreaConfig mConfig;
    Progress  *mProgress;

    // Copies of the config's map data, so opening the gate never changes
    // the original and every new run starts with the gate shut.
    std::vector<unsigned int> mGroundData;
    std::vector<unsigned int> mSolidData;

    Map                  *mGroundMap = nullptr;
    Boss                 *mBoss      = nullptr; // only in the throne room
    std::vector<Entity *> mEnemies;      // soldiers, scouts, gunners, then summoned scouts
    std::vector<Entity *> mOrbs;
    std::vector<Entity *> mBlasts;       // the hero's, reused: ACTIVE / INACTIVE
    std::vector<Entity *> mEnemyShots;   // the gunners', reused the same way
    std::vector<Entity *> mBossShots;    // Vex's fireballs

    Effects       mEffects;
    ShaderProgram mLighting;

    Texture2D mHeartTexture = {};
    Texture2D mFaceTexture  = {};
    Texture2D mOrbIcon      = {};

    int   mHealth        = 0;
    int   mOrbsHere      = 0; // collected in this area
    float mKi            = 0.0f;
    bool  mIsCharging    = false;
    bool  mIsGateOpen    = false;
    bool  mIsPaused      = false;

    float       mTime           = 0.0f;
    float       mBlastCooldown  = 0.0f;
    float       mKiWarningTimer = 0.0f;
    float       mBannerTimer    = 0.0f;
    std::string mBanner;

    /* ----- setup (Area.cpp) ----- */
    Vector2 tilePosition(Vector2 tile) const;
    Entity *makeCharacter(Vector2 position, const char *texture, int speed, int health,
                          AIType aiType, AIState aiState) const;
    Entity *makeScout(Vector2 position, AIState aiState) const;
    Entity *makeProjectile(const char *texture, int speed, Color tint) const;
    void    spawnEnemies();

    /* ----- gameplay (Area.cpp) ----- */
    void    showBanner(std::string text);
    void    shakeCamera(float seconds);
    void    fireBlast();
    bool    fireShot(std::vector<Entity *> &pool, Vector2 from, Vector2 direction,
                     float lifetime);
    void    fireEnemyShots();
    void    updateProjectiles(std::vector<Entity *> &projectiles, float deltaTime);
    void    hitEnemiesWithBlasts();
    void    hitHeroWithShots(std::vector<Entity *> &shots);
    void    checkEnemyContact();
    void    hurtHero(Vector2 from);
    void    collectOrbs();
    void    openGate();
    void    respawnHero();
    bool    isHeroOnExit() const;
    int     tileIndexAt(Vector2 position) const; // -1 off the map

    /* ----- Warlord Vex (AreaBoss.cpp) ----- */
    void    updateBoss(float deltaTime);
    void    summonScouts(int count);
    void    defeatBoss();
    int     countActiveScouts() const;

    /* ----- drawing (AreaRender.cpp) ----- */
    bool    isDark() const { return mConfig.ambientLight < 1.0f && mLighting.isLoaded(); }
    void    renderAura();
    void    renderHud();
    void    renderMessages();
    void    renderPause();

    static void deleteAll(std::vector<Entity *> &entities);

public:
    static constexpr int   MAX_HEALTH        = 5,
                           HERO_SPEED        = 220,
                           SOLDIER_SPEED     = 80,
                           SCOUT_SPEED       = 125,
                           BLAST_SPEED       = 480,
                           ENEMY_SHOT_SPEED  = 260,
                           BOSS_SHOT_SPEED   = 220,
                           SOLDIER_HEALTH    = 5,
                           SCOUT_HEALTH      = 4,
                           GUNNER_HEALTH     = 3,
                           BLAST_COUNT       = 12,
                           ENEMY_SHOT_COUNT  = 16,
                           BOSS_SHOT_COUNT   = 48,
                           MAX_SUMMONED      = 4,  // scouts Vex can have out at once
                           PUNCH_FIRST_FRAME = 16, // sprite sheet row 4: punch, one per direction
                           CHARGE_POSE_FRAME = 25; // sprite sheet row 6: arms raised

    static constexpr float MAX_KI                = 100.0f,
                           BLAST_KI_COST         = 12.0f,
                           CHARGE_RATE           = 45.0f, // ki per second
                           BLAST_LIFETIME        = 0.9f,
                           ENEMY_SHOT_LIFETIME   = 2.0f,
                           BOSS_SHOT_LIFETIME    = 3.5f,
                           BLAST_COOLDOWN        = 0.22f,
                           BLAST_SPAWN_OFFSET    = 26.0f,
                           BOSS_SHOT_OFFSET      = 60.0f,
                           SUMMON_DISTANCE       = 90.0f,
                           PATROL_DISTANCE       = 2.5f * AREA_TILE_SIZE,
                           HERO_KNOCKBACK        = 360.0f,
                           ENEMY_KNOCKBACK       = 260.0f,
                           HIT_INVINCIBILITY     = 1.2f,
                           RESPAWN_INVINCIBILITY = 2.0f,
                           HURT_FLASH_TIME       = 0.15f,
                           PUNCH_POSE_TIME       = 0.18f,
                           KI_WARNING_TIME       = 0.7f,
                           BANNER_TIME           = 3.0f,
                           HINT_TIME             = 12.0f,
                           HURT_SHAKE_TIME       = 0.2f,
                           BOSS_DOWN_SHAKE_TIME  = 1.0f,
                           SMOKE_SIZE            = 64.0f;

    Area(AreaConfig config, Progress *progress, const char *bgHexCode);
    ~Area();

    void initialise() override;
    void processInput() override;
    void update(float deltaTime) override;
    void render() override;
    void renderUI() override;
    void shutdown() override;
};

#endif // AREA_H
