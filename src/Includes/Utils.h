#ifndef UTILS_H
#define UTILS_H

#include "../ios_compat.hpp"
#include <unistd.h>
#include <cstdio>
#include <cstring>
#include <cstdlib>

typedef uintptr_t DWORD;

inline DWORD findLibrary(const char *library) {
    auto map = KittyMemory::getLibraryMap(library);
    return map.isValid() ? static_cast<DWORD>(map.startAddress) : 0;
}

inline DWORD getAbsoluteAddress(const char *libraryName, DWORD relativeAddr) {
    DWORD base = findLibrary(libraryName);
    if (base == 0) return 0;
    return base + relativeAddr;
}

inline bool isLibraryLoaded(const char *libraryName) {
    return KittyMemory::getLibraryMap(libraryName).isValid();
}

#endif
