#pragma once

void keyboard_init(void);
int  keyboard_getc_nonblock(void); /* returns -1 if none */
int  keyboard_poll_nonblock(void); /* direct controller poll fallback */
