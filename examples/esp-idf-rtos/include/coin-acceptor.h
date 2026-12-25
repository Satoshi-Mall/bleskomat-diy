#ifndef RTOS_PATTERN_COIN_ACCEPTOR_H
#define RTOS_PATTERN_COIN_ACCEPTOR_H

namespace coinAcceptor {
	void init();
	float getAccumulatedValue();
	void resetAccumulatedValue();
	bool isInhibited();
	void inhibit();
	void disinhibit();
}

#endif
