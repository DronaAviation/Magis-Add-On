// Do not remove the include below
#include "PlutoPilot.h"
#include "Peripheral.h"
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

// IRShield: while the IR sensor sees an object, sends AVOID_PITCH for one loop every CHECK_INTERVAL ms.
#define AVOID_PITCH    1350    // pitch while an object is detected (below 1500: backward)
#define CHECK_INTERVAL 1000    // time between avoid pitches in ms

static Interval avoid_timer;

// The setup function is called once at Pluto's hardware startup
void plutoInit ( void ) {
  // Add your hardware initialization code here
  setUserLoopFrequency ( 100 );    // run plutoLoop every 100 ms
  GPIO.init ( Pin10, INPUT );      // IR sensor output
}

// The function is called once before plutoLoop when you activate Developer Mode
void onLoopStart ( void ) {
  // do your one time stuffs here
  avoid_timer.reset ( );
  avoid_timer.set ( CHECK_INTERVAL, true );    // repeat every CHECK_INTERVAL ms
}

// The loop function is called in an endless loop
void plutoLoop ( void ) {
  // The IR sensor pulls Pin10 LOW when it detects an object
  if ( GPIO.read ( Pin10 ) == false && avoid_timer.check ( ) ) {
    RcCommand.set ( RC_PITCH, AVOID_PITCH );
  } else {
    RcCommand.set ( RC_PITCH, RcData.get ( RC_PITCH ) );    // pass the pilot's pitch through
  }
}

// The function is called once after plutoLoop when you deactivate Developer Mode
void onLoopFinish ( void ) {
  // do your cleanup stuffs here
  avoid_timer.reset ( );
}
