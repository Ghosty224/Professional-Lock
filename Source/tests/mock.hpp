static void step(int);
static unsigned flags,calls;
constexpr uintptr_t baseAddr=0x10000000;
static uint8_t header[80],cold[24];
static events::Handler intercept,readHUD;
static void queryGame(events::Context* c){
    if(c->argc==0 && c->ret)c->ret[0]=flags;
}
static void normal(events::Context*){++calls;}
static BOOL mockRead(const void* p,void* out,size_t len){
    auto addr=reinterpret_cast<uintptr_t>(p)-baseAddr;
    bool isHUD=addr<events::eventRva;
    auto offset=addr-(isHUD?hud::offset:events::eventRva);
    if(offset==0 && len==80)std::memcpy(out,header,80);
    else if(offset==96 && len==24){
        std::memcpy(out,cold,24);
        if(isHUD)std::memcpy(static_cast<uint8_t*>(out)+2,&hud::setting,8);
    }
    else return 0;
    return 1;
}
static void* image(size_t* sz){*sz=events::eventRva+200;return reinterpret_cast<void*>(baseAddr);}
static int attach(HMODULE module,void* p,void* d,void** out,const void* check,int n){
    if(uintptr_t(p)==baseAddr+hud::offset){
        assert(!readHUD && module==self && n==16 && !std::memcmp(check,header,16));
        readHUD=reinterpret_cast<events::Handler>(d);
        *out=reinterpret_cast<void*>(queryGame);
        return 2;
    }
    assert(module==self && uintptr_t(p)==baseAddr+events::eventRva && !std::memcmp(check,header,16) && n==16);
    intercept=reinterpret_cast<events::Handler>(d);
    *out=reinterpret_cast<void*>(normal);
    return 1;
}
static Fn mockExport(const char* s){
    if(!std::strcmp(s,"memRead"))return reinterpret_cast<Fn>(mockRead);
    if(!std::strcmp(s,"hookInstall"))return reinterpret_cast<Fn>(attach);
    if(!std::strcmp(s,"getGameImage"))return reinterpret_cast<Fn>(image);
    return nullptr;
}
static void identityTest(){
    uint8_t buf[80];
    auto ok=[&](){return events::verify(baseAddr,events::eventRva+200,mockRead,buf);};
    assert(!ok());
    header[0]=0x83;header[1]=0x79;header[2]=0x10;header[4]=0x78;header[5]=90;
    cold[0]=0x48;cold[1]=0xb8;
    assert(!ok());std::memcpy(cold+2,&events::eventId,8);assert(ok());
    header[4]=0x0f;header[5]=0x88;header[6]=86;assert(ok());
    header[6]=250;assert(!ok());header[6]=86;
    assert(!events::verify(baseAddr,events::eventRva+16,mockRead,buf));
}
static void hudTest(){
    assert(readHUD && hud::installed && hud::attempted && hud::validated && hud::active);
    assert(hud::raw==0); // Installed while the saved preference was Off.
    uint8_t tmp[80];
    assert(!events::verify(baseAddr,events::eventRva+200,mockRead,tmp,hud::offset,events::eventId));
    assert(events::verify(baseAddr,events::eventRva+200,mockRead,tmp,hud::offset,hud::setting));
    // First sample was Off. The saved preference now changes to On.
    const LONG readsBefore=hud::readCount, overridesBefore=hud::changedCount;
    flags=1;key(VK_F7,1,0,0,1,0,0);step(40);
    assert(hud::installed && hud::validated && hud::active && hud::raw==1 && !hud::failed);
    assert(hud::readCount==readsBefore && hud::changedCount==overridesBefore);
    uint64_t cells[]={8,42};
    events::Context c{nullptr,cells,0,1};
    readHUD(&c);assert(cells[0]==0 && cells[1]==42 && flags==1);
    assert(hud::readCount==readsBefore+1 && hud::changedCount==overridesBefore+1);
    c.argc=-1;cells[0]=77;readHUD(&c);assert(cells[0]==77);
    c.argc=0;flags=4;readHUD(&c);assert(cells[0]==4);
    hud::tick(self,true);assert(!hud::failed && hud::active); // invalid transient probe
    flags=1;readHUD(&c);assert(cells[0]==0);
    flags=0;step(40);assert(!hud::raw && !hud::failed);
    flags=1;hud::pause();readHUD(&c);assert(cells[0]==1);
    hud::tick(self,true);assert(hud::raw==1 && !hud::failed);
    assert(lines.back().find("[ProLock] HUD reads excluding self=")==0);
    hud::pause();hud::configure(false);hud::tick(self,false);readHUD(&c);assert(cells[0]==1);
    hud::configure(true);hud::tick(self,false);readHUD(&c);assert(cells[0]==0);
    assert(!events::attempted);
    std::cout<<"PASS: Off/On/Off, verified getter, readback, metadata, adjacent cell, counters, opt-out, pause/resume\n";
}
static void replay(bool enabled){
    uint64_t cells[]={profile::jason,0,0,0};
    events::Context c{cells,nullptr,4,0};
    unsigned initial=calls;
    for(uint32_t action:{0x2EA3ED76u,0xEDFB28D0u,0x6D9937B9u,0x6D9937B9u,0xEDFB28D0u,0x2EA3ED76u,0xEDFB28D0u}){
        cells[1]=action;intercept(&c);events::report(false);
        assert(lines.back().find(enabled?"Blocked":"Passed")!=std::string::npos);
    }
    assert(calls==initial+(enabled?0:7));
    c.argc=-1;intercept(&c);assert(calls==initial+(enabled?1:8));
    events::counts();std::cout<<lines.back()<<'\n';
}
