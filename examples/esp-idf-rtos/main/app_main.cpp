#include "app.h"
#include "button.h"
#include "coin-acceptor.h"
#include "config.h"
#include "events.h"
#include "logger.h"
#include "screen.h"

#include <esp_err.h>
#include <nvs_flash.h>

extern "C" void app_main(void) {
	esp_err_t err = nvs_flash_init();
	if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
		ESP_ERROR_CHECK(nvs_flash_erase());
		err = nvs_flash_init();
	}
	ESP_ERROR_CHECK(err);

	config::init();
	logger::init();
	logger::write(config::getConfigurationsAsString());
	events::init();
	screen::init();
	coinAcceptor::init();
	button::init();
	app::start();
}
