#ifndef PAYLOAD_H
#define PAYLOAD_H

#include <stdint.h>
#include <stddef.h>

#define MAX_STR_LEN      128
#define MAX_WINDOW_LEN   256
#define MAX_TOP_PROCS    10

typedef struct {
    char ip[46];               
    char mac[18];           
    double rx_kbps;
    double tx_kbps;
} NetInfo;

typedef struct {
    double usage_pct;
    double temp_c;
    uint32_t cores;
} CpuInfo;

typedef struct {
    uint32_t used_mb;
    uint32_t total_mb;
} RamInfo;

typedef struct {
    double usage_pct;
    uint32_t used_gb;
    uint32_t total_gb;
} DiskInfo;

typedef struct {
    char name[MAX_STR_LEN];
    double cpu_pct;
    uint32_t ram_mb;
} ProcessInfo;

typedef struct {
    char active_window[MAX_WINDOW_LEN];
    char active_process[MAX_STR_LEN];
    ProcessInfo top_processes[MAX_TOP_PROCS];
    size_t top_processes_count; 
} AppsInfo;

typedef struct {
    uint64_t last_clicked_ts;
    uint64_t last_typed_ts;
} StateInfo;

typedef struct {
    uint64_t uptime_sec;
    uint32_t idle_sec;
    char user[MAX_STR_LEN];
    NetInfo net;
    CpuInfo cpu;
    RamInfo ram;
    DiskInfo disk;
    AppsInfo apps;
    StateInfo state;
} SystemData;

typedef struct {
    char asset_id[64];
    char mainboard_id[64];
    uint64_t ts;
    SystemData data;
} TelemetryPayload;

#endif
