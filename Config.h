/* ---------------------------------------------------------------------------------------------------------------------------------
 * Configuration for OnStepX
 *
 *          For more information on setting OnStep up see http://www.stellarjourney.com/index.php?r=site/equipment_onstep 
 *                      and join the OnStep Groups.io at https://groups.io/g/onstep
 * 
 *           *** Read the compiler warnings and errors, they are there to help guard against invalid configurations ***
 *
 * ---------------------------------------------------------------------------------------------------------------------------------
 * ADJUST THE FOLLOWING TO CONFIGURE YOUR CONTROLLER FEATURES ----------------------------------------------------------------------
 * <-Req'd = always must set, <-Often = usually must set, Option = optional, Adjust = adjust as req'd, Infreq = infrequently changed
*/
//      Parameter Name              Value   Default  Notes                                                                      Hint

// =================================================================================================================================
// CONTROLLER ======================================================================================================================

// PINMAP ------------------------------------------------- see https://onstep.groups.io/g/main/wiki/Configuration_Controller#PINMAP
#define PINMAP                        OFF
                                          //         MaxSTM3, FYSETC_S6_2, etc.  Other boards and more info. in ~/src/Constants.h

// SERIAL PORT COMMAND CHANNELS --------------------- see https://onstep.groups.io/g/main/wiki/Configuration_Controller#SERIAL_PORTS
#define SERIAL_A_BAUD_DEFAULT        115200
#define SERIAL_B_BAUD_DEFAULT        OFF
#define SERIAL_B_ESP_FLASHING         OFF
#define SERIAL_C_BAUD_DEFAULT         OFF
#define SERIAL_D_BAUD_DEFAULT         OFF
#define SERIAL_E_BAUD_DEFAULT         OFF
#define SERIAL_RADIO                  OFF

// STATUS --------------------------------------------- see https://onstep.groups.io/g/main/wiki/Configuration_Controller#STATUS_LED
#define STATUS_LED                    OFF

// RETICLE CONTROL ------------------------------- see https://onstep.groups.io/g/main/wiki/Configuration_Controller#RETICLE_CONTROL
#define RETICLE_LED_DEFAULT           OFF
#define RETICLE_LED_MEMORY            OFF
#define RETICLE_LED_INVERT            OFF

// WEATHER SENSOR --------------------------------- see https://onstep.groups.io/g/main/wiki/Configuration_Controller#WEATHER_SENSOR
#define WEATHER                       OFF
                                          //         BMP280 (I2C 0x77,) BMP280_0x76, BMP280_SPI (see pinmap for CS.)
                                          //         BME280 or BMP280 for temperature, pressure.  BME280 for humidity also.

// SIGNALING ------------------------------------------- see https://onstep.groups.io/g/main/wiki/Configuration_Controller#SIGNALING
#define STEP_WAVE_FORM             SQUARE
                                          //         Applies to all axes.

// NON-VOLATILE MEMORY ---------------------------------------- see https://onstep.groups.io/g/main/wiki/Configuration_Controller#NV
#define NV_DRIVER              NV_MB85RC256

// =================================================================================================================================
// MOUNT ===========================================================================================================================

// Driver models (Step/Dir and Servo) many have specific requirements so be sure to follow the link below to help learn about these.
// Typically: A4988, DRV8825, LV8729, S109, TMC2130, TMC5160, TMC2209, etc.

// AXIS1 RA/AZM -------------------------------------------------------- see https://onstep.groups.io/g/main/wiki/Configuration_Axes
#define AXIS1_DRIVER_MODEL            GENERIC

// If runtime axis settings are enabled changes in the section below will be ignored (disable in SWS or by wiping NV/EEPROM):
// \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ 
#define AXIS1_STEPS_PER_DEGREE      (EQ_MOTOR_STEPS * EQ_RA_MICROSTEPS * EQ_RA_REDUCTION / 360.0)
                                          //         n = (stepper_steps * micro_steps * overall_gear_reduction)/360.0
#define AXIS1_REVERSE                 OFF
#define AXIS1_LIMIT_MIN              -180
#define AXIS1_LIMIT_MAX               180

#define AXIS1_DRIVER_MICROSTEPS       EQ_RA_MICROSTEPS
#define AXIS1_DRIVER_MICROSTEPS_GOTO  OFF

