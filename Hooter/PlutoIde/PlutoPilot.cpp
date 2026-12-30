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

// Hooter: gives a short beep on Pin10 once every BEEP_INTERVAL ms.
#define BEEP_INTERVAL 1000    // time between pulses in ms

static Interval beep_timer;

// The setup function is called once at Pluto's hardware startup
void plutoInit ( void ) {
  // Add your hardware initialization code here
  setUserLoopFrequency ( 100 );    // run plutoLoop every 100 ms
  GPIO.init ( Pin10, OUTPUT );     // Hooter
}

// The function is called once before plutoLoop when you activate Developer Mode
void onLoopStart ( void ) {
  // do your one time stuffs here
  beep_timer.reset ( );
  beep_timer.set ( BEEP_INTERVAL, true );    // repeat every BEEP_INTERVAL ms
  GPIO.write ( Pin10, STATE_LOW );
}

// The loop function is called in an endless loop
void plutoLoop ( void ) {
  // check ( ) is true for one loop each time the interval passes, so Pin10 is HIGH for that one loop
  if ( beep_timer.check ( ) ) {
    GPIO.write ( Pin10, STATE_HIGH );
  } else {
    GPIO.write ( Pin10, STATE_LOW );
  }
}

// The function is called once after plutoLoop when you deactivate Developer Mode
void onLoopFinish ( void ) {
  // do your cleanup stuffs here
  beep_timer.reset ( );
  GPIO.write ( Pin10, STATE_LOW );    // stop the beep
}
