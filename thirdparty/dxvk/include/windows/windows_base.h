#pragma once

#ifdef __cplusplus
#include <cstdint>
#else
#include <stdint.h>
#endif

#ifndef INT
typedef int32_t INT;
#endif
#ifndef UINT
typedef uint32_t UINT;
#endif
#ifndef LONG
typedef int32_t LONG;
#endif
#ifndef ULONG
typedef uint32_t ULONG;
#endif
#ifndef HRESULT
typedef int32_t HRESULT;
#endif
#ifndef BOOL
typedef int32_t BOOL;
#endif
#ifndef WINBOOL
typedef int32_t WINBOOL;
#endif
#ifndef BYTE
typedef uint8_t BYTE;
#endif
#ifndef WORD
typedef uint16_t WORD;
#endif
#ifndef FLOAT
typedef float FLOAT;
#endif
#ifndef UINT64
typedef uint64_t UINT64;
#endif
#ifndef UINT32
typedef uint32_t UINT32;
#endif
#ifndef ULONGLONG
typedef uint64_t ULONGLONG;
#endif
#ifndef LONGLONG
typedef int64_t LONGLONG;
#endif
#ifndef WCHAR
typedef wchar_t WCHAR;
#endif
#ifndef HMONITOR
typedef void* HMONITOR;
#endif
#ifndef HDC
typedef void* HDC;
#endif
#ifndef HKEY
typedef void* HKEY;
#endif
#ifndef LPCSTR
typedef const char* LPCSTR;
#endif
#ifndef LPSTR
typedef char* LPSTR;
#endif
#ifndef LPWSTR
typedef wchar_t* LPWSTR;
#endif
#ifndef LPCWSTR
typedef const wchar_t* LPCWSTR;
#endif
#ifndef LPVOID
typedef void* LPVOID;
#endif
#ifndef LPCVOID
typedef const void* LPCVOID;
#endif
#ifndef SIZE_T
typedef size_t SIZE_T;
#endif
#ifndef GUID_DEFINED
#define GUID_DEFINED
typedef struct GUID {
  uint32_t Data1;
  uint16_t Data2;
  uint16_t Data3;
  uint8_t  Data4[8];
} GUID;
#endif
#ifndef IID
typedef GUID IID;
#endif
typedef GUID UUID;
#ifdef __cplusplus
#define REFIID const IID&
#define REFGUID const GUID&
#else
#define REFIID const IID*
#define REFGUID const GUID*
#endif

#ifndef LARGE_INTEGER
typedef union {
  struct { uint32_t LowPart; int32_t HighPart; };
  struct { uint32_t LowPart; int32_t HighPart; } u;
  int64_t QuadPart;
} LARGE_INTEGER;
#endif
#ifndef RECT
typedef struct { int32_t left, top, right, bottom; } RECT;
#endif
#ifndef POINT
typedef struct { int32_t x, y; } POINT;
#endif
#ifndef LPPOINT
typedef POINT* LPPOINT;
#endif
#ifndef MEMORYSTATUS
typedef struct { uint32_t dwLength; size_t dwTotalPhys; } MEMORYSTATUS;
#endif
#ifndef LUID
typedef struct { uint32_t LowPart; int32_t HighPart; } LUID;
#endif
#ifndef PALETTEENTRY
typedef struct { uint8_t peRed, peGreen, peBlue, peFlags; } PALETTEENTRY;
#endif
#ifndef RGNDATAHEADER
typedef struct { uint32_t dwSize, iType, nCount, nRgnSize; int32_t left, top, right, bottom; } RGNDATAHEADER;
#endif
#ifndef RGNDATA
typedef struct { RGNDATAHEADER rdh; char Buffer[1]; } RGNDATA;
#endif
#ifndef COLORREF
typedef uint32_t COLORREF;
#endif

#define STDMETHODCALLTYPE
#define __stdcall
#define CONST const
#define CONST_VTBL const
#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif
#define MIDL_INTERFACE(x) struct

#define DUMMYSTRUCTNAME
#define DUMMYUNIONNAME
#define DUMMYUNIONNAME1
#define DUMMYUNIONNAME2
#define DUMMYUNIONNAME3
#define DUMMYUNIONNAME4
#define DUMMYUNIONNAME5
#define DUMMYUNIONNAME6
#define DUMMYUNIONNAME7
#define DUMMYUNIONNAME8
#define DUMMYUNIONNAME9
#define __C89_NAMELESSSTRUCTNAME
#define __C89_NAMELESSUNIONNAME

