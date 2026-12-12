#include "agent.h" 

static volatile sig_atomic_t s_signo = 0;

static void signal_handler(int signo) {
  s_signo = signo;
}

void graceful_close_all_ws(struct mg_mgr *mgr) {

    struct mg_connection *c;
    
    for (c = mgr->conns; c != NULL; c = c->next) {
        if (c->is_websocket && !c->is_listening) {
            mg_ws_send(c, "", 0, WEBSOCKET_OP_CLOSE);
            c->is_draining = 1; 
        }
    }

    return;
}

static void central_event_handler(struct mg_connection *c, int ev, void *ev_data) {
  
  struct Agent_Connection *agent = (struct Agent_Connection *)c->fn_data;

  if (ev == MG_EV_WS_OPEN) {

    if (agent->central.connection == c) {
      agent->central.is_connected = true;
      printf("Connected to central.\n");
    }

  } else if (ev == MG_EV_ERROR) {
    
    fprintf(stderr, "Central connection error: %s\n", (char *)ev_data);

  } else if (ev == MG_EV_CLOSE) {
    
    if (agent->central.connection == c) {
      agent->central.is_connected = false;
      agent->central.connection = NULL;
      printf("Disconnected from central.\n");
    }
    
    graceful_close_all_ws(&agent->mgr);

  }
  return;
}

static void node_event_handler(struct mg_connection *c, int ev, void *ev_data) {

  struct Agent_Connection *agent = (struct Agent_Connection *)c->fn_data;

  if (ev == MG_EV_HTTP_MSG) {

    //if (!agent->central.is_connected || agent->central.connection == NULL) {
    //  mg_http_reply(c, 503, "Content-Type: application/json\r\n", "{%m:%m}\n", MG_ESC("message"), MG_ESC("central disconnected"));
    //  return;
    //}

    struct mg_http_message *hm = (struct mg_http_message *)ev_data;
    mg_ws_upgrade(c, hm, NULL);

  }
  else if (ev == MG_EV_WS_MSG) {

    struct mg_ws_message *msg = (struct mg_ws_message*) ev_data;
    uint8_t msg_flag = msg->flags & 0x0F;
    
    if (msg_flag != WEBSOCKET_OP_TEXT) return;

  }

  return;
}

static void central_connect_retry(void *arg) {
  struct Agent_Connection *agent = (struct Agent_Connection *)arg;

  if (agent->central.connection == NULL) {
    printf("Retry connect to central...\n");
    agent->central.connection = mg_ws_connect(&agent->mgr, agent->central.connect_to, central_event_handler, agent, NULL);
  }

  return;
}

int main(void) {

  signal(SIGINT, signal_handler);
  signal(SIGTERM, signal_handler);

  struct Agent_Connection agent_connection = {
      .node = {
          .listen_at = "http://0.0.0.0:8000",
          .listener = NULL,
      },
      .central = {
          .is_connected = false,
          .connect_to = "ws://127.0.0.1:3000/ws",
          .connection = NULL,
      },
  };

  mg_mgr_init(&agent_connection.mgr);

  agent_connection.node.listener = mg_http_listen(&agent_connection.mgr, agent_connection.node.listen_at, node_event_handler, &agent_connection);

  if (agent_connection.node.listener == NULL) {
    fprintf(stderr, "Failed to listen on %s\n", agent_connection.node.listen_at);
    mg_mgr_free(&agent_connection.mgr);
    return 1;
  }

  mg_timer_add(&agent_connection.mgr, 3000, MG_TIMER_REPEAT | MG_TIMER_RUN_NOW, central_connect_retry, &agent_connection);

  while (s_signo == 0) {
    mg_mgr_poll(&agent_connection.mgr, 200);
  }

  mg_mgr_free(&agent_connection.mgr);

  return 0;
}
