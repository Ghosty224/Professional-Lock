#pragma once
// Mock ViceHook and Windows API for the offline C++ test only.
#include <cstdint>
#include <cwchar>
#include <cassert>
#include <cstring>
#include <string>
#include <vector>
using DWORD=uint32_t;
using BOOL=int;
using HMODULE=void*;
using LPVOID=void*;
using Fn=void(*)();
using Reg=void(*)(HMODULE,Fn);
#define WINAPI
#define TRUE 1
#define DLL_PROCESS_ATTACH 1
#define DLL_PROCESS_DETACH 0
static Fn script, unload;
static std::vector<std::string> lines;
static DWORD version=1794606036;
static const wchar_t* disabledKey=L"";
static uint64_t absent=0;
static void showNotification(const char*){}
static void logLine(const char* t){lines.push_back(t);}
static uint32_t getGameVersion(){return version;}
static uint32_t GetModuleFileNameW(HMODULE,wchar_t* buf,DWORD){
    std::wcscpy(buf,L"C:\\game\\mods\\ProfessionalLock.asi");
    return (uint32_t)std::wcslen(buf);
}
static unsigned GetPrivateProfileIntW(const wchar_t* section,const wchar_t* k,int fallback,const wchar_t* path){
    assert(!std::wcscmp(section,L"ProfessionalLock"));
    assert(!std::wcscmp(path,L"C:\\game\\mods\\ProfessionalLock.ini"));
    return std::wcscmp(k,disabledKey)?fallback:0;
}
static void scriptRegister(HMODULE,Fn f){script=f;}
static void scriptUnregister(HMODULE){script=nullptr;}
static void capture(HMODULE,Fn f){unload=f;}
using WORD=uint16_t;
using BYTE=uint8_t;
using LONG=int32_t;
using LONG64=int64_t;
constexpr DWORD VK_F7=0x76,VK_F8=0x77;
using KeyboardHandler=void(*)(DWORD,WORD,BYTE,BOOL,BOOL,BOOL,BOOL);
static KeyboardHandler key;
static void keyboardHandlerRegister(KeyboardHandler cb){key=cb;}
static void keyboardHandlerUnregister(KeyboardHandler cb){assert(cb==key);key=nullptr;}
static Fn mockExport(const char*);
static LONG InterlockedIncrement(volatile LONG* p){return ++*p;}
static Fn GetProcAddress(HMODULE,const char* n){
    if(!std::strcmp(n,"unloadHandlerRegister"))return reinterpret_cast<Fn>(capture);
    return mockExport(n);
}
static LONG InterlockedExchange(volatile LONG* p,LONG x){auto r=*p;*p=x;return r;}
static LONG64 InterlockedExchange64(volatile LONG64* p,LONG64 x){auto r=*p;*p=x;return r;}
static LONG InterlockedCompareExchange(volatile LONG* p,LONG x,LONG expected){
    auto r=*p;if(r==expected)*p=x;return r;
}
static HMODULE GetModuleHandleW(const wchar_t*){return &script;}
static bool nativeExists(uint64_t id){return id!=absent;}
static void scriptWait(DWORD);
static uint64_t id, args[2], result[16];
static int count;
static void nativeInit(uint64_t h){id=h;count=0;}
static void nativePush64(uint64_t v){assert(count<2);args[count++]=v;}
static uint64_t* nativeCall();
static DWORD GetCurrentThreadId(){return 37;}
