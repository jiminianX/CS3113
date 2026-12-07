/**
* Author: Joseph Jiminian
* Assignment: CS3113 final project
* Date due: 12/7/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "Effects.h"

void Effects::load()
{
    mSmoke     = LoadTexture("assets/sprites/smoke.png");     // 6 frames, 32x32
    mExplosion = LoadTexture("assets/sprites/explosion.png"); // 9 frames, 40x40
}

void Effects::unload()
{
    UnloadTexture(mSmoke);
    mSmoke = {};
    UnloadTexture(mExplosion);
    mExplosion = {};
    mEffects.clear();
}

int Effects::frameCount(EffectType type) const
{
    return type == SMOKE_PUFF ? SMOKE_FRAMES : EXPLOSION_FRAMES;
}

void Effects::spawn(EffectType type, Vector2 position, float size)
{
    mEffects.push_back({ type, position, size, 0.0f });
}

void Effects::update(float deltaTime)
{
    for (Effect &effect : mEffects) effect.age += deltaTime;

    // Drop the ones whose last frame has finished.
    std::vector<Effect> stillPlaying;
    for (const Effect &effect : mEffects)
        if (effect.age * FRAMES_PER_SECOND < frameCount(effect.type))
            stillPlaying.push_back(effect);

    mEffects = stillPlaying;
}

void Effects::render() const
{
    for (const Effect &effect : mEffects)
    {
        const Texture2D &texture = effect.type == SMOKE_PUFF ? mSmoke : mExplosion;
        int frames = frameCount(effect.type);
        int frame  = (int) (effect.age * FRAMES_PER_SECOND);
        if (frame >= frames) continue;

        DrawTexturePro(texture, getUVRectangle(&texture, frame, 1, frames),
                       { effect.position.x, effect.position.y, effect.size, effect.size },
                       { effect.size / 2.0f, effect.size / 2.0f }, 0.0f, WHITE);
    }
}
