#include "coin-acceptor.h"
#include "coin-acceptor/dg600f.h"
#include "coin-acceptor/hx616.h"
#include "config.h"
#include "logger.h"

#include <string>

namespace {
	std::string coinAcceptorType;
	bool inhibited = false;
}

namespace coinAcceptor {

	void init() {
		coinAcceptorType = config::getString("coinAcceptorType");
		if (coinAcceptorType == "hx616") {
			coinAcceptor_hx616::init();
		} else if (coinAcceptorType == "dg600f") {
			coinAcceptor_dg600f::init();
		}
	}

	float getAccumulatedValue() {
		if (coinAcceptorType == "hx616") {
			return coinAcceptor_hx616::getAccumulatedValue();
		}
		if (coinAcceptorType == "dg600f") {
			return coinAcceptor_dg600f::getAccumulatedValue();
		}
		return 0.00f;
	}

	void resetAccumulatedValue() {
		logger::write("Resetting coin acceptor accumulated value");
		if (coinAcceptorType == "hx616") {
			coinAcceptor_hx616::resetAccumulatedValue();
		} else if (coinAcceptorType == "dg600f") {
			coinAcceptor_dg600f::resetAccumulatedValue();
		}
	}

	bool isInhibited() {
		return inhibited;
	}

	void inhibit() {
		logger::write("Inhibiting coin acceptor");
		if (coinAcceptorType == "dg600f") {
			coinAcceptor_dg600f::inhibit();
		}
		inhibited = true;
	}

	void disinhibit() {
		logger::write("Disinhibiting coin acceptor");
		if (coinAcceptorType == "dg600f") {
			coinAcceptor_dg600f::disinhibit();
		}
		inhibited = false;
	}
}
