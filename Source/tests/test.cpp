#include "../plugin.cpp"
#include <iostream>
#include "mock.hpp"
struct Player {
    float score;
    uint32_t condition;
    bool suppressed = false;
    unsigned writes = 0;
};
static Player characters[2];
static bool loadingNow,switchingNow,blockSetter,invalidPed;
static int ticks;
static bool expectGuardOnWrites;
static unsigned guardedWrites;
static void (*onWait)(DWORD);
struct Stop {};
static void scriptWait(DWORD ms) { if(onWait)onWait(ms); if (--ticks<=0) throw Stop{}; }
static uint64_t* nativeCall(){
    result[0]=result[1]=0;
    if(id==hud::setting){
        assert(!count);events::Context c{args,result,0,4};
        (readHUD?readHUD:queryGame)(&c);return result;
    }
    if(id==P::loading) {assert(count==0);result[0]=loadingNow;}
    else if(id==P::switching) {assert(count==0);result[0]=switchingNow;}
    else if(id==P::ped) {assert(count==0);result[0]=11;result[1]=22;}
    else if(id==P::exists) {assert(count==2 && args[0]==11 && args[1]==22);result[0]=!invalidPed;}
    else {
        assert(count>0 && (args[0]==0x257E5BAC || args[0]==0x2FE5AF54));
        auto& c=characters[args[0]==P::jason?0:1];
        if(id==P::getScore){assert(count==1);std::memcpy(&result[0],&c.score,4);}
        else if(id==P::getCondition){assert(count==1);result[0]=c.condition;}
        else if(id==P::getLevel){assert(count==1);result[0]=c.score> -11?7:c.score> -41?5:c.score> -71?4:2;}
        else if(id==P::suppress){assert(count==2 && args[1]<=1);c.suppressed=args[1];}
        else if(id==P::setScore||id==P::setCondition){
            assert(count==2 && args[1]==0);
            ++c.writes;
            if(expectGuardOnWrites){
                assert(hud::active && readHUD);
                // Simulate the game re-reading an enabled HUD preference
                // during the rank correction itself, before the next tick.
                unsigned previous=flags;flags=1;
                uint64_t cells[]={1,42};
                events::Context ctx{nullptr,cells,0,1};
                readHUD(&ctx);
                assert(cells[0]==0 && cells[1]==42);
                flags=previous;
                ++guardedWrites;
            }
            if(!blockSetter || !c.suppressed){
                if(id==P::setScore)c.score=0.f;else c.condition=0;
            }
        }else assert(false);
    }
    return result;
}
static void step(int frames=10){
    ticks=frames;
    try{script();}catch(Stop&){}
}
int main(){
    assert(DllMain(&script,DLL_PROCESS_ATTACH,nullptr) && script && unload);
    auto& j=characters[0];auto& l=characters[1];
    j={-98,3};l={-25,0};
    version=1;step();assert(!j.writes && !l.writes);
    version=P::build;absent=P::getLevel;step();assert(!j.writes && !l.writes);
    absent=0;disabledKey=L"Enabled";step();assert(!j.writes && !l.writes);
    disabledKey=L"";loadingNow=true;step();loadingNow=false;
    switchingNow=true;step();switchingNow=false;
    invalidPed=true;step();invalidPed=false;
    assert(!j.writes && !l.writes && !j.suppressed && !l.suppressed);
    identityTest();
    expectGuardOnWrites=true;
    step(1000);
    expectGuardOnWrites=false;
    assert(guardedWrites==3);
    assert(j.writes==2 && l.writes==1 && j.score==0 && !j.condition && l.score==0);
    assert(j.suppressed && l.suppressed);
    assert(!events::attempted && !events::armed && key);
    hudTest();
    // Loading and character switching do not release a previously validated
    // HUD hook, even while the profile write loop is suspended.
    flags=1;
    unsigned jBefore=j.writes,lBefore=l.writes;
    onWait=[](DWORD ms){
        if(ms==100){
            assert(hud::active);
            uint64_t cells[]={1,42};
            events::Context ctx{nullptr,cells,0,1};
            readHUD(&ctx);assert(cells[0]==0 && cells[1]==42);
        }
    };
    loadingNow=true;step();loadingNow=false;
    switchingNow=true;step();switchingNow=false;
    invalidPed=true;step();invalidPed=false;
    onWait=nullptr;
    assert(j.writes==jBefore && l.writes==lBefore);
    expectGuardOnWrites=true; j.score=-30;step();expectGuardOnWrites=false;
    assert(j.score==0 && guardedWrites==4);
    key(VK_F8,1,0,0,0,0,0);key(VK_F8,1,0,0,1,1,0);key(VK_F8,1,0,0,1,0,1);
    assert(!toggleRequested);
    key(VK_F8,1,0,0,1,0,0);assert(toggleRequested);
    j.score=10;l.score=-0.25f;l.condition=3;blockSetter=true;step();
    assert(j.score==0 && l.score==0 && l.condition==0 && l.suppressed);
    assert(events::installed && events::armed && !toggleRequested && j.suppressed);
    replay(true);
    toggleFilter();
    assert(!events::armed);
    replay(false);
    toggleFilter();events::ready(true);assert(events::armed);
    loadingNow=true;step();loadingNow=false;assert(!events::armed);
    assert(hud::active);
    unload();assert(!hud::active);assert(!l.suppressed && !j.suppressed && !events::armed);

    blockSetter=false;absent=P::suppress;disabledKey=L"Jason";j.score=-33;l.score=-30;step();
    assert(j.score==-33 && l.score==0 && !l.suppressed);
    disabledKey=L"";absent=0;j.score=-1000;l.condition=19;step();
    assert(j.score==-1000 && l.condition==19);
    assert(DllMain(&script,DLL_PROCESS_DETACH,nullptr)&& !script && !key);
    std::cout<<"PASS: guards, both leads, 1000 ticks, score/condition, reload, fallback, invalid data\n";
}
