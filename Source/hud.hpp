#pragma once
// In the Off / On / Off comparison, this was the only one of eleven
// boolean queries that followed the Criminal Profile HUD toggle.
namespace hud {
constexpr uint64_t setting=0xAF1BDB6B235E0019ull;
constexpr size_t offset=0x044BE950;
static void* original;
static volatile LONG active,raw=-1,readCount,changedCount,probeThread,probeSeen;
static bool enabled,installed,attempted,failed,validated,loggedRead,loggedOverride,loggedProbeFailure;
static unsigned cooldown;
static int last=-1;
static LONG load(volatile LONG* v){return InterlockedCompareExchange(v,0,0);}

// The game still handles its own query. Only affect the single boolean
// result for this handler. Metadata calls use negative argc and pass through.
static void query(events::Context* ctx){
    reinterpret_cast<events::Handler>(original)(ctx);
    if(!ctx || ctx->argc!=0 || !ctx->ret || (ctx->ret[0]&255u)>1)return;
    const bool own=load(&probeThread)==static_cast<LONG>(GetCurrentThreadId());
    const bool on=(ctx->ret[0]&255u)!=0;
    if(own){
        InterlockedExchange(&raw,on?1:0);
        InterlockedExchange(&probeSeen,1);
    }else InterlockedIncrement(&readCount);
    if(on && load(&active)){
        ctx->ret[0]=0;
        if(!own)InterlockedIncrement(&changedCount);
    }
}
static bool install(HMODULE self){
    if(attempted)return installed;
    attempted=true;
    auto vh=GetModuleHandleW(L"ViceHook.dll");
    if(!vh)return false;
    auto read=reinterpret_cast<events::Read>(GetProcAddress(vh,"memRead"));
    auto image=reinterpret_cast<events::Image>(GetProcAddress(vh,"getGameImage"));
    auto hook=reinterpret_cast<events::Install>(GetProcAddress(vh,"hookInstall"));
    if(!read || !image || !hook)return false;
    size_t size=0;
    const auto base=reinterpret_cast<uintptr_t>(image(&size));
    uint8_t entry[80];
    if(!events::verify(base,size,read,entry,offset,setting)){
        logLine("[ProLock] HUD handler identity mismatch or already hooked.");
        return false;
    }
    int result=hook(self,reinterpret_cast<void*>(base+offset),reinterpret_cast<void*>(&query),
                    &original,entry,16);
    installed=result>0 && original;
    return installed;
}
static void pause(){
    InterlockedExchange(&active,0);
    cooldown=0;
    last=-1;
}
static void configure(bool requested){
    enabled=requested && nativeExists(setting);
    if(!enabled)pause();
    if(!enabled)logLine(requested?"[ProLock] HUD setting unavailable. Use Criminal Profile Off in the menu.":
                                 "[ProLock] HUD follows game preferences. Auto-hide disabled or one lead selected.");
}
static void fail(){
    failed=true;
    InterlockedExchange(&active,0);
    logLine("[ProLock] Auto-hide unavailable. Set UI > HUD Notifications > Criminal Profile to Off. Score lock retained.");
}
static int readSetting(){
    InterlockedExchange(&probeSeen,0);
    InterlockedExchange(&probeThread,static_cast<LONG>(GetCurrentThreadId()));
    nativeInit(setting);
    const auto* result=nativeCall();
    InterlockedExchange(&probeThread,0);
    if(!result || (result[0]&255u)>1 || (installed && !load(&probeSeen)))return -1;
    return int(result[0]&255u);
}
static void report(){
    char s[]="[ProLock] HUD reads excluding self=0x00000000 overrides=0x00000000";
    events::hex(s+sizeof("[ProLock] HUD reads excluding self=0x")-1,uint32_t(load(&readCount)));
    events::hex(s+sizeof(s)-9,uint32_t(load(&changedCount)));
    logLine(s);
    if(events::installed)events::counts();
}
static void tick(HMODULE self,bool status){
    if(!enabled || failed){
        if(status){report();showNotification("[ProLock] Auto-hide inactive. Use Criminal Profile Off in UI.");}
        return;
    }
    // Always arm before profile updates, including on the first valid
    // world frame and when the saved option is already Off. Installation
    // is identity-checked, and is attempted only once per plugin lifetime.
    if(!installed){
        if(readSetting()<0 || !install(self)){fail();return;}
    }
    const bool wasActive=InterlockedExchange(&active,1)!=0;
    // The cooldown is only for diagnostics, never for enabling the hook.
    if(!status && wasActive && cooldown){--cooldown;return;}
    cooldown=29;
    const int effective=readSetting();
    if(effective!=0){
        if(!validated){fail();return;}
        // A temporarily unavailable probe after validation must not turn
        // off the hook. Unexpected calls still pass through unchanged.
        if(!loggedProbeFailure){
            logLine("[ProLock] HUD status probe unavailable; validated override retained.");
            loggedProbeFailure=true;
        }
        if(status){report();showNotification("[ProLock] HUD probe unavailable; override remains armed.");}
        return;
    }
    loggedProbeFailure=false;
    const int source=load(&raw);
    if(!validated && installed){
        logLine("[ProLock] AF1BDB6B235E0019 hook readback verified Off; continuous HUD guard armed.");
        validated=true;
    }
    if(source!=last || status){
        logLine(source?"[ProLock] Criminal Profile HUD source On, script result Off.":
                       "[ProLock] Criminal Profile HUD already Off in game settings.");
        last=source;
    }
    if(!loggedRead && load(&readCount)){
        loggedRead=true;
        logLine("[ProLock] First Criminal Profile HUD query from outside this plugin.");
    }
    if(!loggedOverride && load(&changedCount)){
        loggedOverride=true;
        logLine("[ProLock] First external HUD read changed from On to Off.");
    }
    if(status){
        report();
        showNotification(source?"[ProLock] Criminal Profile reads Off (override).":"[ProLock] Criminal Profile already Off in settings.");
    }
}
}