// for TMC2130, TMC5160, TMC2209, TMC2226 STEP/DIR driver models:
#define AXIS1_DRIVER_IHOLD            OFF
#define AXIS1_DRIVER_IRUN             OFF
#define AXIS1_DRIVER_IGOTO            OFF
// /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /

#define AXIS1_DRIVER_STATUS           OFF

#define AXIS1_DRIVER_DECAY            OFF
#define AXIS1_DRIVER_DECAY_GOTO       OFF

#define AXIS1_POWER_DOWN              OFF

#define AXIS1_SENSE_HOME              OFF
#define AXIS1_SENSE_LIMIT_MIN LIMIT_SENSE
#define AXIS1_SENSE_LIMIT_MAX LIMIT_SENSE
                                          //         Digital, optionally add: |HYST(n) Where n=0..1023 stability time in ms.
                                          //         Analog capable sense inputs also allow adding:
                                          //         |THLD(n) Where n=1..1023 (ADU) for Analog threshold.
                                          //         |HYST(n) Where n=0..1023 (ADU) for +/- Hystersis range.

// AXIS2 DEC/ALT ------------------------------------------------------- see https://onstep.groups.io/g/main/wiki/Configuration_Axes
#define AXIS2_DRIVER_MODEL            GENERIC

// If runtime axis settings are enabled changes in the section below will be ignored (disable in SWS or by wiping NV/EEPROM):
// \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/
#define AXIS2_STEPS_PER_DEGREE      (EQ_MOTOR_STEPS * EQ_DEC_MICROSTEPS * EQ_DEC_REDUCTION / 360.0)
                                          //         n = (stepper_steps * micro_steps * overall_gear_reduction)/360.0
#define AXIS2_REVERSE                 OFF
#define AXIS2_LIMIT_MIN               -90
#define AXIS2_LIMIT_MAX                90

#define AXIS2_DRIVER_MICROSTEPS       EQ_DEC_MICROSTEPS
#define AXIS2_DRIVER_MICROSTEPS_GOTO  OFF

// for TMC2130, TMC5160, TMC2209, TMC2226 STEP/DIR driver models:
#define AXIS2_DRIVER_IHOLD            OFF
#define AXIS2_DRIVER_IRUN             OFF
#define AXIS2_DRIVER_IGOTO            OFF
// /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /

#define AXIS2_DRIVER_STATUS           OFF

#define AXIS2_DRIVER_DECAY            OFF
#define AXIS2_DRIVER_DECAY_GOTO       OFF

#define AXIS2_POWER_DOWN              OFF

#define AXIS2_SENSE_HOME              OFF
#define AXIS2_SENSE_LIMIT_MIN LIMIT_SENSE
#define AXIS2_SENSE_LIMIT_MAX LIMIT_SENSE

// MOUNT -------------------------------------------------------- see https://onstep.groups.io/g/main/wiki/Configuration_Mount#MOUNT
#define MOUNT_TYPE                    GEM
                                          //         GEM_TA      GEM w/tangent arm Declination
                                          //         GEM_TAC     GEM w/tangent arm Declination and geometry correction
                                          //         FORK        Fork Mount
                                          //         FORK_TA     FORK w/tangent arm Declination
                                          //         FORK_TAC    FORK w/tangent arm Declination and geometry correction
                                          //         ALTAZM      Altitude/Azimuth Mount, Dobsonians, etc.
                                          //         ALTAZM_UNL  ALTAZM w/unlimited Azimuth motion

#define MOUNT_COORDS          TOPOCENTRIC
                                          //              at the poles. Use TOPO_STRICT to apply refraction even in that case.
                                          //              Use OBSERVED_PLACE for no refraction.

#define MOUNT_COORDS_MEMORY           OFF
                                          //         Requires FRAM NV memory and the mount must not move while powered down.

#define MOUNT_ENABLE_IN_STANDBY       OFF

// TIME AND LOCATION ---------------------------------------------- see https://onstep.groups.io/g/main/wiki/Configuration_Mount#TLS
#define TIME_LOCATION_SOURCE          DS3231
                                          //         Provides Date/Time, and if available, PPS & Lat/Long also.
#define TIME_LOCATION_PPS_SENSE       OFF
                                          //         falling edge, or use BOTH for rising and falling edges.

