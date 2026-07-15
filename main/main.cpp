#include "app.hpp"
#include "esp_log.h"

static const char *TAG = "Main";

extern "C" void app_main(void)
{
    ESP_LOGI(TAG, "Music display application");
    Application app;
    app.initialize();
    app.run();
}
