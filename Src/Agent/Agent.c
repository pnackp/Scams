#include "agent.h"

static volatile int s_signal = 0;

static const uint32_t backoff_ms[] = { 1000, 2000, 4000, 8000, 15000 };

static const lws_retry_bo_t central_retry_policy = {
    .retry_ms_table          = backoff_ms,
    .retry_ms_table_count    = LWS_ARRAY_SIZE(backoff_ms),
    .conceal_count           = LWS_RETRY_CONCEAL_ALWAYS,
    .secs_since_valid_ping   = 10,
    .secs_since_valid_hangup = 20,
    .jitter_percent          = 20,
};

static struct lws_protocols protocols[] = {
    {
        .name = "nodes-listener",
        .callback = NULL,
        .user = NULL
    },
    {
        .name = "central_connection",
        .callback = NULL,
        .user = NULL
    },
    LWS_PROTOCOL_LIST_TERM
};

static void connect_to_central_cb(lws_sorted_usec_list_t *sul) {
    
    struct MachineState *machine = lws_container_of(sul, struct MachineState, sul);

    struct lws_client_connect_info ccinfo;
    memset(&ccinfo, 0, sizeof(ccinfo));
    ccinfo.context = machine->ctx;
    ccinfo.address = "127.0.0.1";
    ccinfo.port = 8080;
    ccinfo.path = "/";
    ccinfo.host = lws_canonical_hostname(machine->ctx);
    ccinfo.origin = "origin";
    ccinfo.protocol = protocols[1].name ;
    ccinfo.local_protocol_name = "central_connection";
    ccinfo.pwsi = &machine->central_wsi;
    ccinfo.retry_and_idle_policy = &central_retry_policy;

    lwsl_notice("[Central] Attempting to connect (attempt #%u)...\n", machine->retry_count + 1);

    if (lws_client_connect_via_info(&ccinfo) == NULL) {
        lwsl_warn("[Central] Immediate connect error, scheduling retry...\n");
        lws_retry_sul_schedule(machine->ctx, 0, &machine->sul, &central_retry_policy, connect_to_central_cb, &machine->retry_count);
    }

    return;
}

static int listener_event_callback(struct lws *wsi, enum lws_callback_reasons reason, void *user, void *in, size_t len) {
    
    switch (reason) {
      case LWS_CALLBACK_ESTABLISHED :
        break;
      case LWS_CALLBACK_CLOSED:
        break;
      default: break;
    }  

    return 0;
}

static int central_event_callback(struct lws *wsi, enum lws_callback_reasons reason, void *user, void *in, size_t len) {

    if (wsi == NULL) return 0;

    struct MachineState *machine = (struct MachineState *)lws_context_user(lws_get_context(wsi));

    switch (reason) {
        case LWS_CALLBACK_CLIENT_ESTABLISHED:
            lwsl_warn("[Central] Connected to Central\n");
            machine->retry_count = 0;
            machine->is_central_connected = 1;
            break;

        case LWS_CALLBACK_CLIENT_CONNECTION_ERROR:
        case LWS_CALLBACK_CLIENT_CLOSED:
            lwsl_err("[Central] Can't connect / closed -> scheduling retry...\n");
            machine->is_central_connected = 0;
            machine->central_wsi = NULL;

            lws_retry_sul_schedule(machine->ctx, 0, &machine->sul, &central_retry_policy, connect_to_central_cb, &machine->retry_count);
            break;

        default:
            break;
    }

    return 0;
}

int main(void) {

    signal(SIGINT, s_signal_handler);
    signal(SIGTERM, s_signal_handler);

    protocols[0].callback = listener_event_callback;
    protocols[1].callback = central_event_callback;

    struct MachineState machine;
    memset(&machine, 0, sizeof(machine));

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
