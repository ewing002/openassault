#include "bot.h"
#include <algorithm>
#include <cmath>

namespace xa {

namespace {
float wrapAngle(float a) {
    while (a > 3.14159265f) a -= 6.2831853f;
    while (a < -3.14159265f) a += 6.2831853f;
    return a;
}
float len2d(Vec3 v) { return std::sqrt(v.x * v.x + v.y * v.y); }
}

BotOrders Bot::think(const Heli& self, const NetGame& game, const CollisionWorld& coll, float dt, std::mt19937& rng) {
    BotOrders o;
    const NetPlayer& me = game.players[slot];
    std::uniform_real_distribution<float> u01(0.f, 1.f);
    if (!me.alive) return o;

    // retreat to the own home pad when the shield is low, back to the fight when it is nearly full
    const NetPlace* pad = game.pad(me.color);
    if (pad && me.shield < 2500.f) retreat_ = true;
    if (retreat_ && (!pad || me.shield > 8500.f)) retreat_ = false;

    // target: the nearest living opponent, chosen again every 1.5 s
    retarget_ -= dt;
    if (target_ >= 0 && (!game.players[target_].active || !game.players[target_].alive)) target_ = -1;
    if (retarget_ <= 0 || target_ < 0) {
        retarget_ = 1.5f;
        float best = 1e30f; int pick = -1;
        for (int i = 0; i < NetGame::kMaxPlayers; i++) {
            const NetPlayer& p = game.players[i];
            if (i == slot || !p.active || !p.alive) continue;
            if (game.settings.teams && p.color == me.color) continue;
            Vec3 d = p.pos - self.pos;
            float dd = dot(d, d);
            if (dd < best) { best = dd; pick = i; }
        }
        if (pick != target_) haveLast_ = false;
        target_ = pick;
    }
    Vec3 tpos = self.pos;
    if (target_ >= 0) {
        tpos = game.players[target_].pos;
        if (haveLast_ && dt > 0) targetVel_ = targetVel_ * 0.8f + (tpos - lastTargetPos_) * (0.2f / dt);
        else targetVel_ = {0, 0, 0};
        lastTargetPos_ = tpos; haveLast_ = true;
    }

    // shield extras: a bot short of shield fetches the nearest one within 500 units (not while retreating)
    const Vec3* seek = nullptr;
    if (!retreat_ && me.shield < 6000.f) {
        float best = 500.f;
        for (const Vec3& e : game.shieldPickups) {
            Vec3 d = e - self.pos;
            const float dd = std::sqrt(dot(d, d));
            if (dd < best) { best = dd; seek = &e; }
        }
    }
    const bool attack = !retreat_ && target_ >= 0;
    Vec3 goal = retreat_ && pad ? pad->pos : seek ? *seek : attack ? tpos : self.pos + self.forwardDir() * 50.f;
    Vec3 d = goal - self.pos;
    const float dist = len2d(d);
    const float yawTo = std::atan2(-d.x, d.y);
    const float err = wrapAngle(yawTo - self.yaw);
    o.in.yawRate = std::clamp(err * 2.5f, -1.6f, 1.6f);

    // speed: close in, keep some distance in a fight, slow down over the pad
    if (retreat_) o.in.forward = dist > 40.f ? 1.f : dist > 6.f ? 0.35f : 0.f;
    else if (seek) o.in.forward = dist > 12.f ? 1.f : 0.3f;
    else if (attack) o.in.forward = dist > 140.f ? 1.f : dist > 60.f ? 0.5f : -0.4f;
    else o.in.forward = 0.6f;
    if (std::fabs(err) > 1.2f) o.in.forward = std::min(o.in.forward, 0.2f);

    // dodging sideways in a fight
    jinkT_ -= dt;
    if (jinkT_ <= 0) { jinkT_ = 1.2f + 2.f * u01(rng); jinkDir_ = u01(rng) < 0.5f ? -1.f : 1.f; }
    if (attack && dist < 250.f) o.in.strafe = 0.6f * jinkDir_;

    if (self.tank) {                 // a tank drives on the ground: no lift, no sideways jinks; backs off and turns at obstacles
        o.in.lift = 0; o.in.strafe = 0;
        Vec3 hit; int owner = -1;
        const Vec3 eye = self.pos + Vec3{0, 0, 1.f};
        if (coll.raycast(eye, eye + self.forwardDir() * 14.f, hit, owner)) { o.in.forward = -0.5f; o.in.yawRate = 1.6f * jinkDir_; }
    } else {
    // height: above the ground and the ground ahead, level with the target in a fight, down onto the pad
    const float ground = coll.groundBelow(self.pos + Vec3{0, 0, 2});
    const float ahead = coll.groundBelow(self.pos + self.forwardDir() * 35.f + Vec3{0, 0, 30});
    float want = (ground > -1e8f ? ground : self.pos.z - 20.f) + 18.f;
    if (ahead > -1e8f) want = std::max(want, ahead + 14.f);
    if (attack) want = std::max(want, tpos.z + 2.f);
    if (retreat_ && pad && dist < 12.f) want = pad->pos.z + self.clearance + 0.5f;
    o.in.lift = std::clamp((want - self.pos.z) / 6.f, -1.f, 1.f);
    {   // something straight ahead: climb instead of flying into it
        Vec3 hit; int owner = -1;
        if (coll.raycast(self.pos, self.pos + self.forwardDir() * 30.f, hit, owner)) { o.in.lift = 1.f; o.in.forward = std::min(o.in.forward, 0.f); }
    }
    }

    if (!attack) return o;
    // shooting: roughly facing the target, in range and in sight; aim with a lead and a skill-dependent error
    Vec3 dd = tpos - self.pos;
    const float range = std::sqrt(dot(dd, dd));
    const float facing = skill >= 2 ? 0.16f : skill == 1 ? 0.12f : 0.08f;
    bool sight = true;
    {
        Vec3 hit; int owner = -1;
        if (coll.raycast(self.pos, tpos, hit, owner)) { Vec3 hd = hit - self.pos; sight = std::sqrt(dot(hd, hd)) > range - 4.f; }
    }
    aimT_ -= dt;
    if (aimT_ <= 0) {
        aimT_ = 0.4f;
        const float spread = skill >= 2 ? 0.02f : skill == 1 ? 0.045f : 0.08f;
        aimErr_ = {(u01(rng) - 0.5f) * 2.f * spread, (u01(rng) - 0.5f) * 2.f * spread, (u01(rng) - 0.5f) * 2.f * spread};
    }
    const float lead = skill >= 1 ? range / 300.f : 0.f;   // shot flight time (bullets are fast; a rough lead)
    Vec3 aimAt = tpos + targetVel_ * lead;
    o.aim = normalize(normalize(aimAt - self.pos) + aimErr_);
    if (sight && range < 260.f && std::fabs(err) < facing) o.gun = true;
    rocketCool_ -= dt;
    if (sight && range < 350.f && range > 40.f && std::fabs(err) < 0.06f && rocketCool_ <= 0) {
        o.rocket = true;
        rocketCool_ = (skill >= 2 ? 3.f : skill == 1 ? 5.f : 8.f) + 3.f * u01(rng);
    }
    return o;
}

} // namespace xa
