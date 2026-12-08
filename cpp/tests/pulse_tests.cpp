#include <cassert>
#include "DoorbellPulsePattern.h"
int main(){
 doorbell::PulsePattern p;
 assert(!p.begin(0,0,10,2));
 assert(!p.begin(0,10,10,0));
 assert(p.begin(100,50,50,3));
 assert(p.output_on(100)); assert(p.output_on(149));
 assert(!p.output_on(150)); assert(p.output_on(200));
 assert(p.active(299)); assert(!p.active(300)); assert(!p.output_on(300));
 doorbell::PulsePattern wrap;
 assert(wrap.begin(0xfffffff0UL,20,20,2));
 assert(wrap.output_on(0xfffffff5UL));
 assert(!wrap.output_on(0x00000005UL));
 assert(wrap.active(0x00000015UL));
 assert(!wrap.active(0x00000040UL));
}
