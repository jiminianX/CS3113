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

// Ninja Adventure character sheets: 4 columns (down, up, left, right),
// walking frames run down the first 4 rows.
static const std::map<Direction, std::vector<int>> CHARACTER_ATLAS = {
    { DOWN,  { 0, 4,  8, 12 } },
    { UP,    { 1, 5,  9, 13 } },
    { LEFT,  { 2, 6, 10, 14 } },
    { RIGHT, { 3, 7, 11, 15 } },
};

// Ki blasts and fireballs: 4 frames in a row, the same whichever way they fly.
static const std::map<Direction, std::vector<int>> PROJECTILE_ATLAS = {
    { DOWN,  { 0, 1, 2, 3 } },
    { UP,    { 0, 1, 2, 3 } },
    { LEFT,  { 0, 1, 2, 3 } },
    { RIGHT, { 0, 1, 2, 3 } },
};

static const char *SOLDIER_TEXTURES[] = {
    "assets/sprites/soldier_knight.png",
    "assets/sprites/soldier_gladiator.png"
};


Area::Area(AreaConfig config, Progress *progress, const char *bgHexCode)
    : Scene{ { config.width  * AREA_TILE_SIZE / 2.0f,
               config.height * AREA_TILE_SIZE / 2.0f }, bgHexCode },
      mConfig{ config }, mProgress{ progress }
{}

Area::~Area() { shutdown(); }

/*
    ----------- SETUP -----------
*/

// Centre of a { column, row } tile in world coordinates.
Vector2 Area::tilePosition(Vector2 tile) const
{
    return {
        mGroundMap->getLeftBoundary() + tile.x * AREA_TILE_SIZE + AREA_TILE_SIZE / 2.0f,
        mGroundMap->getTopBoundary()  + tile.y * AREA_TILE_SIZE + AREA_TILE_SIZE / 2.0f
    };
}

Entity *Area::makeCharacter(Vector2 position, const char *texture, int speed, int health,
                            AIType aiType, AIState aiState) const
{
    Entity *character = new Entity(position, { 48.0f, 48.0f }, texture,
                                   ATLAS, { 7, 4 }, CHARACTER_ATLAS, NPC);
    character->setSpeed(speed);
    character->setHealth(health);
    character->setColliderDimensions({ 26.0f, 26.0f });
    character->setAIType(aiType);
    character->setAIState(aiState);
    return character;
}

Entity *Area::makeScout(Vector2 position, AIState aiState) const
{
    Entity *scout = makeCharacter(position, "assets/sprites/scout_mage.png",
                                  SCOUT_SPEED, SCOUT_HEALTH, FOLLOWER, aiState);
    scout->setBobHeight(5.0f);
    return scout;
}

Entity *Area::makeProjectile(const char *texture, int speed, Color tint) const
{
    Entity *projectile = new Entity({ 0.0f, 0.0f }, { 32.0f, 32.0f }, texture,
                                    ATLAS, { 1, 4 }, PROJECTILE_ATLAS, BLAST);
    projectile->setColliderDimensions({ 16.0f, 16.0f });
    projectile->setSpeed(speed);
    projectile->setFrameSpeed(12);
    projectile->setTint(tint);
    projectile->deactivate();
    return projectile;
}

void Area::spawnEnemies()
{
    /* ----------- SOLDIERS (patrol, then chase) ----------- */
    for (size_t i = 0; i < mConfig.soldiers.size(); i++)
    {
        const SoldierSpawn &spawn = mConfig.soldiers[i];
        Entity *soldier = makeCharacter(tilePosition(spawn.tile), SOLDIER_TEXTURES[i % 2],
                                        SOLDIER_SPEED, SOLDIER_HEALTH, WANDERER, WALKING);

        Vector2 position = soldier->getPosition();
        Vector2 patrol   = Vector2Scale(spawn.patrolAxis, PATROL_DISTANCE);
        soldier->setPatrolPoints(Vector2Subtract(position, patrol), Vector2Add(position, patrol));

        mEnemies.push_back(soldier);
    }

    /* ----------- SCOUTS (hover, then fly at you) ----------- */
    for (Vector2 tile : mConfig.scouts)
        mEnemies.push_back(makeScout(tilePosition(tile), IDLE));

    /* ----------- GUNNERS (stand guard, then shoot) ----------- */
    for (Vector2 tile : mConfig.gunners)
        mEnemies.push_back(makeCharacter(tilePosition(tile), "assets/sprites/gunner.png",
                                         0, GUNNER_HEALTH, SHOOTER, IDLE));
}

