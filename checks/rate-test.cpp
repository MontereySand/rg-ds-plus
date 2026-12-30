#include "cpugov.h"
#include "ffspeed.h"
#include "gallery_rate.h"
#include <cassert>

int main() {
    using namespace bananads;
    assert(ff_speed_of("2") == 2 && ff_speed_of("") == 2);
    assert(ff_speed_of("3") == 3 && ff_speed_of("max") == 99);
    assert(ff_tenths(300, 60, 2) == 20 && ff_tenths(300, 60, 99) == 50);
    assert(ff_tenths(84, 60, 2) == 14 && ff_tenths(60, 60, 2) == 10);
    assert(!GovFeed::met_target(2, 109.9));
    assert(GovFeed::fast_needs_step(2, 109.9, .98, 1.2, false));
    assert(GovFeed::fast_needs_step(2, 57.6, .94, 1.1, false));
    assert(!GovFeed::fast_needs_step(2, 57.6, .94, 1.1, true));
    assert(!GovFeed::fast_needs_step(2, 111.5, .1, .2, false));
    assert(!GovFeed::fast_needs_step(2, 120, .94, 1.1, false));
    assert(!GovFeed::met_target(2, -1) && GovFeed::met_target(2, 119.8));
    assert(GovFeed::met_target(1, 59.9) && !GovFeed::met_target(1, 57.6));
}
