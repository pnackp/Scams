#ifndef AGENT_H
#define AGENT_H

#include <libwebsockets.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>

struct MachineState {
    struct lws_context *ctx;
    struct lws *central_wsi;
    lws_sorted_usec_list_t sul;
    uint16_t retry_count;
    int is_central_connected;
};

static inline void s_signal_handler(int signo) {
    (void)signo;
    s_signal = 1;
}
#endif