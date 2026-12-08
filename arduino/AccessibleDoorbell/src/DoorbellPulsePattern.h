#ifndef LORD_SUMI_DOORBELL_PULSE_PATTERN_H
#define LORD_SUMI_DOORBELL_PULSE_PATTERN_H
#include <stdint.h>
namespace doorbell {
class PulsePattern {
 public:
  PulsePattern():started_(0),on_ms_(0),off_ms_(0),pulses_(0),configured_(false){}
  bool begin(uint32_t now,uint32_t on_ms,uint32_t off_ms,uint16_t pulses) {
    if(on_ms==0 || pulses==0 || on_ms>0x7fffffffUL || off_ms>0x7fffffffUL ||
       (uint64_t)(on_ms+ (uint64_t)off_ms)*pulses>0x7fffffffULL) {
      configured_=false; return false;
    }
    started_=now; on_ms_=on_ms; off_ms_=off_ms; pulses_=pulses;
    configured_=true; return true;
  }
  bool active(uint32_t now) const {
    return configured_ && (uint32_t)(now-started_) < total_ms();
  }
  bool output_on(uint32_t now) const {
    if(!active(now)) return false;
    return ((uint32_t)(now-started_) % (on_ms_+off_ms_)) < on_ms_;
  }
  uint32_t total_ms() const {
    return (uint32_t)((uint64_t)(on_ms_+ (uint64_t)off_ms_)*pulses_);
  }
 private:
  uint32_t started_,on_ms_,off_ms_; uint16_t pulses_; bool configured_;
};
}
#endif
