#ifndef PAYLOAD_H
#define PAYLOAD_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define PAYLOAD_ID_LEN          64
#define PAYLOAD_USER_LEN        64
#define PAYLOAD_IP_LEN          64   /* รองรับทั้ง IPv4 และ IPv6 string */
#define PAYLOAD_MAC_LEN         24   /* "XX:XX:XX:XX:XX:XX" + null terminator */
#define PAYLOAD_PROC_NAME_LEN   128
#define PAYLOAD_ACTIVE_PROC_LEN 128
#define PAYLOAD_ACTIVE_WIN_LEN  256
#define PAYLOAD_MAX_TOP_PROCS   5

typedef struct {
    char     ip[PAYLOAD_IP_LEN];
    char     mac[PAYLOAD_MAC_LEN];
    double   rx_kbps;
    double   tx_kbps;
} NetTelemetry;

typedef struct {
    double   usage_pct;
    double   temp_c;
    uint32_t cores;
} CpuTelemetry;

typedef struct {
    uint32_t used_mb;
    uint32_t total_mb;
} RamTelemetry;

typedef struct {
    double   usage_pct;
    uint32_t used_gb;
    uint32_t total_gb;
} DiskTelemetry;

typedef struct {
    char     name[PAYLOAD_PROC_NAME_LEN];
    double   cpu_pct;
    uint32_t ram_mb;
} ProcessTelemetry;

typedef struct {
    char             active_window[PAYLOAD_ACTIVE_WIN_LEN];
    char             active_process[PAYLOAD_ACTIVE_PROC_LEN];
    ProcessTelemetry top_processes[PAYLOAD_MAX_TOP_PROCS];
    size_t           top_process_count;
} AppsTelemetry;

typedef struct {
    int64_t  last_clicked_ts;
    int64_t  last_typed_ts;
} InputStateTelemetry;

typedef struct {
    uint64_t            uptime_sec;
    uint32_t            idle_sec;
    char                user[PAYLOAD_USER_LEN];
    NetTelemetry        net;
    CpuTelemetry        cpu;
    RamTelemetry        ram;
    DiskTelemetry       disk;
    AppsTelemetry       apps;
    InputStateTelemetry state;
} SystemTelemetryData;

typedef struct {
    char                asset_id[PAYLOAD_ID_LEN];
    char                mainboard_id[PAYLOAD_ID_LEN];
    int64_t             ts;
    SystemTelemetryData data;
    bool                has_data;
} TelemetryPayload;

#endif /* PAYLOAD_H */