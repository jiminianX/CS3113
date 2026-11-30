/**
* Author: Joseph Jiminian
* Assignment: Seven Star Rising (CS3113 final project)
* Date due: 12/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#ifndef PROGRESS_H
#define PROGRESS_H

// What carries over from one area to the next during a run.
// The menu resets it when a new game starts.
struct Progress
{
    static constexpr int STARTING_LIVES = 3,
                         TOTAL_ORBS     = 7; // across all three areas

    int lives = STARTING_LIVES;
    int orbs  = 0;

    void reset()
    {
        lives = STARTING_LIVES;
        orbs  = 0;
    }
};

#endif // PROGRESS_H