// STATUS ------------------------------------------------------ see https://onstep.groups.io/g/main/wiki/Configuration_Mount#STATUS
#define STATUS_MOUNT_LED              OFF
#define STATUS_BUZZER                 OFF
#define STATUS_BUZZER_DEFAULT         OFF
#define STATUS_BUZZER_MEMORY          OFF

// ST4 INTERFACE -------------------------------------------------- see https://onstep.groups.io/g/main/wiki/Configuration_Mount#ST4
// *** It is up to you to verify the interface meets the electrical specifications of any connected device, use at your own risk ***
#define ST4_INTERFACE                 OFF
                                          //         During goto btn press: aborts slew or continue meridian flip pause home
#define ST4_HAND_CONTROL               OFF
                                          //         Hold [E]+[W] btns >2s: Guide rate   [E]-  [W]+  [N] trk on/off [S] sync
                                          //         Hold [N]+[S] btns >2s: Usr cat item [E]-  [W]+  [N] goto [S] snd on/off
#define ST4_HAND_CONTROL_FOCUSER       OFF

// GUIDING BEHAVIOUR ------------------------------------------ see https://onstep.groups.io/g/main/wiki/Configuration_Mount#GUIDING
#define GUIDE_TIME_LIMIT               10
#define GUIDE_DISABLE_BACKLASH        OFF

// LIMITS ------------------------------------------------------ see https://onstep.groups.io/g/main/wiki/Configuration_Mount#LIMITS
#define LIMIT_SENSE                   OFF
#define LIMIT_STRICT                  OFF //    OFF, disables limits until unpark goto or sync. ON enables limits at startup. Option
                                          //         note that ON also disables all motion until date/time are set.

// PARKING ---------------------------------------------------- see https://onstep.groups.io/g/main/wiki/Configuration_Mount#PARKING
#define PARK_SENSE                    OFF
#define PARK_SIGNAL                   OFF
#define PARK_STATUS                   OFF
#define PARK_STRICT                   OFF //    OFF, ON Un-parking is only allowed if successfully parked.                    Option

// PEC ------------------------------------------------------------ see https://onstep.groups.io/g/main/wiki/Configuration_Mount#PEC
#define PEC_STEPS_PER_WORM_ROTATION     0
                                          //         n = (AXIS1_STEPS_PER_DEGREE*360)/reduction_final_stage

#define PEC_SENSE                     OFF
                                          //         Ignored in ALTAZM mode.
#define PEC_BUFFER_SIZE_LIMIT         720

// TRACKING BEHAVIOUR ---------------------------------------- see https://onstep.groups.io/g/main/wiki/Configuration_Mount#TRACKING
#define TRACK_BACKLASH_RATE            20
                                          //         Too fast motors stall/gears slam or too slow and sluggish in backlash.
#define TRACK_AUTOSTART               OFF
#define TRACK_COMPENSATION_DEFAULT    OFF
#define TRACK_COMPENSATION_MEMORY     OFF

// SLEWING BEHAVIOUR ------------------------------------------ see https://onstep.groups.io/g/main/wiki/Configuration_Mount#SLEWING
#define SLEW_RATE_BASE_DESIRED        3.0
                                          //         1/2 to 2x this rate, and as performace considerations require.
#define SLEW_RATE_MEMORY              OFF
#define SLEW_ACCELERATION_DIST        1.5
#define SLEW_RAPID_STOP_DIST          0.3
                                          //         is aborted or a limit is exceeded.
#define GOTO_FEATURE                   ON
#define GOTO_OFFSET                  0.25
#define GOTO_OFFSET_ALIGN             OFF
                                          //         from the correct direction when centering.

// PIER SIDE BEHAVIOUR --------------------------------------- see https://onstep.groups.io/g/main/wiki/Configuration_Mount#PIERSIDE
#define MFLIP_SKIP_HOME               OFF //    OFF, ON Goto directly to the destination without visiting home position.      Option
#define MFLIP_AUTOMATIC_DEFAULT       OFF
#define MFLIP_AUTOMATIC_MEMORY        OFF
#define MFLIP_PAUSE_HOME_DEFAULT      OFF //    OFF, ON Start with meridian flip pause at home enabed.                        Infreq
#define MFLIP_PAUSE_HOME_MEMORY       OFF //    OFF, ON Remember meridian flip pause at home setting across power cycles.     Infreq

