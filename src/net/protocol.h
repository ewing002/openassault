#pragma once
// Packet format of the network game (docs/NETWORK_PLAN.md, milestone 3).
// Every datagram: a 12-byte header followed by the payload. All numbers are little-endian.
//   u32 magic ("OAN1"), u8 version, u8 type, u16 sender slot, u32 sequence, then the payload.
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace xa::net {

constexpr uint32_t kMagic = 0x314e414f;   // "OAN1" as little-endian bytes
constexpr uint8_t kVersion = 1;
constexpr size_t kHeaderSize = 12;

enum class MsgType : uint8_t {
    Hello = 1,      // joiner -> host: name, colour request, game version
    Welcome = 2,    // host -> joiner: the slot assigned, the game settings
    Reject = 3,     // host -> joiner: reason (text)
    Lobby = 4,      // host -> all: player list and settings
    Start = 5,      // host -> all: game starts at the given tick
    State = 6,      // everyone -> all: position, speed, angles, shield
    Shot = 7,       // a shot fired (position, direction, weapon)
    Hit = 8,        // damage to a participant (victim slot, shooter slot, amount)
    Kill = 9,       // shot down (victim, killer)
    Extra = 10,     // extra taken (extra kind, world index)
    Chat = 11,      // text message (scope, text)
    Leave = 12,     // a player leaves
    Ping = 13,
    Results = 14,   // game over: the final table
    Voice = 15,     // a voice message (slot, voice set, phrase number)
};

// Writes and reads fixed-size fields. Reading past the end sets ok() to false instead of crashing.
class Writer {
public:
    void u8(uint8_t v) { buf_.push_back(v); }
    void u16(uint16_t v) { u8(uint8_t(v)); u8(uint8_t(v >> 8)); }
    void u32(uint32_t v) { u16(uint16_t(v)); u16(uint16_t(v >> 16)); }
    void f32(float v) { uint32_t b; std::memcpy(&b, &v, 4); u32(b); }
    void str(const std::string& s) { u8(uint8_t(s.size() > 255 ? 255 : s.size())); buf_.insert(buf_.end(), s.begin(), s.begin() + (s.size() > 255 ? 255 : s.size())); }
    const std::vector<uint8_t>& bytes() const { return buf_; }
    std::vector<uint8_t>& bytes() { return buf_; }
private:
    std::vector<uint8_t> buf_;
};

class Reader {
public:
    Reader(const uint8_t* p, size_t n) : p_(p), n_(n) {}
    uint8_t u8() { if (i_ + 1 > n_) { ok_ = false; return 0; } return p_[i_++]; }
    uint16_t u16() { uint16_t a = u8(); return uint16_t(a | (u8() << 8)); }
    uint32_t u32() { uint32_t a = u16(); return a | (uint32_t(u16()) << 16); }
    float f32() { uint32_t b = u32(); float v; std::memcpy(&v, &b, 4); return v; }
    std::string str() { size_t n = u8(); if (i_ + n > n_) { ok_ = false; return {}; } std::string s(reinterpret_cast<const char*>(p_ + i_), n); i_ += n; return s; }
    bool ok() const { return ok_; }
    size_t left() const { return n_ - i_; }
private:
    const uint8_t* p_; size_t n_; size_t i_ = 0; bool ok_ = true;
};

struct Header {
    MsgType type = MsgType::Ping;
    uint16_t slot = 0;      // sender's slot (0 = host, 0xffff = not yet assigned)
    uint32_t seq = 0;       // per-sender sequence number
};

// Puts the header in front of the payload.
std::vector<uint8_t> encode(const Header& h, const std::vector<uint8_t>& payload);

// Reads the header. False if the packet is not ours (magic or version differ) or is too short.
bool decode(const uint8_t* data, size_t len, Header& h, Reader& payload);

} // namespace xa::net
