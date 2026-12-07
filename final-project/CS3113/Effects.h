/**
* Author: Joseph Jiminian
* Assignment: CS3113 final project
* Date due: 12/7/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#ifndef EFFECTS_H
#define EFFECTS_H

#include "cs3113.h"

enum EffectType { SMOKE_PUFF, EXPLOSION };

// Short animations that play once and disappear: a puff of smoke when an
// enemy goes down, explosions when the warlord falls. Sprite sheets from the
// Ninja Adventure FX folder.
class Effects
{
private:
    struct Effect
    {
        EffectType type;
        Vector2    position;
        float      size;
        float      age;
    };

    Texture2D           mSmoke     = {};
    Texture2D           mExplosion = {};
    std::vector<Effect> mEffects;

    int frameCount(EffectType type) const;

public:
    static constexpr int   SMOKE_FRAMES     = 6,
                           EXPLOSION_FRAMES = 9;
    static constexpr float FRAMES_PER_SECOND = 14.0f;

    void load();
    void unload();
    void clear() { mEffects.clear(); }

    void spawn(EffectType type, Vector2 position, float size);
    void update(float deltaTime);
    void render() const;
};

#endif // EFFECTS_H
