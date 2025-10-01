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
// #include "driveled.h"

using std::cout;
using std::cerr;
using std::endl;

using std::chrono::milliseconds;
using std::this_thread::sleep_for;

int main (int argc, char* argv[]) {

	// -- Main variables
	constexpr int LED_PIN = 26;	// BCM pin
	int adapter_nr = 1;
	int debug = 0;

	// -- Main arguments
	if (argc == 2)	adapter_nr = atoi(argv[1]); 
	else if (argc > 2) {
		adapter_nr = atoi(argv[1]); 
		debug = atoi(argv[2]);
	} else {}
	
	// -- Sensor initialization
	BH1750 lxsensor;
	if (!lxsensor.begin(adapter_nr, debug)) {
		cerr << lxsensor.bhout << "Failed to initialize sensor" << endl;
		return 1;
	}

	// -- WiringPi and LED initialization
	if (wiringPiSetupGpio() == -1)	// Using GPIO/BCM scheme
	{
		cerr << "WiringPi: " << "Failed to initialize wiringPi" << endl;
		return 1;
	}
	pinMode(LED_PIN, OUTPUT);	
	digitalWrite(LED_PIN, HIGH);

	// LED driveled;

	// -- Communicate via I2C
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

	// -- Descriptor automatically closes I2C file descriptor
	// //
	sleep_for(milliseconds(10));
	digitalWrite(LED_PIN, LOW);

	return 0;
}

// BOTTOM OF FILE //