void Area::initialise()
{
    mGameState.nextSceneID = NO_SCENE;
    mGameState.cameraShake = 0.0f;

    int tileCount = mConfig.width * mConfig.height;
    mGroundData.clear();
    mSolidData.clear();
    for (int i = 0; i < tileCount; i++)
    {
        mGroundData.push_back(mConfig.groundData[i]);
        mSolidData.push_back(mConfig.solidData[i]);
    }

    /* ----------- MAP (two layers of the same tileset) ----------- */
    mGroundMap = new Map(
        mConfig.width, mConfig.height,        // map grid cols & rows
        &mGroundData[0],                      // grid data
        mConfig.tilesetPath,                  // texture filepath
        AREA_TILE_SIZE,                       // tile size
        mConfig.tilesetColumns, 1,            // texture cols & rows
        mOrigin                               // in-game origin
    );

    mGameState.map = new Map(
        mConfig.width, mConfig.height,
        &mSolidData[0],
        mConfig.tilesetPath,
        AREA_TILE_SIZE,
        mConfig.tilesetColumns, 1,
        mOrigin
    );

    /* ----------- HERO ----------- */
    mGameState.hero = new Entity(
        tilePosition(mConfig.heroTile),    // position
        { 48.0f, 48.0f },                  // scale
        "assets/sprites/hero.png",         // texture file address
        ATLAS,                             // single image or atlas?
        { 7, 4 },                          // atlas dimensions (rows, cols)
        CHARACTER_ATLAS,                   // actual atlas
        PLAYER                             // entity type
    );
    mGameState.hero->setSpeed(HERO_SPEED);
    mGameState.hero->setColliderDimensions({ 26.0f, 26.0f });

    spawnEnemies();
    if (mConfig.hasBoss) mBoss = new Boss(tilePosition(mConfig.bossTile));

    /* ----------- STAR ORBS ----------- */
    for (Vector2 tile : mConfig.orbs)
    {
        Entity *orb = new Entity(tilePosition(tile), { 42.0f, 42.0f },
                                 "assets/sprites/orb.png", ORB);
        orb->setColliderDimensions({ 30.0f, 30.0f });
        orb->setBobHeight(4.0f);
        mOrbs.push_back(orb);
    }

    /* ----------- PROJECTILES (fixed sets, reused) ----------- */
    for (int i = 0; i < BLAST_COUNT; i++)
        mBlasts.push_back(makeProjectile("assets/sprites/ki_blast.png", BLAST_SPEED, WHITE));

    for (int i = 0; i < ENEMY_SHOT_COUNT; i++)
        mEnemyShots.push_back(makeProjectile("assets/sprites/ki_blast.png", ENEMY_SHOT_SPEED,
                                             { 255, 90, 90, 255 }));

    if (mBoss)
        for (int i = 0; i < BOSS_SHOT_COUNT; i++)
            mBossShots.push_back(makeProjectile("assets/sprites/fireball.png",
                                                BOSS_SHOT_SPEED, WHITE));

    /* ----------- EFFECTS AND LIGHTING ----------- */
    mEffects.load();

    if (mConfig.ambientLight < 1.0f)
        mLighting.load("shaders/lighting.vs", "shaders/lighting.fs");

    /* ----------- HUD ----------- */
    mHeartTexture = LoadTexture("assets/sprites/hearts.png");
    mFaceTexture  = LoadTexture("assets/sprites/hero_face.png");
    mOrbIcon      = LoadTexture("assets/sprites/orb.png");

    // Lives and orbs carry over from earlier areas; health and ki refill.
    mHealth         = MAX_HEALTH;
    mOrbsHere       = 0;
    mKi             = MAX_KI;
    mIsCharging     = false;
    mIsGateOpen     = false;
    mIsPaused       = false;
    mTime           = 0.0f;
    mBlastCooldown  = 0.0f;
    mKiWarningTimer = 0.0f;

    showBanner(mConfig.startBanner);
}

