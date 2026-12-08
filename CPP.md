# C++ indicator timing companion

The existing C++ doorbell state machine and Arduino indicator example are preserved. `DoorbellPulsePattern.h` adds a non-blocking, allocation-free pulse scheduler for visual/haptic indicator timing.

- Uses unsigned 32-bit elapsed subtraction, safe across one `millis()` rollover.
- Rejects zero ON duration, zero pulse count and schedules longer than 2^31-1 ms.
- Does not call delay(), so sensor/button polling can continue.
- Call `output_on(millis())` each loop and drive only a properly rated indicator interface.

This is a timing primitive, not a medical/accessibility certification or a motor driver. Do not drive a vibration motor or buzzer directly from GPIO; use a rated transistor/driver and suitable power protection. The Python state machine remains unchanged. The C++ core has no RTC, time-zone database, persistent configuration or network time source.
