#pragma once

#include <Geode/Geode.hpp>
#include <vector>

namespace framegap {

struct Point {
    float x = 0.f;
    float y = 0.f;
};

// A sampled centerline and half-width describe a candidate safe corridor.
// These values must come from a verified collision/frame simulation source;
// this scaffold does not infer Geometry Dash hitboxes by itself.
struct CorridorSample {
    Point center;
    float halfWidth = 0.f;
};

struct BoundarySegment {
    Point from;
    Point to;
};

class Overlay final : public cocos2d::CCNode {
public:
    static Overlay* create();

    bool init() override;
    void clear();

    // Blue/green safe-corridor visualization (Frame Gaps).
    void drawFrameGap(const std::vector<CorridorSample>& samples);

    // Red/orange collision-boundary projections (Accurate Gaps).
    void drawDeathBoundaries(const std::vector<BoundarySegment>& segments);

    // Narrow inner lane between two projected boundaries.
    void drawPassableLane(const std::vector<BoundarySegment>& segments);

private:
    cocos2d::CCDrawNode* m_draw = nullptr;
    void drawPolyline(const std::vector<Point>& points,
                      float thickness,
                      const cocos2d::ccColor4F& color);
};

} // namespace framegap
