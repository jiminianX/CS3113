/**
* Author: Joseph Jiminian
* Assignment: Seven Star Rising (CS3113 final project)
* Date due: 12/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "Area.h"

// Ninja Adventure character sheets: 4 columns (down, up, left, right),
// walking frames run down the first 4 rows.
static const std::map<Direction, std::vector<int>> CHARACTER_ATLAS = {
    { DOWN,  { 0, 4,  8, 12 } },
    { UP,    { 1, 5,  9, 13 } },
    { LEFT,  { 2, 6, 10, 14 } },
    { RIGHT, { 3, 7, 11, 15 } },
};

static const std::map<Direction, std::vector<int>> BLAST_ATLAS = {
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

// Centre of a { column, row } tile in world coordinates.
Vector2 Area::tilePosition(Vector2 tile) const
{
    return {
        mGroundMap->getLeftBoundary() + tile.x * AREA_TILE_SIZE + AREA_TILE_SIZE / 2.0f,
        mGroundMap->getTopBoundary()  + tile.y * AREA_TILE_SIZE + AREA_TILE_SIZE / 2.0f
    };
}

Entity *Area::makeCharacter(Vector2 tile, const char *texture, int speed, int health,
                            AIType aiType, AIState aiState) const
{
    Entity *character = new Entity(tilePosition(tile), { 48.0f, 48.0f }, texture,
                                   ATLAS, { 7, 4 }, CHARACTER_ATLAS, NPC);
    character->setSpeed(speed);
    character->setHealth(health);
    character->setColliderDimensions({ 26.0f, 26.0f });
    character->setAIType(aiType);
    character->setAIState(aiState);
    return character;
}

Entity *Area::makeProjectile(int speed, Color tint) const
{
    Entity *projectile = new Entity({ 0.0f, 0.0f }, { 32.0f, 32.0f },
                                    "assets/sprites/ki_blast.png",
                                    ATLAS, { 1, 4 }, BLAST_ATLAS, BLAST);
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
        Entity *soldier = makeCharacter(spawn.tile, SOLDIER_TEXTURES[i % 2],
                                        SOLDIER_SPEED, SOLDIER_HEALTH, WANDERER, WALKING);

        Vector2 position = soldier->getPosition();
        Vector2 patrol   = Vector2Scale(spawn.patrolAxis, PATROL_DISTANCE);
        soldier->setPatrolPoints(Vector2Subtract(position, patrol), Vector2Add(position, patrol));

        mEnemies.push_back(soldier);
    }

    /* ----------- SCOUTS (hover, then fly at you) ----------- */
    for (Vector2 tile : mConfig.scouts)
    {
        Entity *scout = makeCharacter(tile, "assets/sprites/scout_mage.png",
                                      SCOUT_SPEED, SCOUT_HEALTH, FOLLOWER, IDLE);
        scout->setBobHeight(5.0f);
        mEnemies.push_back(scout);
    }

    /* ----------- GUNNERS (stand guard, then shoot) ----------- */
    for (Vector2 tile : mConfig.gunners)
        mEnemies.push_back(makeCharacter(tile, "assets/sprites/gunner.png",
                                         0, GUNNER_HEALTH, SHOOTER, IDLE));
}

