#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include <fstream>
#include <unordered_map>

// Lightweight Address Library (v1 SE & v2 AE) binary parser
namespace AddrLib
{
    inline bool LookupMultiple(
        const std::string& binPath,
        const std::vector<uint64_t>& wantedIDs,
        std::unordered_map<uint64_t, uint64_t>& outRVAs)
    {
        std::ifstream ifs(binPath, std::ios::binary);
        if (!ifs.is_open()) return false;

        ifs.seekg(0, std::ios::end);
        std::streamoff fsize = ifs.tellg();
        if (fsize < 36) return false;
        ifs.seekg(0, std::ios::beg);

        std::vector<uint8_t> buf(static_cast<size_t>(fsize));
        if (!ifs.read(reinterpret_cast<char*>(buf.data()), fsize)) return false;

        size_t off = 0;
        auto readRaw = [&](void* dst, size_t n) -> bool {
            if (off + n > buf.size()) return false;
            std::memcpy(dst, buf.data() + off, n);
            off += n;
            return true;
        };

        int32_t fmt = 0;
        int32_t ver[4]{};
        int32_t nameLen = 0;
        if (!readRaw(&fmt, 4)) return false;
        if (fmt != 1 && fmt != 2) return false;
        if (!readRaw(ver, 16)) return false;
        if (!readRaw(&nameLen, 4) || nameLen < 0 || nameLen > 4096) return false;
        if (off + static_cast<size_t>(nameLen) > buf.size()) return false;
        off += static_cast<size_t>(nameLen);

        int32_t ptrSize = 0;
        int32_t addrCount = 0;
        if (!readRaw(&ptrSize, 4) || ptrSize <= 0) return false;
        if (!readRaw(&addrCount, 4) || addrCount <= 0) return false;

        uint64_t prevID = 0;
        uint64_t prevOff = 0;
        size_t found = 0;

        for (int32_t i = 0; i < addrCount; ++i) {
            uint8_t t = 0;
            if (!readRaw(&t, 1)) break;

            uint8_t lo = t & 0x0F;
            uint8_t hi = (t >> 4) & 0x0F;

            if (lo == 0) { if (!readRaw(&prevID, 8)) break; }
            else if (lo == 1) { prevID += 1; }
            else if (lo == 2) { uint8_t v = 0; if (!readRaw(&v, 1)) break; prevID += v; }
            else if (lo == 3) { uint8_t v = 0; if (!readRaw(&v, 1)) break; prevID -= v; }
            else if (lo == 4) { uint16_t v = 0; if (!readRaw(&v, 2)) break; prevID += v; }
            else if (lo == 5) { uint16_t v = 0; if (!readRaw(&v, 2)) break; prevID -= v; }
            else if (lo == 6) { uint16_t v = 0; if (!readRaw(&v, 2)) break; prevID = v; }
            else if (lo == 7) { uint32_t v = 0; if (!readRaw(&v, 4)) break; prevID = v; }
            else return false;

            if (hi & 8) prevOff /= static_cast<uint64_t>(ptrSize);
            uint8_t h = hi & 7;
            if (h == 0) { if (!readRaw(&prevOff, 8)) break; }
            else if (h == 1) { prevOff += 1; }
            else if (h == 2) { uint8_t v = 0; if (!readRaw(&v, 1)) break; prevOff += v; }
            else if (h == 3) { uint8_t v = 0; if (!readRaw(&v, 1)) break; prevOff -= v; }
            else if (h == 4) { uint16_t v = 0; if (!readRaw(&v, 2)) break; prevOff += v; }
            else if (h == 5) { uint16_t v = 0; if (!readRaw(&v, 2)) break; prevOff -= v; }
            else if (h == 6) { uint16_t v = 0; if (!readRaw(&v, 2)) break; prevOff = v; }
            else if (h == 7) { uint32_t v = 0; if (!readRaw(&v, 4)) break; prevOff = v; }
            else return false;
            if (hi & 8) prevOff *= static_cast<uint64_t>(ptrSize);

            for (uint64_t wid : wantedIDs) {
                if (prevID == wid && outRVAs.find(wid) == outRVAs.end()) {
                    outRVAs[wid] = prevOff;
                    ++found;
                }
            }
            if (found == wantedIDs.size()) break;
        }

        return found == wantedIDs.size();
    }
}
