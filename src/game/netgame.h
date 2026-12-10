#pragma once
#include "../render/math.h"
#include "../assets/world.h"
#include "../assets/typ.h"
#include <algorithm>
#include <random>
#include <set>
#include <string>
#include <vector>

namespace xa {

// The network game's rules (original IPX game, docs/NETWORK.md), shared by the practice mode with bots and,
// later, play over the network. Slot 0 is the local player; the other slots are bots or remote players.
struct NetSettings {
    int objective = 1;          // 0x2e17d2: 1..3 = 5/10/15 kills, 4..6 = 5/10/15 minutes, 7 = unlimited
    int extras = 2;             // 0x2e17d4: 0 none, 1 no energy, 2 all
    bool radar = true;          // 0x2e17d3
    bool collision = true;      // 0x2e17d5
    bool teams = false;         // team play: the kills of a colour count together
};

struct NetPlace { Vec3 pos; float yaw = 0; int worldIndex = -1; };

struct NetPlayer {
    bool active = false, bot = false, tank = false;
    std::string name;
    int color = 0;              // 0 blue, 1 red, 2 yellow, 3 green (0x25c484); also the team
    int kills = 0, defeats = 0; // 0x259d10 / 0x259d08 (< 100)
    float shield = 9900.f;
    bool alive = true;          // false from being shot down until the respawn
    float deadTime = 0;         // seconds since shot down
    int lastAttacker = -1;      // slot of the last hit (for the kill credit)
    float lastHitAge = 1e9f;    // seconds since that hit
    Vec3 pos;                   // current position (radar, scoreboard, bots)
};

class NetGame {
public:
    static constexpr int kMaxPlayers = 4;
    static constexpr float kMaxShield = 9900.f;
    static constexpr float kRespawnDelay = 200.f / 70.f;   // 0x25391c = 200 ticks of the 70 Hz timer
    static constexpr float kPadCharge = 5.f * 70.f;        // 0x36c2e: +5 shield per tick on the own home pad
    static constexpr float kPadRadius = 9.f;               // touch distance of a home pad (game units)
    static constexpr float kCreditTime = 10.f;             // a crash this soon after a hit counts for the attacker

    NetSettings settings;
    NetPlayer players[kMaxPlayers];
    float elapsed = 0;          // seconds since the start (0x25c488)
    bool over = false;          // 0x25c514: objective reached or time up
    std::vector<NetPlace> starts[4], pads[4];   // per colour: NET_START_PLAYER_n, NET_START_HEAD_PLAYER_n
    std::mt19937 rng{12345};

    struct Event { int killer, victim; };       // shot down (killer -1: crash without a recent hit)
    std::vector<Event> events;                  // new since the last takeEvents()
    std::vector<Vec3> shieldPickups;            // shield extras still in the world (filled every step; bots fetch them)

    // Collects the start points and home pads of the visible landscape (sets: upper-case set names).
    void collectPlaces(const World& world, const TypeDB& types, const std::set<std::string>& sets, float unitScale);
    bool pickStart(int color, NetPlace& out);   // random own start point (0x41066 / 0x7176c)
    const NetPlace* pad(int color) const { return pads[color].empty() ? nullptr : &pads[color][0]; }
    bool onPad(int slot, Vec3 pos) const;

    int killLimit() const;      // 0 = none
    float timeLimit() const;    // seconds, 0 = none
    float timeLeft() const { float t = timeLimit(); return t > 0 ? std::max(0.f, t - elapsed) : 0.f; }

    // A hit from another participant (the shooter's machine decides about hits). Damage is halved, quartered for
    // a tank (0x976a4, message 0x4b). Returns true when this hit shot the victim down.
    bool hit(int victim, int attacker, float damage);
    // The victim is down (shield gone or crashed): kill credit (0x948a0) and the event.
    void shotDown(int victim, int attacker);
    void respawned(int slot) { players[slot].alive = true; players[slot].deadTime = 0; players[slot].shield = kMaxShield;
                               players[slot].lastAttacker = -1; players[slot].lastHitAge = 1e9f; }
    void update(float dt);      // clocks, end of the game (0x964e0)
    int leader() const;         // slot with the most kills (ties: fewer defeats), -1 if none
    std::vector<Event> takeEvents() { std::vector<Event> e; e.swap(events); return e; }
};

} // namespace xa
