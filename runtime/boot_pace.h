#pragma once

// One fresh schedule per guest. Times are monotonic nanoseconds. Do not hold
// any binder locks while waiting, or queue an unlimited backlog behind init.
struct BootPace {
  unsigned long until, next_service, next_app;
  unsigned int finished;
};

static inline unsigned long boot_delay(BootPace& b, unsigned long now, bool app, unsigned int pid) {
  if (!now || now >= b.until || __atomic_load_n(&b.finished, __ATOMIC_RELAXED)) return 0;
  auto* next = app ? &b.next_app : &b.next_service;
  constexpr unsigned long ms = 1000000;
  const unsigned long gap = (app ? 120 : 35) * ms;
  const unsigned long cap = (app ? 240 : 105) * ms;
  unsigned long at = __atomic_load_n(next, __ATOMIC_RELAXED);
  for (;;) {
    unsigned long slot = at < now ? now : at;
    if (slot >= b.until) return 0;
    // Spread overflow within the final slot rather than waking a whole burst
    // at the cap. These independent children have no ordering requirement.
    if (slot - now >= cap) return cap - (pid * 13u % 31u) * gap / 32;
    if (__atomic_compare_exchange_n(next, &at, slot + gap, false, __ATOMIC_RELAXED, __ATOMIC_RELAXED))
      return slot - now;
  }
}
