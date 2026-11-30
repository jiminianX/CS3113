/**
* Author: Joseph Jiminian
* Assignment: Seven Star Rising (CS3113 final project)
* Date due: 12/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#ifndef WASTELAND_H
#define WASTELAND_H

#include "Area.h"

// Area 2: the Rocky Wasteland. A canyon wall splits the map with a pass at
// each end, chasms force detours, and gunners guard the two orbs.
class Wasteland : public Area
{
public:
    Wasteland(Progress *progress);
};

#endif // WASTELAND_H