/*
    ----------- INPUT -----------
*/

void Area::processInput()
{
    if (IsKeyPressed(KEY_P)) mIsPaused = !mIsPaused;

    Entity *hero = mGameState.hero;
    hero->resetMovement();

    if (mIsPaused)
    {
        mIsCharging = false;
        return;
    }

    // Charging: stand still and refill ki. Leaves you open to attack.
    bool wasCharging = mIsCharging;
    mIsCharging      = IsKeyDown(KEY_K);
    if (mIsCharging)
    {
        if (!wasCharging) playSound(SFX_CHARGE);
        hero->showPose(CHARGE_POSE_FRAME, 0.1f);
        return;
    }

    if      (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))   hero->moveUp();
    else if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) hero->moveDown();

    if      (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  hero->moveLeft();
    else if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) hero->moveRight();

    // to avoid faster diagonal speed
    if (GetLength(hero->getMovement()) > 1.0f) hero->normaliseMovement();

    if (IsKeyPressed(KEY_J) || IsKeyPressed(KEY_SPACE)) fireBlast();
}

// The unit vector for a facing direction.
static Vector2 directionVector(Direction facing)
{
    switch (facing)
    {
    case UP:    return {  0.0f, -1.0f };
    case DOWN:  return {  0.0f,  1.0f };
    case LEFT:  return { -1.0f,  0.0f };
    case RIGHT: return {  1.0f,  0.0f };
    }
    return { 0.0f, 1.0f };
}

void Area::fireBlast()
{
    if (mBlastCooldown > 0.0f) return;

    if (mKi < BLAST_KI_COST)
    {
        mKiWarningTimer = KI_WARNING_TIME;
        playSound(SFX_NO_KI);
        return;
    }

    Entity   *hero   = mGameState.hero;
    Direction facing = hero->getDirection();

    Vector2 direction = directionVector(facing);
    Vector2 spawnAt = Vector2Add(hero->getPosition(), Vector2Scale(direction, BLAST_SPAWN_OFFSET));
    if (!fireShot(mBlasts, spawnAt, direction, BLAST_LIFETIME)) return;

    mKi            -= BLAST_KI_COST;
    mBlastCooldown  = BLAST_COOLDOWN;
    hero->showPose(PUNCH_FIRST_FRAME + facing, PUNCH_POSE_TIME);
    playSound(SFX_BLAST);
}

// Sends the first free projectile in `pool` flying. False if all are in use.
bool Area::fireShot(std::vector<Entity *> &pool, Vector2 from, Vector2 direction,
                    float lifetime)
{
    for (Entity *shot : pool)
    {
        if (shot->isActive()) continue;

        shot->setMovement(direction);
        shot->setPosition(from);
        shot->setLifeTimer(lifetime);
        shot->activate();
        return true;
    }

    return false;
}

// Every gunner whose timer has run out fires one shot straight at the hero.
void Area::fireEnemyShots()
{
    Vector2 heroPosition = mGameState.hero->getPosition();

    for (Entity *gunner : mEnemies)
    {
        if (!gunner->isReadyToShoot()) continue;

        Vector2 aim = Vector2Subtract(heroPosition, gunner->getPosition());
        Normalise(&aim);

        Vector2 spawnAt = Vector2Add(gunner->getPosition(), Vector2Scale(aim, BLAST_SPAWN_OFFSET));
        if (fireShot(mEnemyShots, spawnAt, aim, ENEMY_SHOT_LIFETIME))
        {
            gunner->showPose(PUNCH_FIRST_FRAME + gunner->getDirection(), PUNCH_POSE_TIME);
            playSound(SFX_ENEMY_SHOT);
        }

        gunner->resetShotTimer();
    }
}

/*
    ----------- UPDATE -----------
*/

