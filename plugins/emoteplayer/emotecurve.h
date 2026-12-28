// SPDX-License-Identifier: GPL-3.0-or-later
// Easing curves and movement paths of motion keyframes, as the original
// motionplayer.dll evaluates them.
#pragma once

#include <algorithm>
#include <cstddef>
#include <vector>

namespace emoteplayer
{
    // ccc/occ/acc/zcc/scc: cubic Bezier segments (3n+1 control points) mapping
    // the time ratio (x) to the progress of the value (y).
    struct EmoteCurve
    {
        std::vector<double> x, y;

        bool valid() const { return x.size() >= 4 && x.size() % 3 == 1 && y.size() == x.size(); }

        static double bezier(const double* p, double u)
        {
            const double v = 1.0 - u;
            return v * v * v * p[0] + 3 * v * v * u * p[1] + 3 * v * u * u * p[2] + u * u * u * p[3];
        }

        double eval(double ratio) const
        {
            if (!valid())
                return ratio;
            if (ratio <= x.front())
                return y.front();
            if (ratio >= x.back())
                return y.back();
            size_t i = 0;
            while (i + 4 < x.size() && x[i + 3] < ratio)
                i += 3;
            double lo = 0.0, hi = 1.0;
            for (int step = 0; step < 32; ++step)
            {
                const double mid = (lo + hi) * 0.5;
                (bezier(&x[i], mid) < ratio ? lo : hi) = mid;
            }
            return bezier(&y[i], (lo + hi) * 0.5);
        }
    };

    // The speed table of one path segment: a cubic spline with second
    // derivatives p, mapping time in the segment to the Bezier parameter.
    struct EmoteSpline
    {
        std::vector<double> x, y, p;

        bool valid() const { return x.size() >= 2 && y.size() == x.size() && p.size() == x.size(); }

        double eval(double at) const
        {
            if (!valid())
                return at;
            if (at <= x.front())
                return y.front();
            if (at >= x.back())
                return y.back();
            size_t i = 0;
            while (i + 2 < x.size() && x[i + 1] < at)
                ++i;
            const double h = x[i + 1] - x[i];
            if (h <= 0)
                return y[i];
            const double b = (at - x[i]) / h, a = 1.0 - b;
            return a * y[i] + b * y[i + 1] +
                   ((a * a * a - a) * p[i] + (b * b * b - b) * p[i + 1]) * h * h / 6.0;
        }
    };

    // cp: the shape of the movement between two keyframes, in a frame where the
    // start is (0, 0) and the end is (1, 0).
    struct EmotePath
    {
        std::vector<double> x, y; // 3n+1 control points
        std::vector<double> t;    // n+1 times at which the segments meet
        std::vector<EmoteSpline> s;

        bool valid() const
        {
            return x.size() >= 4 && x.size() % 3 == 1 && y.size() == x.size() &&
                   t.size() == (x.size() - 1) / 3 + 1;
        }

        void eval(double ratio, double& along, double& across) const
        {
            size_t i = 0;
            while (i + 2 < t.size() && t[i + 1] < ratio)
                ++i;
            const double span = t[i + 1] - t[i];
            double u = span > 0 ? (ratio - t[i]) / span : 0.0;
            if (i < s.size())
                u = s[i].eval(u);
            along = EmoteCurve::bezier(&x[i * 3], u);
            across = EmoteCurve::bezier(&y[i * 3], u);
        }
    };

    struct EmoteFrameCurves
    {
        EmoteCurve coord, opacity, angle, zoom, slant; // ccc, occ, acc, zcc, scc
        EmotePath path;                                // cp
    };
}
