// HEAD OF FILE //

#ifndef DRIVELED_H
#define DRIVELED_H

/**
 * This file declares methods to drive LED source to excite PCR sample.
 * PWM operations are driven by the IRFZ44N MOS transistor. Refer to the schematics
 * for more details.
 * 
 */

class LED {

	private:
		const int led_pin;
		int led_clockdivisor;
		int led_pwmrange;

	public:
		// -- Constructor : Sets up default values
		LED(const int pin = 26, int clkdiv = 32, int range = 1024) : led_pin(pin), led_clockdivisor(clkdiv), led_pwmrange(range) {}

		// -- Output specifier
		const char* ledout = "LED: ";

		// -- method : Sets up LED and PWM pin
		void beginLedPwm(int debug = 0);
		// -- Method : Blinks LED for onMills of uptime and offMills of downtime
		void blinkLed(int onMills = 1500, int offMills = 5000);
		// -- Method : Writes PWM signal to LED; excites PCR sample
		void excite(float value);

};

#endif

// BOTTOM OF FILE //
