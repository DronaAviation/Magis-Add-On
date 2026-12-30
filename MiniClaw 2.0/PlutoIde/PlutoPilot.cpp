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

// MiniClaw 2.0: moves the claw servo on Pin10 to CLAW_ON_PWM in Developer Mode, and back to CLAW_OFF_PWM after.
#define CLAW_ON_PWM  1600    // servo value while Developer Mode is on
#define CLAW_OFF_PWM 1000    // servo value after Developer Mode is turned off

// The setup function is called once at Pluto's hardware startup
void plutoInit ( void ) {
  // Add your hardware initialization code here
  setUserLoopFrequency ( 100 );    // run plutoLoop every 100 ms
  PWM.init ( Pin10, 50 );          // claw servo, 50 Hz
}

// The function is called once before plutoLoop when you activate Developer Mode
void onLoopStart ( void ) {
  // do your one time stuffs here
  PWM.write ( Pin10, CLAW_ON_PWM );
  Monitor.println ( "ON" );
}

// The loop function is called in an endless loop
void plutoLoop ( void ) {
  // Nothing to do here: the claw moves in onLoopStart and onLoopFinish
}

// The function is called once after plutoLoop when you deactivate Developer Mode
void onLoopFinish ( void ) {
  // do your cleanup stuffs here
  PWM.write ( Pin10, CLAW_OFF_PWM );
  Monitor.println ( "OFF" );
}
