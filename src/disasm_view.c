#include "../includes/disasm_view.h"
#include "../includes/disassembler.h"
#include "../includes/display.h"
#include "../includes/menu.h"
#include "../includes/text.h"
#include <stdio.h>
#include <string.h>

#define SCALE 2
#define LINE_H (FONT_SIZE * SCALE + 2)
#define ROWS ((WINDOW_HEIGHT - 2 * LINE_H) / LINE_H)

static const char *file_name(const char *path)
{
    const char *slash = strrchr(path, '/');
    return slash != NULL ? slash + 1 : path;
}

static void draw_bar(SDL_Renderer *renderer, int y, const char *str)
{
    SDL_Rect bar = {0, y, WINDOW_WIDTH, LINE_H};
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &bar);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    text_draw(renderer, 4, y + 1, SCALE, str);
}

static void draw_view(SDL_Renderer *renderer, t_rom rom, const char *name,
                      long first, const char *status)
{

    char line[DISASM_LINE_LEN];
    long total = (long)disassembler_line_count(rom);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    snprintf(line, sizeof(line), "%.22s (%zu bytes)", name, rom_get_size(rom));
    draw_bar(renderer, 0, line);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    for (long row = 0; row < ROWS && first + row < total; row++)
    {
        disassemble_line(rom, (size_t)(first + row), line, sizeof(line));
        text_draw(renderer, 4, LINE_H + 1 + (int)row * LINE_H, SCALE, line);
    }

    long last = first + ROWS < total ? first + ROWS : total;
    if (status[0] != '\0')
        snprintf(line, sizeof(line), "%.38s", status);
    else
        snprintf(line, sizeof(line), "Esc: menu  S: save  %ld-%ld/%ld", first + 1,
                 last, total);
    draw_bar(renderer, WINDOW_HEIGHT - LINE_H, line);

    SDL_RenderPresent(renderer);
}

bool disasm_view_run(SDL_Renderer *renderer, const char *rom_path)
{

    t_rom rom = load_rom_in_memory(rom_path);

    if (rom == NULL)
        return true;

    const char *name = file_name(rom_path);
    long total = (long)disassembler_line_count(rom);
    long max_first = total > ROWS ? total - ROWS : 0;
    long first = 0;
    bool open = true;
    char status[ROM_PATH_LEN + 32] = "";

    SDL_FlushEvents(SDL_KEYDOWN, SDL_KEYUP);

    while (true)
    {

        draw_view(renderer, rom, name, first, status);

        SDL_Event event;
        if (!SDL_WaitEvent(&event))
            continue;

        if (event.type == SDL_QUIT)
        {
            open = false;
            break;
        }

        if (event.type == SDL_MOUSEWHEEL)
            first -= 3 * event.wheel.y;

        if (event.type == SDL_KEYDOWN)
        {
            SDL_Keycode key = event.key.keysym.sym;

            status[0] = '\0';

            if (key == SDLK_s)
            {
                char out_path[ROM_PATH_LEN + 16];
                snprintf(out_path, sizeof(out_path), "%s.asm.txt", rom_path);
                if (disassembler_save(rom, out_path))
                    snprintf(status, sizeof(status), "Saved: %s", file_name(out_path));
                else
                    snprintf(status, sizeof(status), "Error: cannot write file");
            }

            if (key == SDLK_ESCAPE)
                break;
            if (key == SDLK_UP)
                first -= 1;
            if (key == SDLK_DOWN)
                first += 1;
            if (key == SDLK_PAGEUP)
                first -= ROWS;
            if (key == SDLK_PAGEDOWN)
                first += ROWS;
            if (key == SDLK_HOME)
                first = 0;
            if (key == SDLK_END)
                first = max_first;
        }

        if (first > max_first)
            first = max_first;
        if (first < 0)
            first = 0;
    }

    free_rom_from_memory(rom);
    return open;
}