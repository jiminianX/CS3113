/**
* Author: Joseph Jiminian
* Assignment: CS3113 final project
* Date due: 12/7/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "Audio.h"

static constexpr float MUSIC_VOLUME = 0.45f,
                       SFX_VOLUME   = 0.6f;

// Same order as SoundID.
static const char *SOUND_PATHS[SOUND_COUNT] = {
    "assets/audio/sfx_blast.wav",
    "assets/audio/sfx_enemy_hit.wav",
    "assets/audio/sfx_enemy_down.wav",
    "assets/audio/sfx_hero_hurt.wav",
    "assets/audio/sfx_knocked_out.wav",
    "assets/audio/sfx_enemy_shot.wav",
    "assets/audio/sfx_boss_shot.wav",
    "assets/audio/sfx_boss_down.wav",
    "assets/audio/sfx_boss_summon.wav",
    "assets/audio/sfx_orb.wav",
    "assets/audio/sfx_gate.wav",
    "assets/audio/sfx_no_ki.wav",
    "assets/audio/sfx_charge.wav",
    "assets/audio/sfx_text.wav",
    "assets/audio/sfx_accept.wav",
};

Sound       gSounds[SOUND_COUNT];
Music       gMusic;
std::string gMusicPath;       // the track that's playing
bool        gHasMusic = false;

void loadAudio()
{
    for (int i = 0; i < SOUND_COUNT; i++)
    {
        gSounds[i] = LoadSound(SOUND_PATHS[i]);
        SetSoundVolume(gSounds[i], SFX_VOLUME);
    }
}

void unloadAudio()
{
    if (gHasMusic) UnloadMusicStream(gMusic);
    gHasMusic  = false;
    gMusicPath = "";

    for (int i = 0; i < SOUND_COUNT; i++) UnloadSound(gSounds[i]);
}

void playSound(SoundID id)
{
    PlaySound(gSounds[id]);
}

void playMusic(const char *path)
{
    if (path == nullptr || gMusicPath == path) return;

    if (gHasMusic)
    {
        StopMusicStream(gMusic);
        UnloadMusicStream(gMusic);
    }

    gMusicPath = path;
    gMusic     = LoadMusicStream(path);
    gHasMusic  = true;

    SetMusicVolume(gMusic, MUSIC_VOLUME);
    PlayMusicStream(gMusic);
}

void updateAudio()
{
    if (gHasMusic) UpdateMusicStream(gMusic);
}
