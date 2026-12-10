#pragma once
#include "heli.h"
#include "netgame.h"
#include "collision.h"
#include <random>

namespace xa {

// A computer opponent for the network game's practice mode (not in the original: there the other vehicles were
// people). It drives the same vehicle physics as the player through HeliInput and fires like a player.
struct BotOrders {
    HeliInput in;
    bool gun = false, rocket = false;
    Vec3 aim{0, 1, 0};          // unit direction of the shots
};

class Bot {
public:
    int slot = 1;
    int skill = 1;              // 0 easy, 1 normal, 2 hard
    BotOrders think(const Heli& self, const NetGame& game, const CollisionWorld& coll, float dt, std::mt19937& rng);
    int target() const { return target_; }
    void reset() { target_ = -1; retarget_ = 0; retreat_ = false; }

private:
    int target_ = -1;
    float retarget_ = 0, jinkT_ = 0, jinkDir_ = 1, rocketCool_ = 3, aimT_ = 0;
    bool retreat_ = false;
    Vec3 lastTargetPos_; bool haveLast_ = false; Vec3 targetVel_;
    Vec3 aimErr_;
};

} // namespace xa
