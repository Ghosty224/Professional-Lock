#pragma once
// Story mode, Xbox 1.0.2.1 only. ViceHook owns the hook and its lifetime.
// Layout and native identity checks follow ViceHook 253970c core.h/core.cpp.
namespace events {
constexpr uint64_t eventId=0x708516B9C4A33070ull;
constexpr size_t eventRva=0x044FC1C0;
struct Context {
    uint64_t* args;
    uint64_t* ret;
    int32_t argc;
    int32_t retc;
};
static_assert(sizeof(Context)==24);
using Handler=void(*)(Context*);
using Read=BOOL(*)(const void*,void*,size_t);
using Image=void*(*)(size_t*);
using Install=int(*)(HMODULE,void*,void*,void**,const void*,int);
static void* original;
static volatile LONG armed;
static volatile LONG64 latest;
static volatile LONG blocked,forwarded;
static unsigned linesLeft=20;
static bool installed,requested,attempted;

// Only this void native is filtered. Keep the negative argc metadata query
// and any unexpected calls intact. No allocation, logging or natives on workers.
static void receive(Context* ctx){
    if(ctx && ctx->args && ctx->argc>=2 && ctx->argc<=16){
        const bool drop=InterlockedCompareExchange(&armed,0,0)!=0;
        const uint64_t sample=(drop?0x200000000ull:0x100000000ull)|(ctx->args[1]&0xffffffffu);
        InterlockedExchange64(&latest,static_cast<LONG64>(sample));
        if(drop){InterlockedIncrement(&blocked);return;}
        InterlockedIncrement(&forwarded);
    }
    reinterpret_cast<Handler>(original)(ctx);
}
static void hex(char* dest,uint32_t x){
    for(int j=7;j>=0;--j){dest[j]="0123456789ABCDEF"[x&15u];x>>=4;}
}
static void counts(){
    char line[]="[ProLock] Profile actions blocked=0x00000000 passed=0x00000000";
    hex(line+sizeof("[ProLock] Profile actions blocked=0x")-1,static_cast<uint32_t>(InterlockedCompareExchange(&blocked,0,0)));
    hex(line+sizeof(line)-9,static_cast<uint32_t>(InterlockedCompareExchange(&forwarded,0,0)));
    logLine(line);
}
static void report(bool tracing){
    const LONG64 item=InterlockedExchange64(&latest,0);
    if(!item || (!tracing && !linesLeft))return;
    if(!tracing)--linesLeft;
    char msg[]="[ProLock] Blocked profile action 0x00000000";
    if(!(item&0x200000000ll)){
        const char pass[]="Passed ";
        for(int i=0;i<7;++i)msg[10+i]=pass[i];
    }
    hex(msg+sizeof(msg)-9,static_cast<uint32_t>(item));
    logLine(msg);
    if(!tracing && !linesLeft)logLine("[ProLock] Automatic event samples complete.");
}
// Validate the expected handler's own embedded ID, including the short
// and near forms of the negative-argc branch. No search across the image.
static bool verify(uintptr_t base,size_t size,Read read,uint8_t* entry,
                   size_t rva=eventRva,uint64_t hash=eventId){
    if(!base || size<rva+80 || size>UINTPTR_MAX-base ||
       !read(reinterpret_cast<void*>(base+rva),entry,80))return false;
    if(entry[0]==0xe9 || entry[0]==0xeb || (entry[0]==0xff && entry[1]==0x25))return false;
    for(int i=0;i<=60;++i){
        if(entry[i]!=0x83 || entry[i+1]!=0x79 || entry[i+2]!=0x10 || entry[i+3])continue;
        for(int k=i+4;k<i+16 && k+6<=80;++k){
            int64_t dest=static_cast<int64_t>(rva)+k;
            if(entry[k]==0x78)dest+=2+static_cast<int8_t>(entry[k+1]);
            else if(entry[k]==0x0f && entry[k+1]==0x88){
                uint32_t off=0;
                for(int j=0;j<4;++j)off|=uint32_t(entry[k+2+j])<<(8*j);
                dest+=6+static_cast<int64_t>(static_cast<int32_t>(off));
            }else continue;
            uint8_t cold[24];
            if(dest<0 || static_cast<size_t>(dest)>size-sizeof(cold) ||
               !read(reinterpret_cast<void*>(base+dest),cold,sizeof(cold)))return false;
            for(int j=0;j<14;++j){
                if((cold[j]!=0x48 && cold[j]!=0x49) || cold[j+1]<0xb8 || cold[j+1]>0xbf)continue;
                uint64_t id=0;
                for(int m=0;m<8;++m)id|=uint64_t(cold[j+2+m])<<(8*m);
                return id==hash;
            }
            return false;
        }
        return false;
    }
    return false;
}
static bool install(HMODULE module){
    if(attempted)return installed;
    attempted=true;
    const auto vh=GetModuleHandleW(L"ViceHook.dll");
    if(!vh || !nativeExists(eventId)){
        logLine("[ProLock] Profile event native unavailable. Score lock retained.");return false;
    }
    auto read=reinterpret_cast<Read>(GetProcAddress(vh,"memRead"));
    auto image=reinterpret_cast<Image>(GetProcAddress(vh,"getGameImage"));
    auto hook=reinterpret_cast<Install>(GetProcAddress(vh,"hookInstall"));
    if(!read || !image || !hook){
        logLine("[ProLock] Filter needs ViceHook hook API. Score lock retained.");return false;
    }
    size_t size=0;
    const auto base=reinterpret_cast<uintptr_t>(image(&size));
    uint8_t entry[80];
    if(!verify(base,size,read,entry)){
        logLine("[ProLock] Profile event identity check failed. Score lock retained.");return false;
    }
    const int id=hook(module,reinterpret_cast<void*>(base+eventRva),
                      reinterpret_cast<void*>(&receive),&original,entry,16);
    installed=id>0 && original;
    logLine(installed?"[ProLock] Profile event filter installed (708516B9C4A33070).":
                      "[ProLock] ViceHook declined event hook. Score lock retained.");
    return installed;
}
static void ready(bool active){
    const bool on=active && installed && requested;
    if(InterlockedExchange(&armed,on?1:0)!=(on?1:0))
        logLine(on?"[ProLock] Filter ON. Blocking profile actions.":"[ProLock] Filter OFF. Passing profile actions.");
}
}
