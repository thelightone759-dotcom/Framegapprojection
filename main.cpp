#include <Geode/Geode.hpp>
#include "FrameGapOverlay.hpp"

using namespace geode::prelude;

$on_mod(Loaded) {
    log::info("Frame Gap Projections scaffold loaded.");
    // TODO: verify 2.2091 hook/lifecycle before attaching Overlay to PlayLayer.
    // TODO: verify 2.2091 world-to-screen transform and camera coordinate space.
    // TODO: connect a verified collision/frame sampler to drawFrameGap(),
    //       drawDeathBoundaries(), and drawPassableLane().
}
