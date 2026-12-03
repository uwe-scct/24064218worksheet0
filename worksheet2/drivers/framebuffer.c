
#include "framebuffer.h"

#define FB_ADDRESS 0xB8000
#define FB_WIDTH 80
#define FB_HEIGHT 25

static volatile unsigned short *fb =
    (volatile unsigned short *)FB_ADDRESS;

static unsigned short cursor = 0;
static unsigned char colour = 0x0F;

static void outb(unsigned short port, unsigned char value)
{
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

static void update_cursor(void)
{
    outb(0x3D4, 14);
    outb(0x3D5, (cursor >> 8) & 0xFF);

    outb(0x3D4, 15);
    outb(0x3D5, cursor & 0xFF);
}

void fb_clear(void)
{
    unsigned int i;

    for (i = 0; i < FB_WIDTH * FB_HEIGHT; i++)
    {
        fb[i] = ((unsigned short)colour << 8) | ' ';
    }

    cursor = 0;
    update_cursor();
}

void fb_move(unsigned short x, unsigned short y)
{
    if (x >= FB_WIDTH || y >= FB_HEIGHT)
        return;

    cursor = y * FB_WIDTH + x;
    update_cursor();
}

void fb_set_color(unsigned char foreground,
                  unsigned char background)
{
    colour = (background << 4) | (foreground & 0x0F);
}

void fb_put_char(char c)
{
    unsigned int i;

    if (c == '\n')
    {
        cursor = ((cursor / FB_WIDTH) + 1) * FB_WIDTH;
    }
    else
    {
        if (cursor < FB_WIDTH * FB_HEIGHT)
        {
            fb[cursor] = ((unsigned short)colour << 8) | (unsigned char)c;
            cursor++;
        }
    }

    if (cursor >= FB_WIDTH * FB_HEIGHT)
    {
        for (i = 0; i < FB_WIDTH * (FB_HEIGHT - 1); i++)
        {
            fb[i] = fb[i + FB_WIDTH];
        }

        for (i = FB_WIDTH * (FB_HEIGHT - 1);
             i < FB_WIDTH * FB_HEIGHT; i++)
        {
            fb[i] = ((unsigned short)colour << 8) | ' ';
        }

        cursor = FB_WIDTH * (FB_HEIGHT - 1);
    }

    update_cursor();
}

void fb_write(const char *text)
{
    while (*text)
    {
        fb_put_char(*text);
        text++;
    }
}

void fb_write_dec(int number)
{
    char buffer[12];
    unsigned int value;
    int i = 0;

    if (number < 0)
    {
        fb_put_char('-');
        value = 0u - (unsigned int)number;
    }
    else
    {
        value = (unsigned int)number;
    }

    if (value == 0)
    {
        fb_put_char('0');
        return;
    }

    while (value > 0)
    {
        buffer[i++] = '0' + (value % 10);
        value /= 10;
    }

    while (i > 0)
    {
        fb_put_char(buffer[--i]);
    }
}
