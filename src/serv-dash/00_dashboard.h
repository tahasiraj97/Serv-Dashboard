#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdbool.h>
#include <arpa/inet.h>

typedef struct {
    SDL_FRect rect;
    char *message;
    char time[16];
    int severity;
} Logs;

typedef struct {
    SDL_FRect top;
    SDL_FRect bottom;
    in_addr_t ip;
    char *name;
    char *id;
    int cpu;
    int ram;
    int space;
    int storage;
    int time;
    bool status;
    int ttl;
    int agent;
} Devices;

typedef struct {
    SDL_FRect rect;
    int hourly;
    int htime;
    int daily[24];
    int dtime;
    int weekly[7];
} Counter;

typedef struct logQueue {
    char *message;
    char time[16];
    int severity;
    struct logQueue *next;
} logQueue;

typedef struct messageQueue {
    int type;
    char *message;
    struct messageQueue *next;
} messageQueue;

extern messageQueue *messageHead;
extern messageQueue *messageTail;
extern logQueue *logHead;
extern logQueue *logTail;

extern SDL_Mutex *messageMutex;
extern SDL_Mutex *screenMutex;
extern SDL_Condition *messageCondition;
extern SDL_Semaphore *startup;

extern SDL_Window *window;
extern SDL_Renderer *renderer;
extern TTF_Font *font1;
extern TTF_Font *font2;
extern TTF_Font *font3;
extern TTF_Font *font4;
extern TTF_Font *font5;
extern TTF_TextEngine *textEngine;

extern Logs *logs;
extern Logs *pendingLogs;
extern Devices *devices;
extern Counter counter;

extern int deviceCount;
extern int logCount;
extern int deviceSize;
extern int countSize;
extern int logSize;
extern in_addr_t dashboardIP;

void init(void);

int collector(void *data);
int collector1(void *data);
void getLocalIP(void);
void sendDashboardIP(in_addr_t ip);

int analyzer(void *data);

void addCount(void);
void tickCount(void);
void updateTTL(void);
void enrollDevice(char *name, in_addr_t ip, char *id);
void addDevice(char *name, int cpu, int ram, int space, int storage, int agentStatus, char *id);
void editDevice(char *name, int cpu, int ram, int space, int storage, int agentStatus, char *id);
bool getDevice(char *id);
void addLog(char *message, const char *time, int severity);

in_addr_t getIP(void);
void setIP(in_addr_t ip);
void addDeviceFile(char *id, char *hostname, in_addr_t ip);
void editDeviceFile(char *id, char *hostname, in_addr_t ip);
void removeDeviceFile(char *id);
void addlog(const char *log);
void loadDevices(void);

void createCircle(float dotX, float dotY, SDL_FColor dotColor);
void drawLogs(Logs *logs);
void drawDevices(Devices *devices);
void drawCount(Counter counter);
void tick(Devices *devices, Logs *logs, Counter counter);

int timeTick(void *data);

#endif