#pragma once
#include <stdint.h>

namespace profile {
constexpr uint32_t build = 1794606036u;
constexpr uint32_t jason = 0x257E5BACu, lucia = 0x2FE5AF54u;
constexpr uint64_t loading = 0x6F9A64F38E2B40A7ull, switching = 0xAD6886E212DF34E0ull;
constexpr uint64_t ped = 0x6471F11FF69D8A77ull, exists = 0xD1F0E9882BD42914ull;
constexpr uint64_t getScore = 0xDBC5FD94E329B1B7ull, setScore = 0x4FA3A918D3A62600ull;
constexpr uint64_t getCondition = 0x8E7E5529D775CC9Full, setCondition = 0xB99BA0E3611EFFBBull;
constexpr uint64_t getLevel = 0x6FD083FFCF8D1155ull, suppress = 0x7EC277E8679C958Full;
constexpr uint64_t required[] = {loading,switching,ped,exists,getScore,setScore,getCondition,setCondition,getLevel};

struct Sample {
    float score;
    uint32_t condition, level;
    bool valid() const {
        return score >= -100.f && score <= 10.f && condition <= 3 &&
               (level == 7 || level == 5 || level == 4 || level == 2 || condition == 3);
    }
    bool onTarget() const { return score == 0.f && condition == 0 && level == 7; }
};
struct Lead {
    uint32_t key;
    bool enabled, active, held, warned;
    unsigned failures, retry, fixes;
    const char *ready, *fail, *relock;
};

// IO is either the ViceHook adapter or the offline test double.
template<class IO>
void update(IO& api, Lead& p, bool useSuppression) {
    if (!p.enabled) return;
    if (p.retry) { --p.retry; return; }
    const auto key = p.key;
    Sample s = api.read(key);
    if (!s.valid()) {
        p.active = false;
        if (!p.warned) { api.log(p.fail); p.warned = true; }
        p.retry = 29;
        return;
    }
    if (!s.onTarget()) {
        // No crime events or score deltas. Only fix fields that have changed.
        // If a setter was ignored under suppression, retry once without it.
        if (p.failures && useSuppression && p.held) {
            api.set(suppress,key,0);
            p.held = false;
        }
        if (s.condition != 0) api.set(setCondition,key,0);
        if (s.score != 0.f || s.level != 7) api.set(setScore,key,0); // 0.0f encoded as a zero cell
        s = api.read(key);
        if (p.active && s.onTarget() && ++p.fixes == 1) api.log(p.relock);
    }
    if (useSuppression) {
        api.set(suppress,key,1);
        p.held = true;
    }
    if (!s.onTarget()) {
        p.active = false;
        if (++p.failures >= 3) {
            if (!p.warned) api.log(p.fail);
            p.warned = true;
            p.retry = 59;
        }
        return;
    }
    if (!p.active) api.log(p.ready);
    p.active = true;
    p.warned = false;
    p.failures = 0;
}

template<class IO>
void release(IO& api, Lead& p) {
    if (p.held) api.set(suppress,p.key,0);
    p.held = false;
}
}