#ifdef __cplusplus
template <typename T>
constexpr GUID __uuidof_helper();

#define __uuidof(T) __uuidof_helper<T>()
#define __uuidof_var(T) __uuidof_helper<decltype(T)>()

inline bool operator==(const GUID& a, const GUID& b) { return __builtin_memcmp(&a, &b, sizeof(GUID)) == 0; }
inline bool operator!=(const GUID& a, const GUID& b) { return __builtin_memcmp(&a, &b, sizeof(GUID)) != 0; }

#define DEFINE_GUID(iid, a, b, c, d, e, f, g, h, i, j, k) \
  constexpr GUID iid = {a,b,c,{d,e,f,g,h,i,j,k}};

#define DECLARE_UUIDOF_HELPER(type, a, b, c, d, e, f, g, h, i, j, k) \
  template <> constexpr GUID __uuidof_helper<type>() { return GUID{a,b,c,{d,e,f,g,h,i,j,k}}; } \
  template <> constexpr GUID __uuidof_helper<type*>() { return __uuidof_helper<type>(); } \
  template <> constexpr GUID __uuidof_helper<const type*>() { return __uuidof_helper<type>(); }
#else
#define DEFINE_GUID(iid, a, b, c, d, e, f, g, h, i, j, k) \
  const GUID iid = {a,b,c,{d,e,f,g,h,i,j,k}};
#define DECLARE_UUIDOF_HELPER(type, a, b, c, d, e, f, g, h, i, j, k)
#endif

#define __CRT_UUID_DECL(type, a, b, c, d, e, f, g, h, i, j, k) DECLARE_UUIDOF_HELPER(type, a, b, c, d, e, f, g, h, i, j, k)

#define WINAPI
#define S_OK     0
#define S_FALSE  1

#define MAKE_HRESULT(sev,fac,code) \
    ((HRESULT) (((unsigned long)(sev)<<31) | ((unsigned long)(fac)<<16) | ((unsigned long)(code))) )

#define E_INVALIDARG  ((HRESULT)0x80070057)
#define E_FAIL        ((HRESULT)0x80004005)
#define E_NOINTERFACE ((HRESULT)0x80004002)
#define E_NOTIMPL     ((HRESULT)0x80004001)
#define E_OUTOFMEMORY ((HRESULT)0x8007000E)
#define E_POINTER     ((HRESULT)0x80004003)

#ifdef __cplusplus
#define STDMETHOD(name) virtual HRESULT name
#define STDMETHOD_(type, name) virtual type name
#else
#define STDMETHOD(name) HRESULT (STDMETHODCALLTYPE *name)
#define STDMETHOD_(type, name) type (STDMETHODCALLTYPE *name)
#endif

#define THIS_
#define THIS
#define PURE = 0
#define DECLARE_INTERFACE(x) struct x
#define DECLARE_INTERFACE_(x, y) struct x : public y
#define DECLSPEC_SELECTANY
#define __MSABI_LONG(x) x

#define FAILED(hr) ((HRESULT)(hr) < 0)
#define SUCCEEDED(hr) ((HRESULT)(hr) >= 0)

#define INVALID_HANDLE_VALUE ((void*)-1)

#ifndef DEFINE_ENUM_FLAG_OPERATORS
#ifdef __cplusplus
#define DEFINE_ENUM_FLAG_OPERATORS(type) \
extern "C++" { \
    inline type operator &(type x, type y) { return (type)((int)x & (int)y); } \
    inline type operator &=(type &x, type y) { return (type &)((int &)x &= (int)y); } \
    inline type operator ~(type x) { return (type)~(int)x; } \
    inline type operator |(type x, type y) { return (type)((int)x | (int)y); } \
    inline type operator |=(type &x, type y) { return (type &)((int &)x |= (int)y); } \
    inline type operator ^(type x, type y) { return (type)((int)x ^ (int)y); } \
}
#else
#define DEFINE_ENUM_FLAG_OPERATORS(type)
#endif
#endif
