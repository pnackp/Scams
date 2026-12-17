#ifndef NODE_LISTENER_H
#define NODE_LISTENER_H

#pragma once

#include <libwebsockets.h>
#include <node/include/state.h>

int listener_event_callback(struct lws *wsi, enum lws_callback_reasons reason, void *user, void *in, size_t len);

#endif