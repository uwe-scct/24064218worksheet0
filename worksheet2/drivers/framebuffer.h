
#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

void fb_clear(void);

void fb_move(unsigned short x, unsigned short y);

void fb_set_color(unsigned char foreground,
                  unsigned char background);

void fb_put_char(char c);

void fb_write(const char *text);

void fb_write_dec(int number);

#endif
