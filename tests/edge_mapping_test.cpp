#include "edge_mapping.h"
#include <cassert>
int main() {
 using namespace edge;
 assert(detect(true,true,128,128,0,0,0,255,0,255,0,255,0,255)==Layout::Generic);
 assert(detect(false,false,0,0,128,128,0,255,0,255,0,255,0,255)==Layout::Native);
 assert(detect(false,false,128,128,0,0,0,255,0,255,0,255,0,255)==Layout::Generic);
 assert(axis(Layout::Generic,ABS_RY)==ABS_RZ);
 assert(axis(Layout::Generic,ABS_RX)==ABS_Z);
 assert(axis(Layout::Generic,ABS_Z)==ABS_RX);
 assert(axis(Layout::Generic,ABS_RZ)==ABS_RY);
 assert(axis(Layout::Native,ABS_RZ)==ABS_RZ);
 assert(axis(Layout::Native,ABS_RX)==ABS_RX);
 assert(stick(128,0,255)==0 && stick(127,0,255)==0);
 assert(stick(0,0,255)==-32767 && stick(255,0,255)==32767);
 assert(trigger(0,0,255)==0 && trigger(255,0,255)==32767);
 assert(button(Layout::Generic,305)==1 && button(Layout::Generic,306)==2);
 assert(button(Layout::Generic,304)==4 && button(Layout::Generic,307)==8);
 assert(button(Layout::Native,BTN_WEST)==4 && button(Layout::Native,BTN_NORTH)==8);
 assert(button(Layout::Generic,308)==0x80000 && button(Layout::Generic,309)==0x200);
 assert(button(Layout::Generic,314)==0x8000 && button(Layout::Generic,315)==0x20);
 assert(button(Layout::Generic,316)==0x10000);
}
