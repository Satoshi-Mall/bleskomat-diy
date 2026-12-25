#include "events.h"

namespace {
	QueueHandle_t queue = nullptr;
	const UBaseType_t queueLength = 16;
}

namespace events {

	void init() {
		queue = xQueueCreate(queueLength, sizeof(Event));
	}

	bool post(const Event &event) {
		if (queue == nullptr) {
			return false;
		}
		return xQueueSend(queue, &event, 0) == pdTRUE;
	}

	bool receive(Event &event, TickType_t ticksToWait) {
		if (queue == nullptr) {
			return false;
		}
		return xQueueReceive(queue, &event, ticksToWait) == pdTRUE;
	}
}
