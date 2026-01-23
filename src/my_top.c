/*
** EPITECH PROJECT, 2026
** my_top
** File description:
** my_top core program ( no flag )
*/

#include "../include/cli.h"
#include "../include/my_top.h"
#include "../include/ui/ui.h"
#include "../include/core/system.h"
#include <ncurses.h>
#include <time.h>
#include <stdbool.h>

static int handle_frame_update(loop_ctx_t *ctx, int ch)
{
    struct tm *timeinfo;

    if (update_info(ctx->info, ctx->uptime_str) == ERROR_CODE)
        return ERROR_CODE;
    time(ctx->now);
    timeinfo = localtime(ctx->now);
    if ((ch == ERR || ch == KEY_RESIZE) &&
        ui_render_frame(ctx->info, timeinfo, ctx->uptime_str,
            ctx->cfg->username) == ERROR_CODE)
        return ERROR_CODE;
    return SUCCESS_CODE;
}

static int check_frame_limit(int *frame_count, int max_frames)
{
    if (max_frames > 0) {
        (*frame_count)++;
        if (*frame_count >= max_frames)
            return 1;
    }
    return 0;
}

int my_top_loop(loop_ctx_t *ctx)
{
    int ch;
    int frame_count = 1;

    while (true) {
        ch = getch();
        if (ch == 'q' || ch == 'Q')
            break;
        if (handle_frame_update(ctx, ch) == ERROR_CODE) {
            process_list_clear(&ctx->info->process_list);
            return ERROR_CODE;
        }
        if (check_frame_limit(&frame_count, ctx->cfg->max_frames))
            break;
    }
    endwin();
    process_list_clear(&ctx->info->process_list);
    return SUCCESS_CODE;
}

static int render_first_frame(loop_ctx_t *ctx, struct tm *timeinfo)
{
    if (ui_render_frame(ctx->info, timeinfo, ctx->uptime_str,
            ctx->cfg->username) == ERROR_CODE)
        return ERROR_CODE;
    return SUCCESS_CODE;
}

int run_my_top(config_t *cfg)
{
    info_t info = {0};
    char uptime_str[128];
    time_t now;
    struct tm *timeinfo;
    loop_ctx_t ctx = {&info, uptime_str, &now, cfg};

    time(&now);
    timeinfo = localtime(&now);
    if (update_info(&info, uptime_str) == ERROR_CODE)
        return ERROR_CODE;
    init_ncurses(cfg->delay);
    if (render_first_frame(&ctx, timeinfo) == ERROR_CODE)
        return ERROR_CODE;
    return my_top_loop(&ctx);
}
