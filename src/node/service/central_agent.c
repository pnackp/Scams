#include "central_agent.h"

void connect_to_central_cb(lws_sorted_usec_list_t *sul) {
    
    struct MachineState *machine = lws_container_of(sul, struct MachineState, sul);

    struct lws_client_connect_info ccinfo;
    memset(&ccinfo, 0, sizeof(ccinfo));
    ccinfo.context = machine->ctx;
    ccinfo.address = "127.0.0.1";
    ccinfo.port = 8080;
    ccinfo.path = "/";
    ccinfo.host = lws_canonical_hostname(machine->ctx);
    ccinfo.origin = "origin";
    ccinfo.protocol = machine->protocols[1].name ;
    ccinfo.local_protocol_name = "central_connection";
    ccinfo.pwsi = &machine->central_wsi;
    ccinfo.retry_and_idle_policy = machine->retry_policy;

    lwsl_notice("[Central] Attempting to connect (attempt #%u)...\n", machine->retry_count + 1);

    if (lws_client_connect_via_info(&ccinfo) == NULL) {
        lwsl_warn("[Central] Immediate connect error, scheduling retry...\n");
        lws_retry_sul_schedule(machine->ctx, 0, &machine->sul, machine->retry_policy, connect_to_central_cb, &machine->retry_count);
    }

    return;
}

int central_event_callback(struct lws *wsi, enum lws_callback_reasons reason, void *user, void *in, size_t len) {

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

            lws_retry_sul_schedule(machine->ctx, 0, &machine->sul, machine->retry_policy, connect_to_central_cb, &machine->retry_count);
            break;

        default:
            break;
    }

    return 0;
}