#define PIER_SIDE_SYNC_CHANGE_SIDES   OFF
#define PIER_SIDE_PREFERRED_DEFAULT  BEST
#define PIER_SIDE_PREFERRED_MEMORY    OFF

// ALIGN -------------------------------------------------------- see https://onstep.groups.io/g/main/wiki/Configuration_Mount#ALIGN
#define ALIGN_AUTO_HOME               OFF
#define ALIGN_MODEL_MEMORY            OFF
#define ALIGN_MAX_STARS              AUTO
                                          //         Or use n. Where n=1 (for Sync only) or 3 to 9 (for Goto Assist.)

// =================================================================================================================================
// ROTATOR =========================================================================================================================

// Driver models (Step/Dir and Servo) many have specific requirements so be sure to follow the link below to help learn about these.
// Typically: A4988, DRV8825, LV8729, S109, TMC2130S, etc.

// AXIS3 ROTATOR ---------------------------------------------------- see https://onstep.groups.io/g/main/wiki/Configuration_Rotator
#define AXIS3_DRIVER_MODEL            OFF
#define AXIS3_SLEW_RATE_BASE_DESIRED  1.0
                                          //         1/2 to 2x this rate, and as performance considerations require.

// If runtime axis settings are enabled changes in the section below will be ignored (disable in SWS or by wiping NV/EEPROM):
// \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/
#define AXIS3_STEPS_PER_DEGREE       64.0
                                          //         Alt/Az de-rotation: n = (num_circumference_pixels * 2)/360, minimum
#define AXIS3_REVERSE                 OFF
#define AXIS3_LIMIT_MIN                 0
#define AXIS3_LIMIT_MAX               360

#define AXIS3_DRIVER_MICROSTEPS       OFF
#define AXIS3_DRIVER_MICROSTEPS_GOTO  OFF

// for TMC2130, TMC5160, TMC2209, TMC2226 STEP/DIR driver models:
#define AXIS3_DRIVER_IHOLD            OFF
#define AXIS3_DRIVER_IRUN             OFF
#define AXIS3_DRIVER_IGOTO            OFF
// /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /

#define AXIS3_DRIVER_STATUS           OFF

#define AXIS3_DRIVER_DECAY            OFF
#define AXIS3_DRIVER_DECAY_GOTO       OFF

#define AXIS3_POWER_DOWN              OFF

#define AXIS3_SENSE_HOME              OFF
#define AXIS3_SENSE_LIMIT_MIN         OFF
#define AXIS3_SENSE_LIMIT_MAX         OFF

// =================================================================================================================================
// FOCUSERS ========================================================================================================================

// Driver models (Step/Dir and Servo) many have specific requirements so be sure to follow the link below to help learn about these.
// Typically: A4988, DRV8825, LV8729, S109, TMC2130S, etc.

// AXIS4 FOCUSER 1 -------------------------------------------------- see https://onstep.groups.io/g/main/wiki/Configuration_Focuser
#define AXIS4_DRIVER_MODEL            GENERIC
#define AXIS4_SLEW_RATE_BASE_DESIRED  500
                                          //         1/2 to 2x this rate, and as performance considerations require.
#define AXIS4_SLEW_RATE_MINIMUM        20

// If runtime axis settings are enabled changes in the section below will be ignored (disable in SWS or by wiping NV/EEPROM):
// \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/
#define AXIS4_STEPS_PER_MICRON        EQ_FOCUS_STEPS_PER_MICRON
#define AXIS4_REVERSE                 OFF
#define AXIS4_LIMIT_MIN                 0
#define AXIS4_LIMIT_MAX                50

#define AXIS4_DRIVER_MICROSTEPS       EQ_FOCUS_MICROSTEPS
#define AXIS4_DRIVER_MICROSTEPS_GOTO  OFF

// for TMC2130, TMC5160, TMC2209, TMC2226 STEP/DIR driver models:
#define AXIS4_DRIVER_IHOLD            OFF
#define AXIS4_DRIVER_IRUN             OFF
#define AXIS4_DRIVER_IGOTO            OFF
// /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /\ /

#define AXIS4_DRIVER_STATUS           OFF

