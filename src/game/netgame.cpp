#include "netgame.h"
#include <cctype>
#include <cmath>

namespace xa {

void NetGame::collectPlaces(const World& world, const TypeDB& types, const std::set<std::string>& sets, float unitScale) {
    for (int c = 0; c < 4; c++) { starts[c].clear(); pads[c].clear(); }
    const std::string startB = "NET_START_PLAYER_", headB = "NET_START_HEAD_PLAYER_";
    for (size_t i = 0; i < world.objects().size(); i++) {
        const WorldObject& o = world.objects()[i];
        const ObjectType* t = types.get(o.objClass);
        if (!t) continue;
        std::string su = o.set;
        for (auto& ch : su) ch = char(std::toupper((unsigned char)ch));
        if (!sets.empty() && !sets.count(su)) continue;
        const std::string& b = t->behavior;
        const bool isStart = b.size() == startB.size() + 1 && b.compare(0, startB.size(), startB) == 0;
        const bool isHead = b.size() == headB.size() + 1 && b.compare(0, headB.size(), headB) == 0;
        if (!isStart && !isHead) continue;
        const int c = b.back() - '1';
        if (c < 0 || c > 3) continue;
        NetPlace p;
        p.pos = {float(o.pos[0]) * unitScale, float(o.pos[1]) * unitScale, float(o.pos[2]) * unitScale};
        p.yaw = -float(o.angle[4]) * 6.2831853f / 4096.f;      // placement angles turn clockwise
        p.worldIndex = int(i);
        (isStart ? starts[c] : pads[c]).push_back(p);
    }
}

bool NetGame::pickStart(int color, NetPlace& out) {
    const std::vector<NetPlace>* list = &starts[color & 3];
    if (list->empty())   // a map without points for this colour: any start point
        for (int c = 0; c < 4 && list->empty(); c++) list = &starts[c];
    if (list->empty()) return false;
    out = (*list)[std::uniform_int_distribution<size_t>(0, list->size() - 1)(rng)];
    return true;
}

bool NetGame::onPad(int slot, Vec3 pos) const {
    for (const NetPlace& p : pads[players[slot].color & 3]) {
        Vec3 d = pos - p.pos;
        if (d.x * d.x + d.y * d.y < kPadRadius * kPadRadius && std::fabs(d.z) < 12.f) return true;
    }
    return false;
}

int NetGame::killLimit() const {
    return settings.objective >= 1 && settings.objective <= 3 ? settings.objective * 5 : 0;
}

float NetGame::timeLimit() const {
    return settings.objective >= 4 && settings.objective <= 6 ? float(settings.objective - 3) * 5.f * 60.f : 0.f;
}

bool NetGame::hit(int victim, int attacker, float damage) {
    NetPlayer& v = players[victim];
    if (!v.active || !v.alive || damage <= 0) return false;
    if (attacker >= 0 && attacker != victim) { v.lastAttacker = attacker; v.lastHitAge = 0; }
    v.shield -= damage * (v.tank ? 0.25f : 0.5f);
    if (v.shield > 0) return false;
    v.shield = 0;
    shotDown(victim, attacker);
    return true;
}

void NetGame::shotDown(int victim, int attacker) {
    NetPlayer& v = players[victim];
    if (!v.alive) return;
    if (attacker < 0 && v.lastAttacker >= 0 && v.lastHitAge < kCreditTime) attacker = v.lastAttacker;
    v.alive = false; v.deadTime = 0; v.shield = 0;
    if (v.defeats < 99) v.defeats++;
    if (attacker >= 0 && attacker != victim && players[attacker].active) {
        NetPlayer& k = players[attacker];
        const bool teammate = settings.teams && k.color == v.color;
        if (!teammate && k.kills < 99) k.kills++;   // a team mate's kill only sets a flag in the original (0x25c4f4)
    } else attacker = -1;
    events.push_back({attacker, victim});
}

void NetGame::update(float dt) {
    if (over) return;
    elapsed += dt;
    for (NetPlayer& p : players) {
        if (!p.active) continue;
        p.lastHitAge += dt;
        if (!p.alive) p.deadTime += dt;
    }
    if (int lim = killLimit()) {
        for (int i = 0; i < kMaxPlayers && !over; i++) {
            if (!players[i].active) continue;
            int k = 0;
            if (settings.teams) { for (const NetPlayer& q : players) if (q.active && q.color == players[i].color) k += q.kills; }
            else k = players[i].kills;
            if (k >= lim) over = true;
        }
    }
    if (float t = timeLimit(); t > 0 && elapsed >= t) over = true;
}

int NetGame::leader() const {
    int best = -1;
    for (int i = 0; i < kMaxPlayers; i++) {
        if (!players[i].active) continue;
        if (best < 0 || players[i].kills > players[best].kills ||
            (players[i].kills == players[best].kills && players[i].defeats < players[best].defeats)) best = i;
    }
    return best;
}

} // namespace xa