void Area::initialise()
{
    mGameState.nextSceneID = NO_SCENE;

    int tileCount = mConfig.width * mConfig.height;
    mGroundData.assign(mConfig.groundData, mConfig.groundData + tileCount);
    mSolidData.assign(mConfig.solidData,   mConfig.solidData  + tileCount);

    /* ----------- MAP (two layers of the same tileset) ----------- */
    mGroundMap = new Map(
        mConfig.width, mConfig.height,        // map grid cols & rows
        mGroundData.data(),                   // grid data
        mConfig.tilesetPath,                  // texture filepath
        AREA_TILE_SIZE,                       // tile size
        mConfig.tilesetColumns, 1,            // texture cols & rows
        mOrigin                               // in-game origin
    );

    mGameState.map = new Map(
        mConfig.width, mConfig.height,
        mSolidData.data(),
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
        mBlasts.push_back(makeProjectile(BLAST_SPEED, WHITE));

    for (int i = 0; i < ENEMY_SHOT_COUNT; i++)
        mEnemyShots.push_back(makeProjectile(ENEMY_SHOT_SPEED, { 255, 90, 90, 255 }));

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
    Entity *hero = mGameState.hero;
    hero->resetMovement();

    // Charging: stand still and refill ki. Leaves you open to attack.
    mIsCharging = IsKeyDown(KEY_K);
    if (mIsCharging)
    {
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

void Area::fireBlast()
{
    if (mBlastCooldown > 0.0f) return;

    if (mKi < BLAST_KI_COST)
    {
        mKiWarningTimer = KI_WARNING_TIME;
        return;
    }

    Entity   *hero   = mGameState.hero;
    Direction facing = hero->getDirection();

    for (Entity *blast : mBlasts)
    {
        if (blast->isActive()) continue;

        blast->resetMovement();

        switch (facing)
        {
        case UP:    blast->moveUp();    break;
        case DOWN:  blast->moveDown();  break;
        case LEFT:  blast->moveLeft();  break;
        case RIGHT: blast->moveRight(); break;
        }

        blast->setPosition(Vector2Add(hero->getPosition(),
                                      Vector2Scale(blast->getMovement(), BLAST_SPAWN_OFFSET)));
        blast->setLifeTimer(BLAST_LIFETIME);
        blast->activate();

        mKi            -= BLAST_KI_COST;
        mBlastCooldown  = BLAST_COOLDOWN;
        hero->showPose(PUNCH_FIRST_FRAME + facing, PUNCH_POSE_TIME);
        return;
    }
}

// Every gunner whose timer has run out fires one shot straight at the hero.
void Area::fireEnemyShots()
{
    Vector2 heroPosition = mGameState.hero->getPosition();

    for (Entity *gunner : mEnemies)
    {
        if (!gunner->isReadyToShoot()) continue;

        for (Entity *shot : mEnemyShots)
        {
            if (shot->isActive()) continue;

            Vector2 aim = Vector2Subtract(heroPosition, gunner->getPosition());
            Normalise(&aim);

            shot->setMovement(aim);
            shot->setPosition(Vector2Add(gunner->getPosition(),
                                         Vector2Scale(aim, BLAST_SPAWN_OFFSET)));
            shot->setLifeTimer(ENEMY_SHOT_LIFETIME);
            shot->activate();
            gunner->showPose(PUNCH_FIRST_FRAME + gunner->getDirection(), PUNCH_POSE_TIME);
            break;
        }

        gunner->resetShotTimer();
    }
}

/*
    ----------- UPDATE -----------
*/

void Area::update(float deltaTime)
{
    mTime           += deltaTime;
    mBlastCooldown  -= deltaTime;
    mKiWarningTimer -= deltaTime;
    mBannerTimer    -= deltaTime;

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

    fireEnemyShots();
    updateProjectiles(mBlasts,     deltaTime);
    updateProjectiles(mEnemyShots, deltaTime);

    hitEnemiesWithBlasts();
    hitHeroWithShots();
    checkEnemyContact();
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

        for (Entity *enemy : mEnemies)
        {
            if (!blast->isColliding(enemy)) continue;

            enemy->takeDamage(1);
            enemy->flashRed(HURT_FLASH_TIME);

            // Gunners hold their ground; everyone else gets pushed back.
            if (enemy->getAIType() != SHOOTER)
                enemy->knockBack(blast->getPosition(), ENEMY_KNOCKBACK);

            blast->deactivate();
            break;
        }
    }
}

void Area::hitHeroWithShots()
{
    Entity *hero = mGameState.hero;

    for (Entity *shot : mEnemyShots)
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
    Entity *hero = mGameState.hero;

    // Hits hurt twice as much while charging.
    mHealth -= mIsCharging ? 2 : 1;

    if (mHealth <= 0)
    {
        mProgress->lives--;
        if (mProgress->lives <= 0) mGameState.nextSceneID = GAME_OVER;
        else                       respawnHero();
        return;
    }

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
        showBanner("Star orb found!  " + std::to_string(mProgress->orbs) + " / " +
                   std::to_string(Progress::TOTAL_ORBS));
    }

    if (!mIsGateOpen && mOrbsHere == (int) mOrbs.size()) openGate();
}

// Removing the gate tiles from the solid layer lets the hero walk through.
void Area::openGate()
{
    for (Vector2 tile : mConfig.gateTiles)
        mSolidData[(int) tile.y * mConfig.width + (int) tile.x] = 0;

    mIsGateOpen = true;
    showBanner(mConfig.gateBanner);
}

bool Area::isHeroOnExit() const
{
    Vector2 position = mGameState.hero->getPosition();
    int column = (int) floor((position.x - mGroundMap->getLeftBoundary()) / AREA_TILE_SIZE);
    int row    = (int) floor((position.y - mGroundMap->getTopBoundary())  / AREA_TILE_SIZE);

    for (Vector2 tile : mConfig.exitTiles)
        if (column == (int) tile.x && row == (int) tile.y) return true;

    return false;
}

void Area::showBanner(std::string text)
{
    mBanner      = text;
    mBannerTimer = BANNER_TIME;
}

/*
    ----------- RENDER -----------
*/

void Area::renderAura()
{
    Vector2 centre = mGameState.hero->getPosition();
    float   pulse  = 4.0f * sinf(mTime * 14.0f);

    DrawPoly(centre, 8, 36.0f + pulse,  mTime * 90.0f,  Fade(GOLD,   0.35f));
    DrawPoly(centre, 8, 26.0f - pulse, -mTime * 120.0f, Fade(YELLOW, 0.35f));
}

void Area::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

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
                          Fade(GOLD, 0.25f + 0.15f * sinf(mTime * 4.0f)));
        }
    }

    for (Entity *orb   : mOrbs)    orb->render();
    for (Entity *enemy : mEnemies) enemy->render();

    if (mIsCharging) renderAura();
    mGameState.hero->render();

    for (Entity *blast : mBlasts)     blast->render();
    for (Entity *shot  : mEnemyShots) shot->render();
}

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
    bool  isWarningOn = mKiWarningTimer > 0.0f && fmodf(mTime * 6.0f, 1.0f) < 0.5f;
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

    int orbsLeft = (int) mOrbs.size() - mOrbsHere;
    std::string status = orbsLeft > 0 ? std::to_string(orbsLeft) + " orb(s) left here"
                                      : "Gate open!";
    DrawText(status.c_str(), SCREEN_WIDTH - 222, 88, 16, orbsLeft > 0 ? GOLD : GREEN);
}

