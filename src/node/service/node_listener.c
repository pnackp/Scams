#include "node_listener.h"
#include <libwebsockets.h>

#define NAME_LEN 50
#define RIP_LEN 50

int listener_event_callback(struct lws *wsi, enum lws_callback_reasons reason, void *user, void *in, size_t len) {

    struct MachineState *machine = (struct MachineState *)lws_context_user(lws_get_context(wsi));

    char name[NAME_LEN];
    lws_get_peer_simple(wsi , name , NAME_LEN );

    switch (reason) {
      case LWS_CALLBACK_ESTABLISHED : 
        lwsl_warn("Received network connect from %s \n", name);
        break;
      case LWS_CALLBACK_CLOSED :
        lwsl_warn("Websocket closed (%s) \n", name);
        break;
      case LWS_CALLBACK_RECEIVE :
        const char *msg = (const char *)in;
        printf("received (%zu bytes): %.*s\n", len, (int)len, msg);
        break;
      default: break;
    }  

    return 0;
}
