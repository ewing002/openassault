#include "session.h"
#include <algorithm>

namespace xa::net {

bool isReliable(MsgType t) {
    return t == MsgType::Hit || t == MsgType::Kill || t == MsgType::Extra || t == MsgType::Chat ||
           t == MsgType::Leave || t == MsgType::Results || t == MsgType::Start || t == MsgType::Voice;
}

bool Session::host(uint16_t port, const std::string& name, bool tank, std::string& err) {
    close();
    if (!sock_.open(port)) { err = sock_.error(); return false; }
    role_ = Role::Host; mySlot_ = 0; myName_ = name; myTank_ = tank;
    info.slots[0] = {true, false, tank, name};
    return true;
}

void Session::reserveBots(int count, const std::vector<std::string>& names) {
    for (int s = 1; s < kSlots && count > 0; s++) {
        if (info.slots[s].used) continue;
        info.slots[s] = {true, true, false, size_t(s - 1) < names.size() ? names[size_t(s - 1)] : "BOT"};
        count--;
    }
}

void Session::startGame() {
    info.started = true;
    send(MsgType::Start, infoPayload(), true);
}

bool Session::join(const Address& hostAddr, const std::string& name, bool tank, std::string& err) {
    close();
    if (!sock_.open(0)) { err = sock_.error(); return false; }
    role_ = Role::Client; mySlot_ = -1; hostAddr_ = hostAddr; myName_ = name; myTank_ = tank;
    helloAt_ = -1;
    return true;
}

void Session::close() {
    if (role_ != Role::None && sock_.isOpen()) send(MsgType::Leave, {}, true);
    sock_.close();
    role_ = Role::None; mySlot_ = -1;
    for (auto& p : peers_) p = Peer{};
    for (auto& s : seen_) s.clear();
}

std::vector<uint8_t> Session::infoPayload() const {
    Writer w;
    w.str(info.map);
    w.u8(uint8_t(info.objective));
    w.u8(uint8_t((info.ceiling ? 1 : 0) | (info.started ? 2 : 0) | (info.collision ? 4 : 0)));
    w.u8(uint8_t(info.extras));
    for (const SlotInfo& s : info.slots) { w.u8(uint8_t((s.used ? 1 : 0) | (s.bot ? 2 : 0) | (s.tank ? 4 : 0))); w.str(s.name); }
    return w.bytes();
}

bool Session::readInfo(Reader& r) {
    GameInfo g;
    g.map = r.str();
    g.objective = r.u8();
    { const uint8_t f = r.u8(); g.ceiling = f & 1; g.started = f & 2; g.collision = f & 4; }
    g.extras = r.u8();
    for (SlotInfo& s : g.slots) { const uint8_t f = r.u8(); s.used = f & 1; s.bot = f & 2; s.tank = f & 4; s.name = r.str(); }
    if (!r.ok()) return false;
    info = g;
    return true;
}

void Session::sendTo(const Address& to, MsgType type, const std::vector<uint8_t>& payload) {
    Header h; h.type = type; h.slot = uint16_t(mySlot_ < 0 ? 0xffff : mySlot_); h.seq = ++seq_;
    const auto pkt = encode(h, payload);
    sock_.send(to, pkt.data(), pkt.size());
}

void Session::broadcastLobby() {
    const auto p = infoPayload();
    for (int s = 1; s < kSlots; s++) if (peers_[s].on) sendTo(peers_[s].addr, MsgType::Lobby, p);
}

void Session::send(MsgType type, const std::vector<uint8_t>& payload, bool reliable) {
    if (role_ == Role::None || (role_ == Role::Client && !welcomed())) return;
    Header h; h.type = type; h.slot = uint16_t(mySlot_); h.seq = ++seq_;
    const auto pkt = encode(h, payload);
    const int copies = reliable ? 3 : 1;
    for (int c = 0; c < copies; c++) {
        if (role_ == Role::Client) sock_.send(hostAddr_, pkt.data(), pkt.size());
        else for (int s = 1; s < kSlots; s++) if (peers_[s].on) sock_.send(peers_[s].addr, pkt.data(), pkt.size());
    }
}

bool Session::duplicate(int slot, uint32_t seq) {
    if (slot < 0 || slot >= kSlots) return true;
    auto& v = seen_[slot];
    if (std::find(v.begin(), v.end(), seq) != v.end()) return true;
    v.push_back(seq);
    if (v.size() > 64) v.erase(v.begin());
    return false;
}

int Session::peerOf(const Address& a) const {
    for (int s = 1; s < kSlots; s++) if (peers_[s].on && peers_[s].addr == a) return s;
    return -1;
}

double Session::silence(int slot, double now) const {
    if (role_ == Role::Client) return slot == 0 ? now - hostHeard_ : 0;
    return slot > 0 && slot < kSlots && peers_[slot].on ? now - peers_[slot].heard : 0;
}

std::vector<Packet> Session::poll(double now) {
    std::vector<Packet> out;
    if (role_ == Role::None) return out;
    if (role_ == Role::Client && !welcomed() && reject_.empty() && (helloAt_ < 0 || now - helloAt_ > 0.25)) {
        Writer w; w.str(myName_); w.u8(myTank_ ? 1 : 0);
        sendTo(hostAddr_, MsgType::Hello, w.bytes());
        helloAt_ = now;
    }
    Address from; std::vector<uint8_t> buf;
    while (sock_.receive(from, buf)) {
        Header h; Reader r(nullptr, 0);
        if (!decode(buf.data(), buf.size(), h, r)) continue;
        if (role_ == Role::Host) {
            int slot = peerOf(from);
            if (h.type == MsgType::Hello) {
                if (slot < 0) {
                    const std::string name = r.str(); const bool tank = r.u8() != 0;
                    for (int s = 1; s < kSlots && slot < 0; s++) if (!info.slots[s].used) slot = s;
                    if (slot < 0) { Writer w; w.str("game full"); sendTo(from, MsgType::Reject, w.bytes()); continue; }
                    peers_[slot] = {true, from, now};
                    info.slots[slot] = {true, false, tank, name.empty() ? "PLAYER" : name};
                    seen_[slot].clear();
                }
                peers_[slot].heard = now;
                Writer w; w.u8(uint8_t(slot));
                const auto ip = infoPayload();
                w.bytes().insert(w.bytes().end(), ip.begin(), ip.end());
                sendTo(from, MsgType::Welcome, w.bytes());
                broadcastLobby();
                continue;
            }
            if (slot < 0 || h.slot != slot) continue;     // unknown machine or a forged slot
            peers_[slot].heard = now;
            if (h.type == MsgType::Ping) continue;
            if (isReliable(h.type) && duplicate(slot, h.seq)) continue;
            for (int s = 1; s < kSlots; s++)              // relay to the other clients (the original sent to everyone)
                if (s != slot && peers_[s].on) sock_.send(peers_[s].addr, buf.data(), buf.size());
            if (h.type == MsgType::Leave) {
                peers_[slot] = Peer{}; info.slots[slot] = SlotInfo{}; left_.push_back(slot); broadcastLobby();
                continue;
            }
            out.push_back({h, std::vector<uint8_t>(buf.begin() + long(kHeaderSize), buf.end())});
        } else {
            if (!(from == hostAddr_)) continue;
            hostHeard_ = now;
            if (h.type == MsgType::Welcome) {
                const int slot = r.u8();
                if (readInfo(r) && slot > 0 && slot < kSlots) mySlot_ = slot;
                continue;
            }
            if (h.type == MsgType::Reject) { reject_ = r.str(); continue; }
            if (h.type == MsgType::Lobby || h.type == MsgType::Start) { readInfo(r); continue; }
            if (h.slot >= kSlots || int(h.slot) == mySlot_) continue;
            if (isReliable(h.type) && duplicate(h.slot, h.seq)) continue;
            if (h.type == MsgType::Leave) { left_.push_back(h.slot); continue; }
            if (h.type == MsgType::Ping) continue;
            out.push_back({h, std::vector<uint8_t>(buf.begin() + long(kHeaderSize), buf.end())});
        }
    }
    if (role_ == Role::Host) {
        for (int s = 1; s < kSlots; s++)              // a silent client is out of the game (original: 1500 ticks)
            if (peers_[s].on && now - peers_[s].heard > kDropAfter) {
                peers_[s] = Peer{}; info.slots[s] = SlotInfo{}; left_.push_back(s); broadcastLobby();
            }
        if (now - lobbyAt_ > 2.0) { lobbyAt_ = now; broadcastLobby(); }
    } else if (welcomed() && now - helloAt_ > 1.0) {   // keep-alive for the host while the game runs
        sendTo(hostAddr_, MsgType::Ping, {});
        helloAt_ = now;
    }
    return out;
}

} // namespace xa::net
