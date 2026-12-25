#ifndef RTOS_PATTERN_COIN_ACCEPTOR_DG600F_H
#define RTOS_PATTERN_COIN_ACCEPTOR_DG600F_H

namespace coinAcceptor_dg600f {
	void init();
	float getAccumulatedValue();
	void resetAccumulatedValue();
	void inhibit();
	void disinhibit();
}

#endif
