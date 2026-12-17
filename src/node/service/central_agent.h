#ifndef CENTRAL_AGENT_H
#define CENTRAL_AGENT_H

#pragma once

#include <libwebsockets.h>
#include <node/include/state.h>

void connect_to_central_cb(lws_sorted_usec_list_t *sul);
int central_event_callback(struct lws *wsi, enum lws_callback_reasons reason, void *user, void *in, size_t len);

#endif