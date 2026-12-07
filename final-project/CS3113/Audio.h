/**
* Author: Joseph Jiminian
* Assignment: CS3113 final project
* Date due: 12/7/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#ifndef AUDIO_H
#define AUDIO_H

#include "cs3113.h"

// Every sound effect in the game. All from the Ninja Adventure pack.
enum SoundID
{
    SFX_BLAST, SFX_ENEMY_HIT, SFX_ENEMY_DOWN, SFX_HERO_HURT, SFX_KNOCKED_OUT,
    SFX_ENEMY_SHOT, SFX_BOSS_SHOT, SFX_BOSS_DOWN, SFX_BOSS_SUMMON, SFX_ORB,
    SFX_GATE, SFX_NO_KI, SFX_CHARGE, SFX_TEXT, SFX_ACCEPT,
    SOUND_COUNT
};

// One looping music track at a time, plus the sound effects.
void loadAudio();   // after InitAudioDevice()
void unloadAudio(); // before CloseAudioDevice()

void playSound(SoundID id);
void playMusic(const char *path); // keeps playing if it's already this track
void updateAudio();               // once a frame, keeps the music stream playing

#endif // AUDIO_H
