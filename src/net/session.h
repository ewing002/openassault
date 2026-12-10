#pragma once
// The network game's session (docs/NETWORK_PLAN.md, milestone 3): host or client, slots, the player list, relaying
// and timeouts. Star topology: clients talk to the host only, the host passes their packets on to the others.
// No game logic here: game packets (State, Shot, Hit, Kill ...) are handed to the caller.
#include "protocol.h"
#include "udp.h"
#include <string>
#include <vector>

namespace xa::net {

constexpr uint16_t kDefaultPort = 27515;
constexpr int kSlots = 4;
constexpr float kLostAfter = 300.f / 70.f;      // original 0x976a4: 300 ticks without a message: "lost connection"
constexpr float kDropAfter = 1500.f / 70.f;     // 1500 ticks: the player is out of the game

struct SlotInfo { bool used = false, bot = false, tank = false; std::string name; };
struct GameInfo {
    std::string map;
    int objective = 1;          // as NetSettings::objective
    bool ceiling = true;        // the landscape's height limit
    int extras = 2;             // 0 none, 1 without energy, 2 all
    bool collision = true;      // the vehicles collide
    bool started = false;       // the host has started the game (late joiners go straight in)
    SlotInfo slots[kSlots];
};

struct Packet { Header h; std::vector<uint8_t> payload; };

class Session {
public:
    enum class Role { None, Host, Client };

    // Host: binds the port, takes slot 0. Bots, if any, are reserved with reserveBots().
    bool host(uint16_t port, const std::string& name, bool tank, std::string& err);
    void reserveBots(int count, const std::vector<std::string>& names);
    void startGame();           // host: the game begins (Start to everyone; later Lobby packets say so too)
    // Client: binds any port and starts asking the host for a slot (poll() repeats the request).
    bool join(const Address& hostAddr, const std::string& name, bool tank, std::string& err);
    void close();

    Role role() const { return role_; }
    int mySlot() const { return mySlot_; }
    bool welcomed() const { return mySlot_ >= 0; }
    const std::string& rejected() const { return reject_; }
    GameInfo info;              // the host's copy is the master; clients get it with Welcome / Lobby

    // Call often (every frame) with a wall clock in seconds. Handles the joining, the player list, relaying and
    // timeouts; returns the game packets that arrived (duplicates of reliable messages removed).
    std::vector<Packet> poll(double now);
    // Sends a game packet from this machine: a client to the host, the host to every client.
    // Reliable messages are sent three times (the receivers drop the copies).
    void send(MsgType type, const std::vector<uint8_t>& payload, bool reliable = false);
    std::vector<int> takeLeft() { std::vector<int> v; v.swap(left_); return v; }   // slots that left / were dropped
    bool hostLost(double now) const { return role_ == Role::Client && welcomed() && now - hostHeard_ > kDropAfter; }
    double silence(int slot, double now) const;   // seconds since the slot's machine was heard (host: per client)
    uint16_t localPort() const { return sock_.localPort(); }

private:
    struct Peer { bool on = false; Address addr; double heard = 0; };
    UdpSocket sock_;
    Role role_ = Role::None;
    int mySlot_ = -1;
    uint32_t seq_ = 0;
    Address hostAddr_;
    double hostHeard_ = 0, helloAt_ = -1, lobbyAt_ = 0;
    Peer peers_[kSlots];
    std::string myName_, reject_;
    bool myTank_ = false;
    std::vector<uint32_t> seen_[kSlots];          // recent sequence numbers of reliable messages per sender
    std::vector<int> left_;

    std::vector<uint8_t> infoPayload() const;
    bool readInfo(Reader& r);
    void sendTo(const Address& to, MsgType type, const std::vector<uint8_t>& payload);
    void broadcastLobby();
    bool duplicate(int slot, uint32_t seq);
    int peerOf(const Address& a) const;
};

bool isReliable(MsgType t);

} // namespace xa::net
