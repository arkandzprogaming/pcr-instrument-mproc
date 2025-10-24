// HEAD OF FILE //

#include <iostream>
#include <cstdio>       // For snprintf() function
#include <string>       // Modern C++ string literal
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>     // For keyboard interrupt

#include <linux/i2c-dev.h>
#include <i2c/smbus.h>  // Unused as long as smbus protocol is not performed
#include <sys/ioctl.h>

#include <wiringPi.h>
#include <wiringSerial.h>

#include <chrono>
#include <thread>

#include "bh1750.h"
#include "driveled.h"

using std::cout;
using std::cerr;
using std::endl;

using std::chrono::milliseconds;
using std::this_thread::sleep_for;

// ------------------------------------------------------------------------------ //
// ---- Global variables -------------------------------------------------------- //
constexpr int ISR_PIN = 17;
constexpr int LED_PIN = 18;
static volatile bool isDmfSignal;
static volatile bool breakloop;
// ------------------------------------------------------------------------------ //


// ------------------------------------------------------------------------------ //
// ---- Helper functions -------------------------------------------------------- //
void my_handler(int s)
{
    breakloop = true;
}

static void isr (void)
{
    isDmfSignal = true;
}
// ------------------------------------------------------------------------------ //


// ------------------------------------------------------------------------------ //
// ---- Main -------------------------------------------------------------------- //
int main (int argc, char* argv[]) 
{

    struct sigaction sigIntHandler;

    sigIntHandler.sa_handler = my_handler;
    sigemptyset(&sigIntHandler.sa_mask);
    sigIntHandler.sa_flags = 0;

    sigaction(SIGINT, &sigIntHandler, NULL);

	/********************** Main Setup ********************************************/
	// -- Main variables
	int LED_CLKDIV = 640;
	int LED_VALRANGE = 100;
	int adapter_nr = 1;
	int debug = 0;
    int mode = 1;
	float intensity = 1.0;

    isDmfSignal = false;
    breakloop = false;

	// -- Main arguments
	switch (argc) 
    {
		case 2:
            if (static_cast<std::string>(argv[1]) == "help")
            {
            cout << "" << endl;
            cout << "Usage: (sudo) ./integration [adapter_nr] [debug] [mode] [intensity]" << endl;
            cout << "-- adapter_nr: I2C adapter in use (dafault = 1)" << endl;
            cout << "-- debug     : Debug level [0: no debug | 1: sensor | 2: hardware | 3: main] (default = 0)" << endl;
            cout << "-- mode      : LED mode [1: static | 2: sweep | 3: pot] (default = 1)" << endl;
            cout << "-- intensity : LED intensity [0.0..1.0] (default = 1.0, illegal outside static mode)" << endl;
            cout << "" << endl;
            return 0;
            } else {
            adapter_nr = atoi(argv[1]);
            }
			break;
		case 3:
			adapter_nr = atoi(argv[1]);
			debug = atoi(argv[2]);
			break;
		case 4:
			adapter_nr = atoi(argv[1]);
			debug = atoi(argv[2]);
            mode = atoi(argv[3]);
            break;
        case 5:
			adapter_nr = atoi(argv[1]);
			debug = atoi(argv[2]);
            mode = atoi(argv[3]);
			intensity = atof(argv[4]);
			break;
        default:
            cerr << "Main: Too many arguments. Aborting..." << endl;
            return 1;
	}
	
	// -- Sensor initialization
	BH1750 lxsensor;
	if (!lxsensor.begin(adapter_nr, debug)) 
    {
		cerr << lxsensor.bhout << "Failed to initialize sensor" << endl;
		return 1;
	}

	// -- WiringPi initialization
	if (wiringPiSetupPinType(WPI_PIN_BCM) == -1)	// Using GPIO/BCM scheme
	{
		cerr << "WiringPi: " << "Failed to initialize wiringPi" << endl;
		return 1;
	}

    // -- ISR initialization
    wiringPiISR(ISR_PIN, INT_EDGE_RISING, &isr);

	// -- LED and PWM initialization
	LED led(LED_PIN, LED_CLKDIV, LED_VALRANGE);
	led.beginLedPwm(debug);

    // -- Intensity setup based on mode
    switch (mode)
    {
    case 1:     /* Static intensity mode */
        break;
    case 2:     /* Auto-sweep mode (once, upwards) */
        intensity = 0.0;
        break;
    case 3:     /* Potentiometer mode */
        break;
    default:
        cerr << "Main: Fatal error - mode not recognized" << endl;
        return 1;
    }
	/********************** Main Setup End ****************************************/


	/********************** Main Loop *********************************************/
    int mainloop = 0;
    for (;;) 
    {
        if (breakloop) break;
        
        if (isDmfSignal)
        {
        if (debug == 3) cout << "Main: " << mainloop++ << "-th DMF iteration" << endl;

	    // -- Turn PWM LED up
        if (intensity > 1.0) break;
    	led.excite(intensity, debug);
	    sleep_for(milliseconds(10));	// Wait for LED to settle at steady state

        // -- Set LED intensity for next iteration
        if (mode == 1)
        {
            intensity = intensity;
        } else if (mode == 2) {
            intensity += 0.1;
        } else {
            // intensity = analogRead(POT_PIN) / 3.3;   /* Get analog value between 0..1 */
        }
        
    	// -- Communicate with sensor via I2C
	    if (!lxsensor.writeToSensor(BH1750::ONETIME_H_RES_MODE_2, debug)) 
        {
		    cerr << lxsensor.bhout << "Failed to write to sensor" << endl;
		    return 1;
	    }

	    /**
	     * Typical measurement time is 120 ms, maximum of 180 ms,
	     * per BH1750FVI datasheet.
	     *
	     */
	    sleep_for(milliseconds(180));
	    float lux = lxsensor.readLuxFromSensor(debug);
    	sleep_for(milliseconds(10));

        isDmfSignal = false;
        } else {
            sleep_for(milliseconds(1000));
            if (debug == 3) cout << "Main: DMF rising edge not detected" << endl;
        }
    }
	/********************** Main Loop End *****************************************/

   	// -- Destructor automatically closes I2C file descriptor
   	// //
    pinMode(LED_PIN, PM_OFF);
	return 0;
}
// ------------------------------------------------------------------------------ //

// BOTTOM OF FILE //
