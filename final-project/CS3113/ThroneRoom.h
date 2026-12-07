/**
* Author: Joseph Jiminian
* Assignment: CS3113 final project
* Date due: 12/7/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#ifndef THRONE_ROOM_H
#define THRONE_ROOM_H

#include "Area.h"

// The final fight: Warlord Vex in his dim throne room. Stone pillars block
// his fireballs. He drops the seventh orb when he falls, and the gate
// behind the throne leads to the ending.
class ThroneRoom : public Area
{
public:
    ThroneRoom(Progress *progress);
};

#endif // THRONE_ROOM_H
