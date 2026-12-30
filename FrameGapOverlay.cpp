#include "FrameGapOverlay.hpp"

using namespace geode::prelude;

namespace framegap {

namespace {
cocos2d::CCPoint toCC(Point p) {
    return {p.x, p.y};
}

constexpr cocos2d::ccColor4F SAFE_BLUE  = {0.10f, 0.48f, 1.00f, 0.78f};
constexpr cocos2d::ccColor4F SAFE_GREEN = {0.24f, 0.82f, 0.38f, 0.78f};
constexpr cocos2d::ccColor4F DEATH_RED  = {1.00f, 0.12f, 0.12f, 0.90f};
constexpr cocos2d::ccColor4F DEATH_ORANGE = {1.00f, 0.48f, 0.08f, 0.92f};
}

Overlay* Overlay::create() {
    auto ret = new Overlay();
    if (ret && ret->init()) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool Overlay::init() {
    if (!CCNode::init())
        return false;

    m_draw = cocos2d::CCDrawNode::create();
    if (!m_draw)
        return false;

    m_draw->setPosition({0.f, 0.f});
    this->addChild(m_draw, 10000);
    this->setID("framegap-projections-overlay");
    this->setVisible(false); // Enable only after a verified in-game attachment hook.
    return true;
}

void Overlay::clear() {
    if (m_draw)
        m_draw->clear();
}

void Overlay::drawPolyline(
    const std::vector<Point>& points,
    float thickness,
    const cocos2d::ccColor4F& color
) {
    if (!m_draw || points.size() < 2)
        return;

    for (size_t i = 1; i < points.size(); ++i) {
        m_draw->drawSegment(
            toCC(points[i - 1]),
            toCC(points[i]),
            thickness * 0.5f,
            color
        );
    }
}

void Overlay::drawFrameGap(const std::vector<CorridorSample>& samples) {
    if (!m_draw || samples.size() < 2)
        return;

    std::vector<Point> upper;
    std::vector<Point> lower;
    upper.reserve(samples.size());
    lower.reserve(samples.size());

    // This is a visual corridor ribbon around a supplied centerline.
    // A real implementation must calculate normals from the path direction
    // and feed accurate world-to-screen coordinates here.
    for (const auto& s : samples) {
        upper.push_back({s.center.x, s.center.y + s.halfWidth});
        lower.push_back({s.center.x, s.center.y - s.halfWidth});
    }

    drawPolyline(upper, 5.0f, SAFE_BLUE);
    drawPolyline(lower, 5.0f, SAFE_GREEN);
}

void Overlay::drawDeathBoundaries(
    const std::vector<BoundarySegment>& segments
) {
    if (!m_draw)
        return;

    for (const auto& seg : segments) {
        m_draw->drawSegment(
            toCC(seg.from), toCC(seg.to), 3.0f, DEATH_RED
        );
    }
}

void Overlay::drawPassableLane(
    const std::vector<BoundarySegment>& segments
) {
    if (!m_draw)
        return;

    for (const auto& seg : segments) {
        m_draw->drawSegment(
            toCC(seg.from), toCC(seg.to), 1.5f, DEATH_ORANGE
        );
    }
}

} // namespace framegap
