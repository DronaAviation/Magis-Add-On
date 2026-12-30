// Do not remove the include below
#include "PlutoPilot.h"
#include "XRanging.h"
#include "User.h"
#include "Utils.h"

/**
 * Configures Pluto's receiver to use PPM or default ESP mode; activate the line matching your setup.
 * AUX channel configurations is only for PPM recievers if no custom configureMode function is called this are the default setup
 * ARM mode : Rx_AUX2, range 1300 to 2100
 * ANGLE mode : Rx_AUX2, range 900 to 2100
 * BARO mode : Rx_AUX3, range 1300 to 2100
 * MAG mode : Rx_AUX1, range 900 to 1300
 * HEADFREE mode : Rx_AUX1, range 1300 to 1700
 * DEV mode : Rx_AUX4, range 1500 to 2100
 */
void plutoRxConfig ( void ) {
  // Receiver mode: Uncomment one line for ESP or PPM setup.
  Receiver.rxMode ( Rx_ESP );    // Onboard ESP
  // Receiver.rxMode(Rx_PPM);  // PPM based
}

// X-Ranging: avoids obstacles on all four sides using the X-Ranging lasers.
//
// Magis has no built-in obstacle avoidance, so this file does it, with the same steps and
// values as MagisV2. When an obstacle comes within AVOID_DISTANCE, Pluto is pushed away from it
// for PUSH_TIME, then braked for BRAKE_TIME. The pilot's roll and pitch are reduced to
// PILOT_BLEND all the time Developer Mode is on.
//
// The LED turns RED if the lasers stop answering: obstacles are NOT avoided from then on.
#include "drivers/ranging_vl53l0x.h"    // Global_Status: laser driver error, 0 = OK

#define AVOID_DISTANCE 50       // distance in cm below which an obstacle is avoided
#define PUSH_RC        25       // push away from an obstacle, in RC units
#define PUSH_TIME      500      // ms
#define BRAKE_TIME     500      // ms
#define BRAKE_GAIN     0.45f    // brake strength, as a part of PUSH_RC
#define PILOT_BLEND    0.3f     // part of the pilot's stick that is kept
#define BRAKE_BLEND    0.2f     // the same, while braking
#define CLEAR_COUNT    3        // readings in a row without an obstacle before it counts as gone

struct Axis {
  uint32_t start;    // time the push started in ms
  bool active;       // pushing or braking
  int16_t last;      // last push, the brake goes against it
};

static const laser_e lasers [ 4 ] = { LEFT, RIGHT, FRONT, BACK };
static int16_t distance_mm [ 4 ];    // filtered distance, 0 = nothing seen
static uint8_t misses [ 4 ];
static uint8_t next_laser;
static bool laser_error;
static Axis roll_axis, pitch_axis;

// Reads one laser and smooths its distance
static void readLaser ( uint8_t i ) {
  int16_t range = XRanging.getRange ( lasers [ i ] );    // mm, negative = nothing in range

  if ( range > 0 ) {
    misses [ i ]      = 0;
    distance_mm [ i ] = ( distance_mm [ i ] == 0 ) ? range : ( int16_t ) ( ( distance_mm [ i ] * 3 + range ) / 4 );
  } else if ( misses [ i ] < CLEAR_COUNT && ++misses [ i ] == CLEAR_COUNT ) {
    distance_mm [ i ] = 0;
  }
}

static bool isNear ( uint8_t i ) {
  return distance_mm [ i ] > 0 && distance_mm [ i ] <= AVOID_DISTANCE * 10;
}

// Returns the RC value for one axis. more: obstacle that needs a higher value, less: a lower one
static int16_t avoid ( Axis &axis, bool more, bool less, int16_t stick ) {
  uint32_t now  = millis ( );
  int16_t push  = ( int16_t ) ( ( more ? PUSH_RC : 0 ) - ( less ? PUSH_RC : 0 ) );
  float pilot   = ( float ) ( stick - 1500 );
  float command = pilot * PILOT_BLEND;

  if ( more || less ) {
    if ( ! axis.active ) {
      axis.active = true;
      axis.start  = now;
    }
    axis.last = push;
  }

  if ( axis.active ) {
    uint32_t elapsed = now - axis.start;
    if ( elapsed < PUSH_TIME ) {
      command = pilot * PILOT_BLEND + ( float ) push;
    } else if ( elapsed < PUSH_TIME + BRAKE_TIME ) {
      command = pilot * BRAKE_BLEND - ( float ) axis.last * BRAKE_GAIN;
    } else {
      axis.active = false;
      axis.last   = 0;
    }
  }
  return ( int16_t ) ( 1500 + ( int16_t ) command );
}

// The setup function is called once at Pluto's hardware startup
void plutoInit ( void ) {
  // Add your hardware initialization code here
  setUserLoopFrequency ( 25 );    // run plutoLoop every 25 ms: one laser each time, all four in 100 ms
  XRanging.init ( );              // LEFT, RIGHT, FRONT and BACK lasers
}

// The function is called once before plutoLoop when you activate Developer Mode
void onLoopStart ( void ) {
  // do your one time stuffs here
  for ( uint8_t i = 0; i < 4; i++ ) {
    distance_mm [ i ] = 0;
    misses [ i ]      = 0;
  }
  next_laser        = 0;
  laser_error       = false;
  roll_axis.active  = false;
  pitch_axis.active = false;
}

// The loop function is called in an endless loop
void plutoLoop ( void ) {
  readLaser ( next_laser );

  if ( Global_Status != 0 && ! laser_error ) {
    laser_error = true;
    LED.flightStatus ( DEACTIVATE );
    LED.set ( RED, ON );
    Monitor.println ( "X-Ranging laser error", ( int ) Global_Status );
  }

  next_laser++;
  if ( next_laser < 4 ) return;
  next_laser = 0;

  // All four lasers are read: obstacle on the left = roll right (higher), at the back = pitch forward (higher)
  RcCommand.set ( RC_ROLL, avoid ( roll_axis, isNear ( LEFT ), isNear ( RIGHT ), RcData.get ( RC_ROLL ) ) );
  RcCommand.set ( RC_PITCH, avoid ( pitch_axis, isNear ( BACK ), isNear ( FRONT ), RcData.get ( RC_PITCH ) ) );
}

// The function is called once after plutoLoop when you deactivate Developer Mode
void onLoopFinish ( void ) {
  // do your cleanup stuffs here
  // The firmware gives roll and pitch back to the pilot by itself
  LED.flightStatus ( ACTIVATE );
}
