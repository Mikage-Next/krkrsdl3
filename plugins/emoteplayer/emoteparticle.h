// SPDX-License-Identifier: GPL-3.0-or-later
// Particle layers (node type 4) of E-mote motions, as motionplayer.dll plays them.
#pragma once

#include <string>
#include <vector>

namespace emoteplayer
{
// What a particle layer is, from its node.
struct EmoteEmitterSettings
{
    enum Shape { Point = 0, Ellipse = 1, Rect = 2 };
    int shape = Point;   // "particle": the area particles appear in
    int maxNum = 0;      // "particleMaxNum": the oldest go beyond this, 0 = no limit
    double accel = 1.0;  // "particleAccelRatio": velocity multiplier per second
    int flyDirection = 0; // 0: along the layer's angle, 1: outwards, 2: inwards
    int zoomToVelocity = 0; // 1: velocity times the zoom, 2: divided by it
    std::vector<std::string> motions; // "particleMotionList": one is picked per particle
};

// What a particle layer emits from one of its keyframes ("content.prt").
struct EmoteEmitterFrame
{
    int trigger = 0;            // 0: a steady rate, 1: a burst when the keyframe starts
    double fmin = 0, fmax = 0;  // particles per second, or per burst
    double vmin = 0, vmax = 0;  // speed, pixels per frame
    double amin = 0, amax = 0;  // particle angle, degrees
    double zmin = 1, zmax = 1;  // particle zoom
    double range = 0;           // spread of the flying direction, degrees either way
};
} // namespace emoteplayer