#define AXIS4_DRIVER_DECAY            OFF
#define AXIS4_DRIVER_DECAY_GOTO       OFF

#define AXIS4_POWER_DOWN              OFF

#define AXIS4_SENSE_HOME              OFF
#define AXIS4_SENSE_LIMIT_MIN         OFF
#define AXIS4_SENSE_LIMIT_MAX         OFF

// AXIS5 FOCUSER 2 -----------------------------------------------------------------------------------------------------------------
// Up to 6 focusers can be present (AXIS4 to AXIS9) simply copy the above text for focuser 1 and rename to AXIS5_ for focuser 2, etc

// FOCUSER TEMPERATURE ---------------------------------------------- see https://onstep.groups.io/g/main/wiki/Configuration_Focuser
#define FOCUSER_TEMPERATURE           OFF

// =================================================================================================================================
// AUXILIARY FEATURES ==============================================================================================================

// FEATURES ------------------------------------------------------------- see https://onstep.groups.io/g/main/wiki/Configuration_Aux
// Note: Temporarily set DEBUG mode to VERBOSE and use "FEATURE1_TEMP DS1820" to list the DS18B20 device serial numbers.

#define FEATURE1_PURPOSE              INTERVALOMETER
#define FEATURE1_NAME          "Shutter"
#define FEATURE1_TEMP                 OFF
#define FEATURE1_PIN                  13
#define FEATURE1_VALUE_DEFAULT        0
#define FEATURE1_VALUE_MEMORY         OFF
#define FEATURE1_ON_STATE            HIGH

#define FEATURE2_PURPOSE              OFF
#define FEATURE2_NAME          "FEATURE2"
#define FEATURE2_TEMP                 OFF
#define FEATURE2_PIN                  OFF
#define FEATURE2_VALUE_DEFAULT        OFF
#define FEATURE2_VALUE_MEMORY         OFF
#define FEATURE2_ON_STATE            HIGH

#define FEATURE3_PURPOSE              OFF
#define FEATURE3_NAME          "FEATURE3"
#define FEATURE3_TEMP                 OFF
#define FEATURE3_PIN                  OFF
#define FEATURE3_VALUE_DEFAULT        OFF
#define FEATURE3_VALUE_MEMORY         OFF
#define FEATURE3_ON_STATE            HIGH

#define FEATURE4_PURPOSE              OFF
#define FEATURE4_NAME          "FEATURE4"
#define FEATURE4_TEMP                 OFF
#define FEATURE4_PIN                  OFF
#define FEATURE4_VALUE_DEFAULT        OFF
#define FEATURE4_VALUE_MEMORY         OFF
#define FEATURE4_ON_STATE            HIGH

#define FEATURE5_PURPOSE              OFF
#define FEATURE5_NAME          "FEATURE5"
#define FEATURE5_TEMP                 OFF
#define FEATURE5_PIN                  OFF
#define FEATURE5_VALUE_DEFAULT        OFF
#define FEATURE5_VALUE_MEMORY         OFF
#define FEATURE5_ON_STATE            HIGH

#define FEATURE6_PURPOSE              OFF
#define FEATURE6_NAME          "FEATURE6"
#define FEATURE6_TEMP                 OFF
#define FEATURE6_PIN                  OFF
#define FEATURE6_VALUE_DEFAULT        OFF
#define FEATURE6_VALUE_MEMORY         OFF
#define FEATURE6_ON_STATE            HIGH

#define FEATURE7_PURPOSE              OFF
#define FEATURE7_NAME          "FEATURE7"
#define FEATURE7_TEMP                 OFF
#define FEATURE7_PIN                  OFF
#define FEATURE7_VALUE_DEFAULT        OFF
#define FEATURE7_VALUE_MEMORY         OFF
#define FEATURE7_ON_STATE            HIGH

#define FEATURE8_PURPOSE              OFF
#define FEATURE8_NAME          "FEATURE8"
#define FEATURE8_TEMP                 OFF
#define FEATURE8_PIN                  OFF
#define FEATURE8_VALUE_DEFAULT        OFF
#define FEATURE8_VALUE_MEMORY         OFF
#define FEATURE8_ON_STATE            HIGH

// ---------------------------------------------------------------------------------------------------------------------------------
#define FileVersionConfig 6
#include "Extended.config.h"

#include "EQ_ZDT3.h"
