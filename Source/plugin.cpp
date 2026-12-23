#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include "main.h"
#include "profile.hpp"
#include "event.hpp"
#include "hud.hpp"

namespace {
namespace P = profile;
HMODULE self;
static wchar_t ini[1024];
static P::Lead leads[] = {
    {P::jason,true,false,false,false,0,0,0,
     "[ProLock] Jason verified Professional (score 0, condition 0, level 7).",
     "[ProLock] Jason not verified. Waiting for valid story data or retrying.",
     "[ProLock] Jason profile drift corrected."},
    {P::lucia,true,false,false,false,0,0,0,
     "[ProLock] Lucia verified Professional (score 0, condition 0, level 7).",
     "[ProLock] Lucia not verified. Waiting for valid story data or retrying.",
     "[ProLock] Lucia profile drift corrected."}
};

struct Game {
    void log(const char* text) { logLine(text); }
    uint32_t get(uint64_t id, uint32_t key) {
        nativeInit(id); nativePush64(key);
        const auto* v = nativeCall();
        return v ? static_cast<uint32_t>(v[0]) : 0xffffffffu;
    }
    P::Sample read(uint32_t key) {
        uint32_t bits = get(P::getScore,key);
        float score;
        static_assert(sizeof(score)==sizeof(bits));
        // Copy the low 32 bits, just as ViceHook's typed invoker does.
        for (unsigned i = 0; i < sizeof(score); ++i)
            reinterpret_cast<unsigned char*>(&score)[i] = reinterpret_cast<unsigned char*>(&bits)[i];
        return {score, get(P::getCondition,key), get(P::getLevel,key)};
    }
    void set(uint64_t id, uint32_t key, uint32_t value) {
        nativeInit(id); nativePush64(key); nativePush64(value); nativeCall();
    }
    bool busy(uint64_t id) {
        nativeInit(id); const auto* v = nativeCall();
        return !v || (v[0] & 255u) != 0;
    }
    bool inWorld() {
        if (busy(P::loading) || busy(P::switching)) return false;
        nativeInit(P::ped); const auto* v = nativeCall();
        if (!v || !(v[0] | v[1])) return false;
        const auto a = v[0], b = v[1];
        nativeInit(P::exists); nativePush64(a); nativePush64(b);
        v = nativeCall();
        return v && (v[0] & 255u) != 0;
    }
};
Game game;
bool bothEnabled;
bool toggleRequested,statusRequested;
void keyHandler(DWORD key,WORD,BYTE,BOOL,BOOL alt,BOOL wasDown,BOOL isUp) {
    if(!alt || wasDown || isUp)return;
    if(key==VK_F8) toggleRequested=true;
    if(key==VK_F7) statusRequested=true;
}

bool locateIni() {
    DWORD n = GetModuleFileNameW(self,ini,1024);
    if (!n || n >= 1024) return false;
    while (n && ini[n-1] != L'\\' && ini[n-1] != L'/') --n;
    constexpr wchar_t tail[] = L"ProfessionalLock.ini";
    if (!n || n+sizeof(tail)/sizeof(wchar_t)>1024) return false;
    for (unsigned i=0;i<sizeof(tail)/sizeof(wchar_t);i++) ini[n+i]=tail[i];
    return true;
}
bool option(const wchar_t* key, int fallback=1) { return GetPrivateProfileIntW(L"ProfessionalLock",key,fallback,ini)!=0; }

void onReload() {
    hud::pause();
    events::ready(false);
    events::report(true);
    if(events::installed)events::counts();
    for (auto& lead : leads) P::release(game,lead);
}

void toggleFilter(){
    if(!bothEnabled){showNotification("[ProLock] Event filtering requires both characters.");return;}
    events::requested=!events::requested;
    if(events::requested){
        if(!events::install(self)){
            events::requested=false;
            showNotification("[ProLock] Filter unavailable. Check ViceHook.log.");
            return;
        }
        showNotification("[ProLock] Event filtering requested. HUD preferences unchanged.");
    }else{
        events::ready(false);
        showNotification("[ProLock] Event filtering off. Professional lock remains on.");
    }
    events::counts();
    events::linesLeft=20;
}

void run() {
    logLine("[ProLock] ProfessionalLock 1.3.1 Continuous HUD loaded.");
    if (getGameVersion() != P::build) {
        logLine("[ProLock] Inactive. Requires Xbox Series 1.0.2.1.");
        return;
    }
    if (!locateIni()) {
        logLine("[ProLock] Inactive. Could not resolve INI path.");
        return;
    }
    leads[0].enabled = option(L"Jason");
    leads[1].enabled = option(L"Lucia");
    if (!option(L"Enabled") || (!leads[0].enabled && !leads[1].enabled)) {
        logLine("[ProLock] Disabled in INI."); return;
    }
    for (auto id : P::required) {
        if (!nativeExists(id)) {
            logLine("[ProLock] Inactive. Required native missing."); return;
        }
    }
    const bool block = option(L"SuppressEvents") && nativeExists(P::suppress);
    logLine(block ? "[ProLock] Native suppression requested with score lock."
                  : "[ProLock] Score lock only. Suppression disabled or unavailable.");
    bothEnabled=leads[0].enabled && leads[1].enabled;
    events::requested=bothEnabled && option(L"FilterProfileEvents",0);
    if(events::requested)events::install(self);
    hud::configure(bothEnabled && option(L"AutoHideCriminalProfile"));
    unsigned stable=0;
    for (;;) {
        if(toggleRequested){toggleRequested=false;toggleFilter();}
        events::report(false);
        if (!game.inWorld()) {
            events::ready(false);
            statusRequested=false;
            // Keep a verified preference override active through loading
            // and character switches; never let the rank HUD briefly rearm.
            // Profile reads/writes and event filtering still wait for gameplay.
            stable=0;
            for(auto& p:leads)p.retry=0;
            scriptWait(100);
            continue;
        }
        hud::tick(self,statusRequested);statusRequested=false;
        if(stable<2){++stable;scriptWait(0);continue;}
        for(auto& p:leads)P::update(game,p,block);
        events::ready(bothEnabled && leads[0].active && leads[1].active);
        scriptWait(0);
    }
}
}
extern "C" BOOL WINAPI DllMain(HMODULE module,DWORD reason,LPVOID) {
    if (reason==DLL_PROCESS_ATTACH) {
        self=module;
        scriptRegister(module,run);
        keyboardHandlerRegister(keyHandler);
        // This export is optional and absent on some compatible loaders.
        using Reg = void (*)(HMODULE,void (*)());
        auto vh=GetModuleHandleW(L"ViceHook.dll");
        if (vh) {
            auto reg=reinterpret_cast<Reg>(GetProcAddress(vh,"unloadHandlerRegister"));
            if (reg) reg(module,onReload);
        }
    } else if (reason==DLL_PROCESS_DETACH) {
        keyboardHandlerUnregister(keyHandler);
        scriptUnregister(module);
    }
    return TRUE;
}
