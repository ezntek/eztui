/*
 * eztui: Easy but scuffed TUIs.
 *
 * Copyright (C) Eason Qin <eason@ezntek.com>, 2025.
 *
 * This source code form is licensed under the MIT/Expat license. View the full
 * license text in the root of the project directory, or otherwise, obtain a
 * copy from the OSI website.
 */
#ifndef _EZTUI_H
#define _EZTUI_H
#include <stddef.h>
#include <stdio.h>
#include <sys/types.h>

typedef size_t usize;
typedef ssize_t isize;
typedef unsigned char u8;
typedef signed char i8;
typedef unsigned short int u16;
typedef signed short int i16;
typedef unsigned int u32;
typedef signed int i32;
typedef unsigned long long int u64;
typedef signed long long int i64;
typedef float f32;
typedef double f64;
typedef _Bool bool;
#define true  1
#define false 0

#define LENGTH(lst) (i32)(sizeof(lst) / sizeof(lst[0]))

#define S_BOLD "\033[1m"
#define S_DIM  "\033[2m"
#define S_END  "\033[0m"

#define S_BLACK   "\033[30m"
#define S_RED     "\033[31m"
#define S_GREEN   "\033[32m"
#define S_YELLOW  "\033[33m"
#define S_BLUE    "\033[34m"
#define S_MAGENTA "\033[35m"
#define S_CYAN    "\033[36m"
#define S_WHITE   "\033[37m"

#define S_BGBLACK   "\033[40m"
#define S_BGRED     "\033[41m"
#define S_BGGREEN   "\033[42m"
#define S_BGYELLOW  "\033[43m"
#define S_BGBLUE    "\033[44m"
#define S_BGMAGENTA "\033[45m"
#define S_BGCYAN    "\033[46m"
#define S_BGWHITE   "\033[47m"

#define S_CLEAR_SCREEN "\033[2J\033[H"
#define S_CLEAR_LINE   "\r\033[K"

#define S_ENTER_ALT "\033[?1049h"
#define S_LEAVE_ALT "\033[?1049l"

#define S_SHOWCURSOR "\033[?25h"
#define S_HIDECURSOR "\033[?25l"

#define check_alloc(ptr)                                                       \
                                                                               \
    {                                                                          \
        if (ptr == NULL) {                                                     \
            panic("allocation of `%s` failed", #ptr);                          \
            perror("perror");                                                  \
            exit(1);                                                           \
        }                                                                      \
    }

#define eprintf(...) fprintf(stderr, __VA_ARGS__);

#define panic(...)                                                             \
    {                                                                          \
        eprintf("\033[31;1mpanic:\033[0m line %d, func \"%s\" in file "        \
                "\"%s\": ",                                                    \
                __LINE__, __func__, __FILE__);                                 \
        eprintf(__VA_ARGS__);                                                  \
        eprintf(S_DIM                                                          \
                "\n       please report this to the developer.\n" S_END);      \
        exit(1);                                                               \
    }

#define fatal_noexit(...)                                                      \
    {                                                                          \
        eprintf(S_RED S_BOLD "[fatal] " S_END);                                \
        eprintf(S_DIM);                                                        \
        eprintf(__VA_ARGS__);                                                  \
        eprintf(S_END "\n");                                                   \
    }

#define fatal(...)                                                             \
    {                                                                          \
        fatal_noexit(__VA_ARGS__);                                             \
        exit(1);                                                               \
    }

#define warn(...)                                                              \
    {                                                                          \
        eprintf(S_MAGENTA S_BOLD "[warn] " S_END);                             \
        eprintf(S_DIM);                                                        \
        eprintf(__VA_ARGS__);                                                  \
        eprintf(S_END "\n");                                                   \
    }

#define info(...)                                                              \
    {                                                                          \
        eprintf(S_CYAN S_BOLD "[info] " S_END);                                \
        eprintf(S_DIM);                                                        \
        eprintf(__VA_ARGS__);                                                  \
        eprintf(S_END "\n");                                                   \
    }

#define NCOLORS 8
typedef enum {
    BLACK = 0,
    RED,
    GREEN,
    YELLOW,
    BLUE,
    MAGENTA,
    CYAN,
    WHITE,
} Color;

static const char* COLORS[NCOLORS] = {
    [BLACK] = S_BLACK,   [RED] = S_RED,     [GREEN] = S_GREEN,
    [YELLOW] = S_YELLOW, [BLUE] = S_BLUE,   [MAGENTA] = S_MAGENTA,
    [CYAN] = S_CYAN,     [WHITE] = S_WHITE,
};

typedef struct {
    const char** opts;
    const char** tooltips;
    u32 opts_len;
    u32 tooltips_len;
    u32 cur;
    Color activeColor;
    bool showExit;
} Menu;

typedef enum {
    CMD_NULL = 0,
    CMD_LEFT,
    CMD_RIGHT,
    CMD_UP,
    CMD_DOWN,
    CMD_SEL,
    CMD_CUSTOM,
} CommandKind;

typedef struct {
    CommandKind kind;
    char key; // only set when CommandKind is CUSTOM
} Command;

Menu menu_new(const char** opts, u32 opts_len, bool showExit);
Menu menu_new_full(const char** opts, const char** tooltips, u32 opts_len,
                   u32 tooltips_len, Color activeColor, bool showExit);
void menu_draw(Menu* m);
Command menu_get_command(Menu* m);
void menu_handle_command(Menu* m, Command c);
void menu(Menu* m);

#ifdef _EZTUI_IMPLEMENTATION

#define OBR S_DIM "[" S_END
#define CBR S_DIM "]" S_END

#endif // _EZTUI_IMPLEMENTATION

#endif // _EZTUI_H
