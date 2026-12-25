#ifndef RTOS_PATTERN_EVENTS_H
#define RTOS_PATTERN_EVENTS_H

#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

#include <cstdint>

namespace events {

	enum class Type : uint8_t {
		coinAccepted,
		buttonPressed,
		buttonReleased
	};

	struct Event {
		Type type;
		float amount;
	};

	void init();
	bool post(const Event &event);
	bool receive(Event &event, TickType_t ticksToWait);
}

#endif
