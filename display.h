// display.h - everything that prints to the screen

#ifndef DISPLAY_H
#define DISPLAY_H

void show_menu(void);
void show_planning(void);
void show_running(void);
void show_success(void);
void show_failure(void);
void show_goodbye(void);
void show_error(const char message[]);

#endif
