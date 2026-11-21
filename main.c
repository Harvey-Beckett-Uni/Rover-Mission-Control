// main.c - the main loop and states

#include "display.h"
#include "input.h"

typedef enum {
    STATE_MENU,
    STATE_PLANNING,
    STATE_RUNNING,
    STATE_SUCCESS,
    STATE_FAILURE,
    STATE_EXIT
} State;

// Each function shows one screen and returns the state to go to next
State do_menu(void);
State do_planning(void);
State do_running(void);
State do_success(void);
State do_failure(void);

int main(void)
{
    State state = STATE_MENU;

    while (state != STATE_EXIT) {
        switch (state) {
            case STATE_MENU:
                state = do_menu();
                break;
            case STATE_PLANNING:
                state = do_planning();
                break;
            case STATE_RUNNING:
                state = do_running();
                break;
            case STATE_SUCCESS:
                state = do_success();
                break;
            case STATE_FAILURE:
                state = do_failure();
                break;
            case STATE_EXIT:
                break;
        }
    }

    show_goodbye();

    return 0;
}

State do_menu(void)
{
    char line[LINE_SIZE];

    show_menu();
    if (!read_line(line, LINE_SIZE)) {
        return STATE_EXIT;
    }

    if (is_key(line, '1')) {
        return STATE_PLANNING;
    }
    if (is_key(line, 'Q')) {
        return STATE_EXIT;
    }

    show_error("That is not on the menu. Type 1 or Q.");
    return STATE_MENU;
}

State do_planning(void)
{
    char line[LINE_SIZE];

    show_planning();
    if (!read_line(line, LINE_SIZE)) {
        return STATE_EXIT;
    }

    if (line[0] == '\0') {
        return STATE_RUNNING;
    }
    if (is_key(line, 'B')) {
        return STATE_MENU;
    }

    show_error("Press Enter or type B.");
    return STATE_PLANNING;
}

State do_running(void)
{
    char line[LINE_SIZE];

    show_running();
    if (!read_line(line, LINE_SIZE)) {
        return STATE_EXIT;
    }

    if (is_key(line, 'S')) {
        return STATE_SUCCESS;
    }
    if (is_key(line, 'F')) {
        return STATE_FAILURE;
    }

    return STATE_RUNNING;
}

State do_success(void)
{
    char line[LINE_SIZE];

    show_success();
    if (!read_line(line, LINE_SIZE)) {
        return STATE_EXIT;
    }

    return STATE_MENU;
}

State do_failure(void)
{
    char line[LINE_SIZE];

    show_failure();
    if (!read_line(line, LINE_SIZE)) {
        return STATE_EXIT;
    }

    return STATE_PLANNING;
}
