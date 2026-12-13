#include <libwebsockets.h>
#include <string.h>
#include <signal.h>

static volatile int s_signal = 0;

static void S_SIGNAL_HANDLER(int signo) {
  (void) signo;
  s_signal = 1;
  return;
}

static int ws_service_callback(struct lws *wsi, enum lws_callback_reasons reason, void *user, void *in, size_t len){
    switch (reason) {

      case LWS_CALLBACK_ESTABLISHED :
        break; 
      default:
        break;
    }

    return 0;
}

int main () {
 
  signal(SIGINT , S_SIGNAL_HANDLER);
  signal(SIGKILL , S_SIGNAL_HANDLER);

  struct lws_protocols protocal;
  struct lws_context_creation_info info;

  protocal.name = "websocket-nack";
  protocal.callback = ws_service_callback; // ***
  protocal.rx_buffer_size = 0;
  protocal.per_session_data_size = 4096;

  memset(&info, 0 , sizeof(info));
  info.port = 8080;
  info.protocols = &protocal;
  info.iface = NULL;

  struct lws_context *ctx = lws_create_context(&info);

  if (ctx == NULL)
  {
    lwsl_err("lws init failed\n");
    lws_context_destroy(ctx);
    return 1;
  }

  lwsl_warn("Websocket is running....\n");
  
  while (!s_signal) {
    lws_service(ctx , 100);
  }

  lws_context_destroy(ctx); 

  return 0;
}
