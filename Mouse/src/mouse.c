#include "mouse.h"

volatile bool mouse_change = false;
struct mouse_state live_state;
struct mouse_state tx_state;

void mouse_motion_update(int16_t x, int16_t y) {
    live_state.dx +=x;
    live_state.dy +=y;
    mouse_change = true;
}

void mouse_clear_motion() {
    live_state.dx = 0;
    live_state.dy = 0;
    mouse_change = false;
}

void mouse_button_update(uint8_t button, bool state) {
    WRITE_BIT(live_state.buttons, button, state);
    mouse_change = true;
}

void mouse_snapshot(struct mouse_state *state) {
    state->buttons = live_state.buttons;
    state->dx = live_state.dx;
    state->dy = live_state.dy;
}