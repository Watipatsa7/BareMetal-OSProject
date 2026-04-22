#pragma once

void pic_init(void);
void pic_eoi(unsigned irq);
void pic_set_mask(unsigned irq, int masked);
