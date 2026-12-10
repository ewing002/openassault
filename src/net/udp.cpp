#include "udp.h"

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#if defined(_WIN32)
#  define WIN32_LEAN_AND_MEAN
#  include <winsock2.h>
#  include <ws2tcpip.h>
#  pragma comment(lib, "ws2_32.lib")
#  define XA_CLOSE closesocket
#  define XA_INVALID INVALID_SOCKET
#  define SOCKET_T SOCKET
#else
#  include <arpa/inet.h>
#  include <fcntl.h>
#  include <netinet/in.h>
#  include <sys/socket.h>
#  include <unistd.h>
#  define XA_CLOSE ::close
#  define XA_INVALID (-1)
#  define SOCKET_T int
#endif

namespace xa::net {

namespace {
bool g_started = false;

// Winsock is started once, on the first socket.
bool startNetwork(std::string& err) {
#if defined(_WIN32)
    if (!g_started) {
        WSADATA wsa;
        if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) { err = "WSAStartup failed"; return false; }
        g_started = true;
    }
#else
    g_started = true;
#endif
    (void)err;
    return true;
}

int lastError() {
#if defined(_WIN32)
    return WSAGetLastError();
#else
    return errno;
#endif
}
}

bool parseAddress(const std::string& text, uint16_t defaultPort, Address& out) {
    std::string host = text;
    uint16_t port = defaultPort;
    if (size_t c = text.rfind(':'); c != std::string::npos) {
        host = text.substr(0, c);
        const long p = std::strtol(text.c_str() + c + 1, nullptr, 10);
        if (p <= 0 || p > 65535) return false;
        port = uint16_t(p);
    }
    unsigned a, b, c, d;
    if (std::sscanf(host.c_str(), "%u.%u.%u.%u", &a, &b, &c, &d) != 4) return false;
    if (a > 255 || b > 255 || c > 255 || d > 255) return false;
    out.ip = (a << 24) | (b << 16) | (c << 8) | d;
    out.port = port;
    return true;
}

std::string formatAddress(const Address& a) {
    char buf[32];
    std::snprintf(buf, sizeof buf, "%u.%u.%u.%u:%u", (a.ip >> 24) & 255, (a.ip >> 16) & 255, (a.ip >> 8) & 255, a.ip & 255, unsigned(a.port));
    return buf;
}

UdpSocket::~UdpSocket() { close(); }

bool UdpSocket::open(uint16_t port) {
    close();
    if (!startNetwork(error_)) return false;
    const auto s = socket(AF_INET, SOCK_DGRAM, 0);
    if (s == XA_INVALID) { error_ = "socket() failed"; return false; }
    sockaddr_in sa{};
    sa.sin_family = AF_INET;
    sa.sin_addr.s_addr = htonl(INADDR_ANY);
    sa.sin_port = htons(port);
    if (bind(s, reinterpret_cast<sockaddr*>(&sa), sizeof sa) != 0) {
        error_ = "bind() failed (port " + std::to_string(port) + " in use?)";
        XA_CLOSE(s);
        return false;
    }
    // non-blocking: the game loop polls once per frame
#if defined(_WIN32)
    u_long mode = 1;
    ioctlsocket(s, FIONBIO, &mode);
#else
    fcntl(s, F_SETFL, fcntl(s, F_GETFL, 0) | O_NONBLOCK);
#endif
    socklen_t len = sizeof sa;
    getsockname(s, reinterpret_cast<sockaddr*>(&sa), &len);
    localPort_ = ntohs(sa.sin_port);
    sock_ = uintptr_t(s);
    return true;
}

void UdpSocket::close() {
    if (sock_) XA_CLOSE(SOCKET_T(sock_));
    sock_ = 0;
    localPort_ = 0;
}

bool UdpSocket::send(const Address& to, const void* data, size_t len) {
    if (!sock_) return false;
    sockaddr_in sa{};
    sa.sin_family = AF_INET;
    sa.sin_addr.s_addr = htonl(to.ip);
    sa.sin_port = htons(to.port);
    const int n = sendto(SOCKET_T(sock_), static_cast<const char*>(data), int(len), 0, reinterpret_cast<sockaddr*>(&sa), sizeof sa);
    if (n < 0) { error_ = "sendto failed: " + std::to_string(lastError()); return false; }
    return size_t(n) == len;
}

bool UdpSocket::receive(Address& from, std::vector<uint8_t>& out) {
    if (!sock_) return false;
    uint8_t buf[2048];
    sockaddr_in sa{};
    socklen_t slen = sizeof sa;
    const int n = recvfrom(SOCKET_T(sock_), reinterpret_cast<char*>(buf), sizeof buf, 0, reinterpret_cast<sockaddr*>(&sa), &slen);
    if (n < 0) return false;   // nothing waiting (or a transient error): try again next frame
    from.ip = ntohl(sa.sin_addr.s_addr);
    from.port = ntohs(sa.sin_port);
    out.assign(buf, buf + n);
    return true;
}

} // namespace xa::net