void Area::update(float deltaTime)
{
    if (mIsPaused) return;

    mTime           += deltaTime;
    mBlastCooldown  -= deltaTime;
    mKiWarningTimer -= deltaTime;
    mBannerTimer    -= deltaTime;

    mGameState.cameraShake -= deltaTime;
    if (mGameState.cameraShake < 0.0f) mGameState.cameraShake = 0.0f;

    if (mIsCharging)
    {
        mKi += CHARGE_RATE * deltaTime;
        if (mKi > MAX_KI) mKi = MAX_KI;
    }

    Entity *hero = mGameState.hero;
    hero->update(deltaTime, nullptr, mGameState.map);

    // Scouts fly, so they ignore the solid tiles (rivers, chasms, rocks).
    for (Entity *enemy : mEnemies)
    {
        Map *map = enemy->getAIType() == FOLLOWER ? nullptr : mGameState.map;
        enemy->update(deltaTime, hero, map);
    }

    for (Entity *orb : mOrbs) orb->update(deltaTime, nullptr, nullptr);

    updateBoss(deltaTime);
    fireEnemyShots();
    updateProjectiles(mBlasts,     deltaTime);
    updateProjectiles(mEnemyShots, deltaTime);
    updateProjectiles(mBossShots,  deltaTime);

    hitEnemiesWithBlasts();
    hitHeroWithShots(mEnemyShots);
    hitHeroWithShots(mBossShots);
    checkEnemyContact();
    mEffects.update(deltaTime);
    if (mGameState.nextSceneID != NO_SCENE) return;

    collectOrbs();
    if (mIsGateOpen && isHeroOnExit()) mGameState.nextSceneID = mConfig.nextScene;
}

// Moves a set of blasts or shots; any that hit a solid tile disappear.
void Area::updateProjectiles(std::vector<Entity *> &projectiles, float deltaTime)
{
    for (Entity *projectile : projectiles)
    {
        projectile->update(deltaTime, nullptr, mGameState.map);

        bool hitWall = projectile->isCollidingLeft() || projectile->isCollidingRight() ||
                       projectile->isCollidingTop()  || projectile->isCollidingBottom();
        if (hitWall) projectile->deactivate();
    }
}

void Area::hitEnemiesWithBlasts()
{
    for (Entity *blast : mBlasts)
    {
        if (!blast->isActive()) continue;

        if (mBoss && blast->isColliding(mBoss->getBody()))
        {
            blast->deactivate();
            mBoss->takeHit();
            playSound(SFX_ENEMY_HIT);
            if (mBoss->isDefeated()) defeatBoss();
            continue;
        }

        for (Entity *enemy : mEnemies)
        {
            if (!blast->isColliding(enemy)) continue;

            enemy->takeDamage(1);
            enemy->flashRed(HURT_FLASH_TIME);

            // Gunners hold their ground; everyone else gets pushed back.
            if (enemy->getAIType() != SHOOTER)
                enemy->knockBack(blast->getPosition(), ENEMY_KNOCKBACK);

            if (enemy->isActive()) playSound(SFX_ENEMY_HIT);
            else
            {
                mEffects.spawn(SMOKE_PUFF, enemy->getPosition(), SMOKE_SIZE);
                playSound(SFX_ENEMY_DOWN);
            }

            blast->deactivate();
            break;
        }
    }
}

void Area::hitHeroWithShots(std::vector<Entity *> &shots)
{
    Entity *hero = mGameState.hero;

    for (Entity *shot : shots)
    {
        if (!shot->isActive() || !hero->isColliding(shot)) continue;

        shot->deactivate();
        if (!hero->isInvincible()) hurtHero(shot->getPosition());
        return;
    }
}

void Area::checkEnemyContact()
{
    Entity *hero = mGameState.hero;
    if (hero->isInvincible()) return;

    if (mBoss && hero->isColliding(mBoss->getBody()))
    {
        hurtHero(mBoss->getBody()->getPosition());
        return;
    }

    for (Entity *enemy : mEnemies)
    {
        if (!hero->isColliding(enemy)) continue;

        hurtHero(enemy->getPosition());
        return;
    }
}

