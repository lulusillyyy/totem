#pragma once

// Each half remembers whether it is left or right, so USB can go into either one.
// Set it once per half by flashing a build made with HAND=left or HAND=right (see rules.mk).
#define EE_HANDS

// Timings from the kanata config
#define TAPPING_TERM 180    // hold-time
#define QUICK_TAP_TERM 150  // tap-time
#define COMBO_TERM 50       // chord-time

#define COMBO_SHOULD_TRIGGER

// Constant mouse speed, about the same as kanata's "movemouse 3 2" (2 px every 3 ms)
#define MOUSEKEY_DELAY 0
#define MOUSEKEY_INTERVAL 6
#define MOUSEKEY_MOVE_DELTA 4
#define MOUSEKEY_MAX_SPEED 1
#define MOUSEKEY_TIME_TO_MAX 0

// One scroll step every 120 ms
#define MOUSEKEY_WHEEL_DELAY 0
#define MOUSEKEY_WHEEL_INTERVAL 120
#define MOUSEKEY_WHEEL_MAX_SPEED 1
#define MOUSEKEY_WHEEL_TIME_TO_MAX 0
