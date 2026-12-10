#pragma once
// Minimal non-blocking UDP socket for the network game (docs/NETWORK_PLAN.md, milestone 3).
// Winsock on Windows, BSD sockets elsewhere. No game logic here: packets are opaque byte vectors.
#include <cstdint>
#include <string>
#include <vector>

namespace xa::net {

struct Address {
    uint32_t ip = 0;        // IPv4, host order (127.0.0.1 = 0x7f000001)
    uint16_t port = 0;
    bool operator==(const Address& o) const { return ip == o.ip && port == o.port; }
};

// "a.b.c.d" or "a.b.c.d:port"; the default port is used when none is given. False if the text is not an address.
bool parseAddress(const std::string& text, uint16_t defaultPort, Address& out);
std::string formatAddress(const Address& a);

class UdpSocket {
public:
    UdpSocket() = default;
    UdpSocket(const UdpSocket&) = delete;
    UdpSocket& operator=(const UdpSocket&) = delete;
    ~UdpSocket();

    // Binds to the port (0 = any free port). Returns false and sets error() on failure.
    bool open(uint16_t port);
    void close();
    bool isOpen() const { return sock_ != 0; }
    uint16_t localPort() const { return localPort_; }

    bool send(const Address& to, const void* data, size_t len);
    // Reads one datagram if one waits. Returns false when none is ready (never blocks).
    bool receive(Address& from, std::vector<uint8_t>& out);

    const std::string& error() const { return error_; }

private:
    uintptr_t sock_ = 0;
    uint16_t localPort_ = 0;
    std::string error_;
};

} // namespace xa::net
