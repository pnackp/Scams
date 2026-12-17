#include <libwebsockets.h>
#include <signal.h>
#include <string.h>
#include <cJson/cJSON.h>
#include <node/include/state.h>
#include <node/service/node_listener.h>
#include <node/service/central_agent.h>

static volatile int s_signal = 0;

static void s_signal_handler(int signo) {
    (void)signo;
    s_signal = 1;
    return;
}

static const uint32_t backoff_ms[] = { 1000, 2000, 4000, 8000, 15000 };

static struct lws_protocols protocols[] = {
    {
        .name = "nodes-listener",
        .callback = NULL,
        .rx_buffer_size = 4096,
        .user = NULL
    },
    {
        .name = "central_connection",
        .callback = NULL,
        .user = NULL
    },
    LWS_PROTOCOL_LIST_TERM
};

static const lws_retry_bo_t central_retry_policy = {
    .retry_ms_table          = backoff_ms,
    .retry_ms_table_count    = LWS_ARRAY_SIZE(backoff_ms),
    .conceal_count           = LWS_RETRY_CONCEAL_ALWAYS,
    .secs_since_valid_ping   = 10,
    .secs_since_valid_hangup = 20,
    .jitter_percent          = 20,
};

int main(void) {

    signal(SIGINT, s_signal_handler);
    signal(SIGTERM, s_signal_handler);

    struct MachineState machine;
    memset(&machine, 0, sizeof(machine));
    machine.protocols = protocols;

    machine.protocols[0].callback = listener_event_callback;
    machine.protocols[1].callback = central_event_callback;

    machine.retry_policy = &central_retry_policy;

    struct lws_context_creation_info info;
    memset(&info, 0, sizeof(info));
    info.port = 8080;
    info.protocols = protocols;
    info.timeout_secs = 5;
    info.user = &machine;

    machine.ctx = lws_create_context(&info);
    
    if (machine.ctx == NULL) {
        lwsl_err("lws init failed\n");
        return 1;
    }

    lwsl_warn("Agent server is listening on port 8080...\n");
 
    connect_to_central_cb(&machine.sul);

    while (!s_signal) {
        lws_service(machine.ctx, 100);
    }

    lwsl_warn("Service stopping...\n");
    lws_sul_cancel(&machine.sul);
    lws_context_destroy(machine.ctx);

    return 0;
}