// One hit on the hero, from an enemy or a shot at `from`.
void Area::hurtHero(Vector2 from)
{
    if (mGameState.nextSceneID != NO_SCENE) return; // already game over

    Entity *hero = mGameState.hero;

    // Hits hurt twice as much while charging.
    mHealth -= mIsCharging ? 2 : 1;
    shakeCamera(HURT_SHAKE_TIME);

    if (mHealth <= 0)
    {
        mProgress->lives--;
        playSound(SFX_KNOCKED_OUT);

        if (mProgress->lives <= 0) mGameState.nextSceneID = GAME_OVER;
        else                       respawnHero();
        return;
    }

    playSound(SFX_HERO_HURT);
    hero->knockBack(from, HERO_KNOCKBACK);
    hero->flashRed(HURT_FLASH_TIME);
    hero->startInvincibility(HIT_INVINCIBILITY);
}

void Area::respawnHero()
{
    Entity *hero = mGameState.hero;
    hero->setPosition(tilePosition(mConfig.heroTile));
    hero->resetMovement();
    hero->setKnockback({ 0.0f, 0.0f });
    hero->startInvincibility(RESPAWN_INVINCIBILITY);

    for (Entity *blast : mBlasts)     blast->deactivate();
    for (Entity *shot  : mEnemyShots) shot->deactivate();
    for (Entity *shot  : mBossShots)  shot->deactivate();

    mHealth = MAX_HEALTH;
    mKi     = MAX_KI;
    showBanner("You were knocked out! Lives left: " + std::to_string(mProgress->lives));
}

void Area::collectOrbs()
{
    for (Entity *orb : mOrbs)
    {
        if (!mGameState.hero->isColliding(orb)) continue;

        orb->deactivate();
        mOrbsHere++;
        mProgress->orbs++;
        playSound(SFX_ORB);
        showBanner("Star orb found!  " + std::to_string(mProgress->orbs) + " / " +
                   std::to_string(Progress::TOTAL_ORBS));
    }

    // While Vex stands, his room stays shut (his orb only appears when he falls).
    bool isBossStanding = mBoss != nullptr && !mBoss->isDefeated();
    if (!mIsGateOpen && !isBossStanding && mOrbsHere == (int) mOrbs.size()) openGate();
}

// Removing the gate tiles from the solid layer lets the hero walk through.
void Area::openGate()
{
    for (Vector2 tile : mConfig.gateTiles)
        mSolidData[(int) tile.y * mConfig.width + (int) tile.x] = 0;

    mIsGateOpen = true;
    playSound(SFX_GATE);
    showBanner(mConfig.gateBanner);
}

bool Area::isHeroOnExit() const
{
    int index = tileIndexAt(mGameState.hero->getPosition());

    for (Vector2 tile : mConfig.exitTiles)
        if (index == (int) tile.y * mConfig.width + (int) tile.x) return true;

    return false;
}

// Which tile (row * width + column) a world position is in, or -1 off the map.
int Area::tileIndexAt(Vector2 position) const
{
    int column = (int) floor((position.x - mGroundMap->getLeftBoundary()) / AREA_TILE_SIZE);
    int row    = (int) floor((position.y - mGroundMap->getTopBoundary())  / AREA_TILE_SIZE);

    bool isOnMap = column >= 0 && column < mConfig.width && row >= 0 && row < mConfig.height;
    return isOnMap ? row * mConfig.width + column : -1;
}

void Area::showBanner(std::string text)
{
    mBanner      = text;
    mBannerTimer = BANNER_TIME;
}

void Area::shakeCamera(float seconds)
{
    if (seconds > mGameState.cameraShake) mGameState.cameraShake = seconds;
}

/*
    ----------- CLEANUP -----------
*/

void Area::deleteAll(std::vector<Entity *> &entities)
{
    for (Entity *entity : entities) delete entity;
    entities.clear();
}

void Area::shutdown()
{
    delete mGameState.hero;
    mGameState.hero = nullptr;
    delete mGameState.map;
    mGameState.map = nullptr;
    delete mGroundMap;
    mGroundMap = nullptr;
    delete mBoss;
    mBoss = nullptr;

    deleteAll(mEnemies);
    deleteAll(mOrbs);
    deleteAll(mBlasts);
    deleteAll(mEnemyShots);
    deleteAll(mBossShots);

    mEffects.unload();
    mLighting.unload();

    UnloadTexture(mHeartTexture);
    mHeartTexture = {};
    UnloadTexture(mFaceTexture);
    mFaceTexture = {};
    UnloadTexture(mOrbIcon);
    mOrbIcon = {};
}
