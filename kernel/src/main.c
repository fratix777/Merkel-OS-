#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include "limine.h"

__attribute__((used, section(".limine_requests")))
static volatile uint64_t base_revision[] = LIMINE_BASE_REVISION(6);

__attribute__((used, section(".limine_requests")))
static volatile struct limine_framebuffer_request framebuffer_request = {
    .id = LIMINE_FRAMEBUFFER_REQUEST_ID,
    .revision = 0
};

__attribute__((used, section(".limine_requests_start")))
static volatile uint64_t requests_start[] = LIMINE_REQUESTS_START_MARKER;

__attribute__((used, section(".limine_requests_end")))
static volatile uint64_t requests_end[] = LIMINE_REQUESTS_END_MARKER;

static void halt(void)
{
    for (;;)
        __asm__ volatile ("hlt");
}

static uint32_t channel(uint8_t value, uint8_t size, uint8_t shift)
{
    uint64_t max = ((uint64_t)1 << size) - 1;
    return (uint32_t)(((uint64_t)value * max / 255) << shift);
}

void kernel_main(void)
{
    if (!LIMINE_BASE_REVISION_SUPPORTED(base_revision))
        halt();

    if (framebuffer_request.response == NULL ||
        framebuffer_request.response->framebuffer_count < 1)
        halt();

    struct limine_framebuffer *fb =
        framebuffer_request.response->framebuffers[0];

    if (fb->memory_model != LIMINE_FRAMEBUFFER_RGB ||
        fb->bpp != 32 || fb->address == NULL)
        halt();

    volatile uint32_t *pixels = fb->address;

    uint32_t dark =
        channel(8, fb->red_mask_size, fb->red_mask_shift) |
        channel(12, fb->green_mask_size, fb->green_mask_shift) |
        channel(8, fb->blue_mask_size, fb->blue_mask_shift);

    uint32_t green =
        channel(0, fb->red_mask_size, fb->red_mask_shift) |
        channel(255, fb->green_mask_size, fb->green_mask_shift) |
        channel(40, fb->blue_mask_size, fb->blue_mask_shift);

    for (size_t y = 0; y < fb->height; y++) {
        for (size_t x = 0; x < fb->width; x++) {
            bool band = y > fb->height / 3 &&
                        y < fb->height / 3 + fb->height / 12;

            pixels[y * (fb->pitch / 4) + x] = band ? green : dark;
        }
    }

    halt();
}
