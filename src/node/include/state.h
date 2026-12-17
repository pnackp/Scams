#ifndef STATE_H
#define STATE_H

#pragma once

#include <libwebsockets.h>

struct MachineState {
    struct lws_context *ctx;
    struct lws *central_wsi;
    lws_sorted_usec_list_t sul;
    uint16_t retry_count;
    int is_central_connected;
    struct lws_protocols *protocols;
    const lws_retry_bo_t *retry_policy;
};

#endif