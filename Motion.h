#pragma once

// Three STEP/DIR interfaces passed physical motor tests on 2026-11-11.
// OFF enables OnStep motion for integration and mechanical calibration.
#define EQ_MOTION_LOCKED OFF

// 1.8 degree / 200 steps per revolution follows the user's final correction.
// 100:1 is documented in electronics-v01. Reconfirm against the assembled mount.
// 3200-pulse tests produced one motor revolution with the current driver setup.
#define EQ_MOTOR_STEPS 200.0
#define EQ_RA_REDUCTION 100.0
#define EQ_DEC_REDUCTION 100.0
#define EQ_RA_MICROSTEPS 16
#define EQ_DEC_MICROSTEPS 16
#define EQ_FOCUS_MICROSTEPS 16

// Placeholder only. Travel per motor revolution is still unknown.
#define EQ_FOCUS_STEPS_PER_MICRON 0.5
