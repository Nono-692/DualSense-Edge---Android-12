// Original project MIT license; see LICENSE. New Edge mapping, no fork code.
#pragma once
#include <linux/input.h>
#include <cstdint>
#include <algorithm>
namespace edge {
enum class Layout { Native, Generic };
inline Layout detect(bool btnC, bool btnZ, int z, int rz, int rx, int ry,
                     int zMin, int zMax, int rzMin, int rzMax,
                     int rxMin, int rxMax, int ryMin, int ryMax) {
    // Generic HID uses sequential button codes including BTN_C and BTN_Z.
    if (btnC && btnZ) return Layout::Generic;
    auto centered = [](int v,int lo,int hi) {
        return hi>lo && (int64_t(v)-lo)*4 > int64_t(hi)-lo &&
               (int64_t(v)-lo)*4 < (int64_t(hi)-lo)*3;
    };
    if (centered(z,zMin,zMax) && centered(rz,rzMin,rzMax) &&
        !centered(rx,rxMin,rxMax) && !centered(ry,ryMin,ryMax)) return Layout::Generic;
    return Layout::Native;
}
inline int axis(Layout l,int code) {
    if(l==Layout::Native) return code;
    switch(code) {
        case ABS_Z: return ABS_RX;
        case ABS_RZ: return ABS_RY;
        case ABS_RX: return ABS_Z;
        case ABS_RY: return ABS_RZ;
        default: return code;
    }
}
// Map the physical keys to the original application's canonical Xbox-style bits.
inline uint32_t button(Layout l,int code) {
    if (l==Layout::Generic) {
        switch(code) {
            case 304: return 0x4; // Square
            case 305: return 0x1; // Cross
            case 306: return 0x2; // Circle
            case 307: return 0x8; // Triangle
            case 308: return 0x80000;
            case 309: return 0x200;
            case 310: return 0x08000000;
            case 311: return 0x00800000;
            case 312: return 0x4000;
            case 313: return 0x40;
            case 314: return 0x8000;
            case 315: return 0x20;
            case 316: return 0x10000;
            default: return 0;
        }
    }
    switch(code) {
        case BTN_SOUTH: return 0x1;
        case BTN_EAST: return 0x2;
        case BTN_WEST: return 0x4;
        case BTN_NORTH: return 0x8;
        case BTN_TL: return 0x80000;
        case BTN_TR: return 0x200;
        case BTN_TL2: return 0x08000000;
        case BTN_TR2: return 0x00800000;
        case BTN_SELECT: return 0x4000;
        case BTN_START: return 0x40;
        case BTN_THUMBL: return 0x8000;
        case BTN_THUMBR: return 0x20;
        case BTN_MODE: return 0x10000;
        default: return 0;
    }
}
inline int32_t stick(int v,int lo,int hi) {
    if(hi<=lo) return 0;
    // Integer center for unsigned HID reports is 128 (range 0..255).
    int64_t mid=(int64_t(lo)+hi+1)/2;
    int64_t d=int64_t(v)-mid;
    int64_t span=d<0?mid-lo:int64_t(hi)-mid;
    if(span<=0) return 0;
    if(d>=-1 && d<=1) return 0;
    return int32_t(std::clamp(d*32767/span,int64_t(-32767),int64_t(32767)));
}
inline int32_t trigger(int v,int lo,int hi) {
    if(hi<=lo) return 0;
    return int32_t(std::clamp((int64_t(v)-lo)*32767/(int64_t(hi)-lo),int64_t(0),int64_t(32767)));
}
}
