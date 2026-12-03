
#include "framebuffer.h"

int sum_of_three(int a, int b, int c)
{
    return a + b + c;
}

int multiply_two(int a, int b)
{
    return a * b;
}

int largest_of_three(int a, int b, int c)
{
    int largest = a;

    if (b > largest)
        largest = b;

    if (c > largest)
        largest = c;

    return largest;
}

void kmain(void)
{
    int sum = sum_of_three(10, 20, 30);
    int multiplication = multiply_two(6, 7);
    int largest = largest_of_three(4, 9, 2);

    fb_clear();

    fb_set_color(15, 0);
    fb_write("WORKSHEET 2 - TASK 3");
    fb_put_char('\n');

    fb_write("==============================");
    fb_put_char('\n');

    fb_write("Framebuffer driver is working!");
    fb_put_char('\n');
    fb_put_char('\n');

    fb_set_color(14, 0);
    fb_write("Task 2 function tests:");
    fb_put_char('\n');

    fb_set_color(15, 0);

    fb_write("Sum of three: ");
    fb_write_dec(sum);
    fb_put_char('\n');

    fb_write("Multiply two: ");
    fb_write_dec(multiplication);
    fb_put_char('\n');

    fb_write("Largest of three: ");
    fb_write_dec(largest);
    fb_put_char('\n');

    fb_set_color(11, 0);
    fb_write("Colour test: CYAN TEXT");
    fb_put_char('\n');

    fb_set_color(12, 0);
    fb_write("Red text test");
    fb_put_char('\n');

    fb_move(0, 12);
    fb_write("Cursor successfully moved to row 12.");

    while (1)
    {
        __asm__ volatile ("hlt");
    }
}
