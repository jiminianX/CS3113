/**
* Author: Joseph Jiminian
* Assignment: CS3113 final project
* Date due: 12/7/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#ifndef STORY_H
#define STORY_H

#include "Cutscene.h"

// The dialogue for each story scene.
CutsceneConfig introScene();          // before the valley
CutsceneConfig wastelandIntroScene(); // between the valley and the wasteland
CutsceneConfig fortressIntroScene();  // between the wasteland and the fortress
CutsceneConfig bossIntroScene();      // before the throne room fight
CutsceneConfig endingScene();         // after Vex falls

#endif // STORY_H
