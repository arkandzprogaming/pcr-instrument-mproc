// HEAD OF FILE //

#include <wiringPi.h>
#include <iostream>
#include <chrono>
#include <thread>

#include "driveled.h"

using std::cout;
using std::cerr;
using std::endl;

using std::chrono::milliseconds;
using std::this_thread::sleep_for;

void LED::blinkLed (const int pinLED, int onTime, int offTime) {

	cout << ledout << "LED is ON" << endl;
	digitalWrite(pinLED, HIGH);
	sleep_for(milliseconds(onTime));

	cout << ledout << "LED is OFF" << endl;
	digitalWrite(pinLED, LOW);
	sleep_for(milliseconds(offTime));

}

// BOTTOM OF FILE //
