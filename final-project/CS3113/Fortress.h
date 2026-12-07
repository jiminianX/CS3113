/**
* Author: Joseph Jiminian
* Assignment: CS3113 final project
* Date due: 12/7/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#ifndef FORTRESS_H
#define FORTRESS_H

#include "Area.h"

// Area 3: Warlord Vex's fortress. Pitch dark except for the light around the
// hero. One orb hides in the treasure room; it opens the iron gate to the
// throne room.
class Fortress : public Area
{
public:
    Fortress(Progress *progress);
};

#endif // FORTRESS_H
