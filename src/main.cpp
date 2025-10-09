// HEAD OF FILE //

#include <iostream>
#include <cstdio>			 // For snprintf() function
#include <unistd.h>
#include <fcntl.h>

#include <linux/i2c-dev.h>
#include <i2c/smbus.h> // Unused as long as smbus protocol is not performed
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

int main (int argc, char* argv[]) {

	/********************** Main Setup ********************************************/
	// -- Main variables
	constexpr int LED_PIN = 18;
	int LED_CLKDIV = 640;
	int LED_VALRANGE = 100;
	int adapter_nr = 1;
	int debug = 0;
	float intensity = 1.0;

	// -- Main arguments
	switch (argc) {

		case 2:
			adapter_nr = atoi(argv[1]);
			break;
		case 3:
			adapter_nr = atoi(argv[1]);
			debug = atoi(argv[2]);
			break;
		case 4:
			adapter_nr = atoi(argv[1]);
			debug = atoi(argv[2]);
			intensity = atof(argv[3]);
			break;
	}
	
	// -- Sensor initialization
	BH1750 lxsensor;
	if (!lxsensor.begin(adapter_nr, debug)) {
		cerr << lxsensor.bhout << "Failed to initialize sensor" << endl;
		return 1;
	}

	// -- WiringPi initialization
	if (wiringPiSetupPinType(WPI_PIN_BCM) == -1)	// Using GPIO/BCM scheme
	{
		cerr << "WiringPi: " << "Failed to initialize wiringPi" << endl;
		return 1;
	}

	// -- LED and PWM initialization
	LED led(LED_PIN, LED_CLKDIV, LED_VALRANGE);
	led.beginLedPwm(debug);
	/********************** Main Setup End ****************************************/

	// -- Turn PWM LED up
	led.excite(intensity);
	sleep_for(milliseconds(10));	// Wait for LED to settle at steady state

	// -- Communicate with sensor via I2C
	if (!lxsensor.writeToSensor(BH1750::ONETIME_H_RES_MODE, debug)) {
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

	// -- Destructor automatically closes I2C file descriptor
	// //
	sleep_for(milliseconds(10));

	pinMode(LED_PIN, PM_OFF);
	return 0;
}

// BOTTOM OF FILE //
