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

LED::LED(const int pin, int clkdiv, int range) 
    : led_pin(pin)
    , led_clockdivisor(clkdiv)
    , led_pwmrange(range) 
{}

void LED::beginLedPwm (int debug) {

	// -- led_pin, led_pwmrange, and led_clockdivisor are private members of LED
	pinMode(led_pin, PWM_OUTPUT);
	pwmSetMode(PWM_MODE_MS);
	pwmSetRange(led_pwmrange);
	pwmSetClock(led_clockdivisor);

	if (debug == 2) cout << ledout << "led_pwmrange & led_clockdivisor: " << led_pwmrange << " " << led_clockdivisor << endl;
}

void LED::blinkLed (int onMills, int offMills) {

	cout << ledout << "LED is ON" << endl;
	digitalWrite(led_pin, HIGH);
	sleep_for(milliseconds(onMills));

	cout << ledout << "LED is OFF" << endl;
	digitalWrite(led_pin, LOW);
	sleep_for(milliseconds(offMills));
}

void LED::excite (float value, int debug) {

	pwmWrite(led_pin, static_cast<int>(value * led_pwmrange));
    if (debug == 2) cout << ledout << "LED intensity written to: " << value << endl;
}

// BOTTOM OF FILE //