void Area::renderMessages()
{
    if (mBannerTimer > 0.0f)
    {
        float alpha = mBannerTimer < 0.5f ? mBannerTimer / 0.5f : 1.0f;
        DrawRectangle(200, 132, 880, 52, Fade(BLACK, 0.6f * alpha));
        DrawText(mBanner.c_str(), 220, 144, 28, Fade(GOLD, alpha));
    }

    if (mTime < HINT_TIME)
    {
        float alpha = HINT_TIME - mTime < 2.0f ? (HINT_TIME - mTime) / 2.0f : 1.0f;
        DrawRectangle(310, SCREEN_HEIGHT - 52, 660, 34, Fade(BLACK, 0.6f * alpha));
        DrawText("WASD / Arrows: move    J / Space: ki blast    Hold K: charge ki    Q: quit",
                 326, SCREEN_HEIGHT - 43, 16, Fade(RAYWHITE, alpha));
    }
}

void Area::renderUI()
{
    renderHud();
    renderMessages();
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

    deleteAll(mEnemies);
    deleteAll(mOrbs);
    deleteAll(mBlasts);
    deleteAll(mEnemyShots);

    UnloadTexture(mHeartTexture);
    mHeartTexture = {};
    UnloadTexture(mFaceTexture);
    mFaceTexture = {};
    UnloadTexture(mOrbIcon);
    mOrbIcon = {};
}
