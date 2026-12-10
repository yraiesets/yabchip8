#include "../includes/menu.h"
#include "../includes/display.h"
#include "../includes/text.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define MENU_TITLE "YABCHIP8 - Made by Pte Raies"
#define SCALE 2
#define CHAR_WIDTH (FONT_SIZE * SCALE)
#define ROW_X 24                           // left margin of the lines
#define ROW_W (WINDOW_WIDTH - 2 * ROW_X)   // width of the lines
#define ROW_H 24                           // height of the lines
#define ARROW_LEFT_X 150                   // position of '<'
#define ARROW_RIGHT_X (ROW_X + ROW_W - 40) // position of '>'
#define BUTTON_W 192                       // START & QUIT label width

enum
{
    ITEM_ROM,
    ITEM_MODE,
    ITEM_START,
    ITEM_QUIT,
    ITEM_COUNT
};

// Vertical position of the lines
static const int item_y[ITEM_COUNT] = {72, 112, 168, 200};

static void set_color(SDL_Renderer *renderer, bool white)
{
    if (white)
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    else
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
}

// Name file without the folder
static const char *file_name(const char *path)
{

    const char *slash = strrchr(path, '/');

    return slash != NULL ? slash + 1 : path;
}

// Line "LABEL   <   valeur   >"
static void draw_choice(SDL_Renderer *renderer, int item, bool selected,
                        const char *label, const char *value)
{
    int y = item_y[item];
    int text_y = y + (ROW_H - FONT_SIZE * SCALE) / 2;

    if (selected)
    {
        SDL_Rect row = {ROW_X, y, ROW_W, ROW_H};
        set_color(renderer, true);
        SDL_RenderFillRect(renderer, &row);
    }
    set_color(renderer, !selected);

    text_draw(renderer, ROW_X + 16, text_y, SCALE, label);
    text_draw(renderer, ARROW_LEFT_X, text_y, SCALE, "<");
    text_draw(renderer, ARROW_RIGHT_X, text_y, SCALE, ">");

    int area_x = ARROW_LEFT_X + CHAR_WIDTH;
    int area_w = ARROW_RIGHT_X - area_x;
    int max_chars = area_w / CHAR_WIDTH - 1;

    char shown[64];
    if ((int)strlen(value) > max_chars)
        snprintf(shown, sizeof(shown), "%.*s...", max_chars - 3, value);
    else
        snprintf(shown, sizeof(shown), "%s", value);

    text_draw(renderer, area_x + (area_w - text_width(shown, SCALE)) / 2, text_y,
              SCALE, shown);
}

// [ START ] OR [ QUIT ]
static void draw_button(SDL_Renderer *renderer, int item, bool selected,
                        const char *label)
{
    int x = (WINDOW_WIDTH - BUTTON_W) / 2;
    int y = item_y[item];

    if (selected)
    {
        SDL_Rect button = {x, y, BUTTON_W, ROW_H};
        set_color(renderer, true);
        SDL_RenderFillRect(renderer, &button);
    }
    set_color(renderer, !selected);
    text_draw(renderer, x + (BUTTON_W - text_width(label, SCALE)) / 2,
              y + (ROW_H - FONT_SIZE * SCALE) / 2, SCALE, label);
}

static void draw_menu(SDL_Renderer *renderer, char roms[][ROM_PATH_LEN],
                      int rom_count, int rom_index, t_mode mode,
                      int selected)
{

    set_color(renderer, false);
    SDL_RenderClear(renderer);

    set_color(renderer, true);
    text_draw(renderer, (WINDOW_WIDTH - text_width(MENU_TITLE, SCALE)) / 2, 16,
              SCALE, MENU_TITLE);
    SDL_RenderDrawLine(renderer, ROW_X, 48, WINDOW_WIDTH - ROW_X, 48);

    const char *rom = rom_count > 0 ? file_name(roms[rom_index]) : "no ROM detected";
    draw_choice(renderer, ITEM_ROM, selected == ITEM_ROM, "ROM", rom);

    draw_choice(renderer, ITEM_MODE, selected == ITEM_MODE, "MODE",
                mode == MODE_EMULATOR ? "EMULATOR" : "DISASSEMBLER");

    draw_button(renderer, ITEM_START, selected == ITEM_START, "[ START ]");
    draw_button(renderer, ITEM_QUIT, selected == ITEM_QUIT, "[ QUIT ]");

    const char *help =
        "Up/Down: choose  Left/Right: change  Enter: start  Escape: quit";
    set_color(renderer, true);
    text_draw(renderer, (WINDOW_WIDTH - text_width(help, 1)) / 2,
              WINDOW_HEIGHT - 24, 1, help);

    SDL_RenderPresent(renderer);
}

static void change_value(int selected, int direction, int rom_count,
                         int *rom_index, t_mode *mode)
{
    if (selected == ITEM_ROM && rom_count > 0)
        *rom_index = (*rom_index + direction + rom_count) % rom_count;
    else if (selected == ITEM_MODE)
        *mode = (*mode == MODE_EMULATOR) ? MODE_DISASSEMBLER : MODE_EMULATOR;
}

t_menu_result menu_run(SDL_Renderer *renderer, char roms[][ROM_PATH_LEN],
                       int rom_count, int *rom_index, t_mode *mode)
{

    int selected = ITEM_START;

    if (*rom_index < 0 || *rom_index >= rom_count)
        *rom_index = 0;

    SDL_FlushEvents(SDL_KEYDOWN, SDL_KEYUP);

    while (true)
    {
        draw_menu(renderer, roms, rom_count, *rom_index, *mode, selected);

        SDL_Event event;
        if (!SDL_WaitEvent(&event))
            continue;

        if (event.type == SDL_QUIT)
            return MENU_QUIT;

        if (event.type != SDL_KEYDOWN)
            continue;

        switch (event.key.keysym.sym)
        {
        case SDLK_ESCAPE:
            return MENU_QUIT;

        case SDLK_UP:
            selected = (selected + ITEM_COUNT - 1) % ITEM_COUNT;
            break;

        case SDLK_DOWN:
            selected = (selected + 1) % ITEM_COUNT;
            break;

        case SDLK_LEFT:
            change_value(selected, -1, rom_count, rom_index, mode);
            break;

        case SDLK_RIGHT:
            change_value(selected, +1, rom_count, rom_index, mode);
            break;

        case SDLK_RETURN:
        case SDLK_KP_ENTER:
            if (selected == ITEM_QUIT)
                return MENU_QUIT;
            if (rom_count > 0)
                return MENU_START;
            break;
        }
    }
}