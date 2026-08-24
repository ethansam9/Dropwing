#ifndef MOUSE__H_
#define MOUSE__H_

#include <zephyr/kernel.h>

struct mouse_state {
    uint8_t type;
    uint8_t buttons;
    int16_t dx;
    int16_t dy;
    //int8_t wheel;
    //uint8_t battery;
};

//extern struct mouse_state live_state;
extern struct mouse_state tx_state;
extern volatile bool mouse_change;

void mouse_motion_update(int16_t x, int16_t y);
void mouse_clear_motion();
void mouse_button_update(uint8_t button, bool state);
void mouse_snapshot(struct mouse_state *state);
#endif