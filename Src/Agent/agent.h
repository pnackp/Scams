#ifndef AGENT_H
#define AGENT_H

#include <mongoose/mongoose.h>
#include <stdbool.h>

#define LISTEN_AT "ws://0.0.0.0:8000"
#define CENTRAL_URL "ws://127.0.0.1:3000/ws"

struct Central_Connector {
  bool is_connected;
  const char *connect_to;
  struct mg_connection *connection;
};

struct Node_Listener {
  const char *listen_at;
  struct mg_connection *listener;
};

struct Agent_Connection {
  struct mg_mgr mgr;
  struct Node_Listener node;
  struct Central_Connector central;
};

#endif
