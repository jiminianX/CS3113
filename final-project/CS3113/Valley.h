/**
* Author: Joseph Jiminian
* Assignment: Seven Star Rising (CS3113 final project)
* Date due: 12/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#ifndef VALLEY_H
#define VALLEY_H

#include "Area.h"

// Area 1: the Mountain Valley. Green fields split by a river with two
// bridges; three orbs open the stone gate on the east side.
class Valley : public Area
{
public:
    Valley(Progress *progress);
};

#endif // VALLEY_H
