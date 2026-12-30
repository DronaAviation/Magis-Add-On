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

// GlowLite: blinks the light on Pin10: on for BLINK_INTERVAL ms, then off for BLINK_INTERVAL ms.
#define BLINK_INTERVAL 500    // time on, and time off, in ms

static bool light_on;
static Interval blink_timer;

// The setup function is called once at Pluto's hardware startup
void plutoInit ( void ) {
  // Add your hardware initialization code here
  setUserLoopFrequency ( 100 );    // run plutoLoop every 100 ms
  GPIO.init ( Pin10, OUTPUT );     // GlowLite light
}

// The function is called once before plutoLoop when you activate Developer Mode
void onLoopStart ( void ) {
  // do your one time stuffs here
  LED.flightStatus ( DEACTIVATE );
  blink_timer.reset ( );
  blink_timer.set ( BLINK_INTERVAL, true );    // repeat every BLINK_INTERVAL ms
  light_on = true;
  GPIO.write ( Pin10, STATE_HIGH );
}

// The loop function is called in an endless loop
void plutoLoop ( void ) {
  // Each time BLINK_INTERVAL passes, switch the light over
  if ( blink_timer.check ( ) ) {
    light_on = ! light_on;
    GPIO.write ( Pin10, light_on ? STATE_HIGH : STATE_LOW );
  }

  LED.set ( RED, ON );
  LED.set ( GREEN, ON );
}

// The function is called once after plutoLoop when you deactivate Developer Mode
void onLoopFinish ( void ) {
  // do your cleanup stuffs here
  blink_timer.reset ( );
  GPIO.write ( Pin10, STATE_LOW );    // light off
  LED.flightStatus ( ACTIVATE );
}
