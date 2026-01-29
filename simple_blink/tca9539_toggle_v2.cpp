#include <gpiod.h>
#include <chrono>
#include <csignal>
#include <iostream>
#include <thread>
#include <vector>

static volatile std::sig_atomic_t g_stop = 0;
static void on_sigint(int) { g_stop = 1; }

int main()
{
    std::signal(SIGINT, on_sigint);

    const char* chip_path = "/dev/gpiochip14";
    const char* consumer  = "tca9539-toggle";

    std::vector<unsigned int> offsets = { 2, 3, 4, 5, 6 };

    gpiod_chip* chip = gpiod_chip_open(chip_path);
    if (!chip) {
        perror("gpiod_chip_open");
        return 1;
    }

    /* ---- line settings ---- */
    gpiod_line_settings* settings = gpiod_line_settings_new();
    gpiod_line_settings_set_direction(
        settings, GPIOD_LINE_DIRECTION_OUTPUT);
    gpiod_line_settings_set_output_value(
        settings, GPIOD_LINE_VALUE_INACTIVE);

    gpiod_line_config* line_cfg = gpiod_line_config_new();
    if (gpiod_line_config_add_line_settings(
            line_cfg, offsets.data(), offsets.size(), settings) < 0) {
        perror("gpiod_line_config_add_line_settings");
        return 1;
    }

    /* ---- request config (FIX) ---- */
    gpiod_request_config* req_cfg = gpiod_request_config_new();
    gpiod_request_config_set_consumer(req_cfg, consumer);

    gpiod_line_request* req =
        gpiod_chip_request_lines(chip, req_cfg, line_cfg);
    if (!req) {
        perror("gpiod_chip_request_lines");
        return 1;
    }

    gpiod_request_config_free(req_cfg);
    gpiod_line_config_free(line_cfg);
    gpiod_line_settings_free(settings);

    std::cout << "Toggling gpiochip14 offsets 0–4 (Ctrl+C to stop)\n";

    bool on = false;
    std::vector<gpiod_line_value> values(
        offsets.size(), GPIOD_LINE_VALUE_INACTIVE);

    while (!g_stop) {
        on = !on;
        std::fill(values.begin(), values.end(),
                  on ? GPIOD_LINE_VALUE_ACTIVE
                     : GPIOD_LINE_VALUE_INACTIVE);

        if (gpiod_line_request_set_values(req, values.data()) < 0) {
            perror("gpiod_line_request_set_values");
            break;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

    gpiod_line_request_release(req);
    gpiod_chip_close(chip);

    std::cout << "Done.\n";
    return 0;
}
