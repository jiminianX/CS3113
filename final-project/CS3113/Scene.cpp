/**
* Author: Joseph Jiminian
* Assignment: CS3113 final project
* Date due: 12/7/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "Scene.h"

Scene::Scene() : mGameState{ nullptr, nullptr, NO_SCENE }, mOrigin{ 0.0f, 0.0f } {}

Scene::Scene(Vector2 origin, const char *bgHexCode)
    : mGameState{ nullptr, nullptr, NO_SCENE }, mOrigin{ origin },
      mBGColourHexCode{ bgHexCode }
{}
