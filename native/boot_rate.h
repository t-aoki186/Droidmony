#pragma once

// Limit the boot animation, never a slower preview or the panel's advertised rate.
constexpr int boot_rate(int requested, bool starting) {
  return starting && (!requested || requested > 30) ? 30 : requested;
}
