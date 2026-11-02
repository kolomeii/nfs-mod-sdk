#pragma once

#if defined(__GNUC__)
#define NFSMOD_CDECL __attribute__((cdecl))
#define NFSMOD_THISCALL __attribute__((thiscall))
#define NFSMOD_FASTCALL __attribute__((fastcall))
#else
#define NFSMOD_CDECL __cdecl
#define NFSMOD_THISCALL __thiscall
#define NFSMOD_FASTCALL __fastcall
#endif
