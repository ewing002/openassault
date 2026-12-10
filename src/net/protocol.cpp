#include "protocol.h"

namespace xa::net {

std::vector<uint8_t> encode(const Header& h, const std::vector<uint8_t>& payload) {
    Writer w;
    w.u32(kMagic);
    w.u8(kVersion);
    w.u8(uint8_t(h.type));
    w.u16(h.slot);
    w.u32(h.seq);
    std::vector<uint8_t> out = w.bytes();
    out.insert(out.end(), payload.begin(), payload.end());
    return out;
}

bool decode(const uint8_t* data, size_t len, Header& h, Reader& payload) {
    if (len < kHeaderSize) return false;
    Reader r(data, kHeaderSize);
    if (r.u32() != kMagic) return false;
    if (r.u8() != kVersion) return false;
    const uint8_t type = r.u8();
    if (type < uint8_t(MsgType::Hello) || type > uint8_t(MsgType::Results)) return false;
    h.type = MsgType(type);
    h.slot = r.u16();
    h.seq = r.u32();
    payload = Reader(data + kHeaderSize, len - kHeaderSize);
    return r.ok();
}

} // namespace xa::net
