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

// LaserTag: works with active-low and active-high laser sensors on Pin10.
// plutoInit reads the sensor's level once at power-up, with no laser on the dome: that is
// the idle level. A laser hit is the opposite level. On a hit, Pluto takes off and then
// flies on RC commands.
#define TAKEOFF_HEIGHT 170    // take-off height in cm

static bool idle_level;    // Pin10 level with no laser on the dome

// The setup function is called once at Pluto's hardware startup
void plutoInit ( void ) {
  // Add your hardware initialization code here
  setUserLoopFrequency ( 100 );        // run plutoLoop every 100 ms
  GPIO.init ( Pin10, INPUT_PD );       // laser sensor output; an unplugged pin reads LOW
  idle_level = GPIO.read ( Pin10 );    // keep lasers off the dome at power-up
}

// The function is called once before plutoLoop when you activate Developer Mode
void onLoopStart ( void ) {
  // do your one time stuffs here
  LED.flightStatus ( DEACTIVATE );
  LED.set ( BLUE, ON );    // program started, waiting for a laser hit
}

// The loop function is called in an endless loop
void plutoLoop ( void ) {
  // Laser hit: Pin10 is at the opposite of its idle level
  if ( GPIO.read ( Pin10 ) != idle_level ) {
    Command.takeOff ( TAKEOFF_HEIGHT );
  }

  // Yellow (RED + GREEN): Developer Mode loop is running
  LED.set ( RED, ON );
  LED.set ( GREEN, ON );
}

// The function is called once after plutoLoop when you deactivate Developer Mode
void onLoopFinish ( void ) {
  // do your cleanup stuffs here
  LED.set ( GREEN, ON );    // program stopped
  LED.flightStatus ( ACTIVATE );
}
