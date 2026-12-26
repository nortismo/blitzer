// Blitzer: a short press of the button takes a photo and prints a ticket, a long press toggles
// the rotating light.

#include "capture.h"
#include "esp_check.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "printer.h"
#include "rotating_light.h"
#include "sequence.h"
#include "ticket.h"
#include "trigger.h"

static const char *TAG = "blitzer";

typedef struct {
    uint8_t *work;
    uint8_t *dots;
    bool flash;
    int64_t photo_taken;
    int64_t ticket_drawn;
} job_t;

static bool make_ticket(void *context)
{
    job_t *job = context;
    capture_photo_t photo;
    const esp_err_t err = capture_take(&photo);
    job->flash = photo.flash;
    if (err != ESP_OK) {
        return false;
    }
    job->photo_taken = esp_timer_get_time();
    const ticket_photo_t image = {photo.pixels, photo.width, photo.height};
    const bool ok = ticket_draw(&image, job->work, job->dots);
    capture_release();
    job->ticket_drawn = esp_timer_get_time();
    return ok;
}

static bool send_ticket(void *context)
{
    const job_t *job = context;
    return printer_send(job->dots) == ESP_OK;
}

static void handle_press(job_t *job, int64_t pressed)
{
    const steps_t steps = {make_ticket, send_ticket, job};
    const outcome_t outcome = sequence_run(&steps);
    const int64_t end = esp_timer_get_time();
    switch (outcome) {
        case TICKET_SENT:
            ESP_LOGI(
                TAG,
                "ticket sent: photo %lld ms, image %lld ms, sending %lld ms, total %lld ms",
                (job->photo_taken - pressed) / 1000,
                (job->ticket_drawn - job->photo_taken) / 1000,
                (end - job->ticket_drawn) / 1000, (end - pressed) / 1000);
            break;
        case TICKET_NO_PHOTO:
            ESP_LOGE(TAG, "no ticket: no photo after %lld ms", (end - pressed) / 1000);
            break;
        case TICKET_NOT_SENT:
            ESP_LOGE(TAG, "ticket dropped: not sent after %lld ms",
                     (end - job->ticket_drawn) / 1000);
            break;
    }
    if (job->flash) {
        ESP_LOGI(TAG, "flash used, on for %lld ms, signal %d",
                 capture_flash_on_time_us() / 1000, capture_flash_level());
    } else {
        ESP_LOGI(TAG, "flash not used, signal %d", capture_flash_level());
    }
}

static esp_err_t start(job_t *job)
{
    ESP_RETURN_ON_ERROR(capture_init_flash(), TAG, "flash pin");
    ESP_RETURN_ON_ERROR(rotating_light_init(), TAG, "rotating light");
    ESP_RETURN_ON_ERROR(trigger_start(rotating_light_toggle, capture_flash_ready), TAG,
                        "button");
    job->work = heap_caps_malloc(TICKET_PHOTO_BYTES, MALLOC_CAP_SPIRAM);
    job->dots = heap_caps_malloc(TICKET_DOTS_BYTES, MALLOC_CAP_SPIRAM);
    ESP_RETURN_ON_FALSE(job->work && job->dots, ESP_ERR_NO_MEM, TAG, "memory");
    ESP_RETURN_ON_ERROR(capture_start(), TAG, "camera");
    ESP_RETURN_ON_ERROR(printer_start(trigger_set_printer), TAG, "Wi-Fi");
    return ESP_OK;
}

void app_main(void)
{
    static job_t job;
    const esp_err_t err = start(&job);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "start-up failed: %s; restart the device", esp_err_to_name(err));
        trigger_set_state(STATE_FAILED);
        return;
    }
    ESP_LOGI(TAG, "started, flash signal %d", capture_flash_level());
    while (true) {
        trigger_set_state(STATE_READY);
        handle_press(&job, trigger_wait());
    }
}
