#include "00_dashboard.h"
#include <SDL3/SDL.h>
#include <stdlib.h>
#include <string.h>

in_addr_t dashboardIP = 0;
SDL_Semaphore *startup;


int timeTick(void *data){
    while(true){
        SDL_LockMutex(screenMutex);
        updateTTL();
        tickCount();
        SDL_UnlockMutex(screenMutex);
        SDL_Delay(1000);
    }
    return 0;
}
int main(void){
    init();
    startup = SDL_CreateSemaphore(0);
    SDL_Thread *collectorThread = SDL_CreateThread(collector, "Collector Thread", NULL);
    SDL_WaitSemaphore(startup);
    SDL_Thread *collector1Thread = SDL_CreateThread(collector1, "Collector1 Thread", NULL);
    SDL_WaitSemaphore(startup);
    SDL_DestroySemaphore(startup);
    SDL_Thread *analyzerThread = SDL_CreateThread(analyzer, "Analyzer Thread", NULL);
    SDL_Thread *timeThread = SDL_CreateThread(timeTick, "Time Thread", NULL);

    while(true){
        char *message = NULL;
        char time[16];
        int severity;
        SDL_Event event;
        while(SDL_PollEvent(&event)){
            if(event.type == SDL_EVENT_QUIT){
                return 0;
            }
        }
        SDL_LockMutex(screenMutex);
        if(logHead != NULL){
            message = logHead->message;
            strcpy(time, logHead->time);
            severity = logHead->severity;
            logQueue *temp = logHead;
            logHead = logHead->next;
            free(temp);
            if(logHead == NULL){
                logTail = NULL;
            }
        }
        Devices *deviceCopy = malloc(deviceCount * sizeof(*deviceCopy));
        Counter counterCopy;
        for(int i = 0; i < deviceCount; i++){
            deviceCopy[i] = devices[i];
            deviceCopy[i].name = devices[i].name != NULL ? strdup(devices[i].name) : NULL;
        }
        counterCopy = counter;
        SDL_UnlockMutex(screenMutex);
        if(message != NULL){
            int emptylog;
            for(int i = 0; i < logCount; i++){
                if(logs[i].message[0] == '\0' || i == logCount - 1){
                    emptylog = i;
                    break;
                }
            }
            for(int i = emptylog; i > 0; i--){
                strcpy(logs[i].message, logs[i - 1].message);
                strcpy(logs[i].time, logs[i - 1].time);
                logs[i].severity = logs[i - 1].severity;
            }
            if(strlen(message) > logSize - 16){
                message[logSize - 16] = '\0';
            }
            strcpy(logs[0].message, message);
            strcpy(logs[0].time, time);
            logs[0].severity = severity;
            free(message);
        }
        tick(deviceCopy, logs, counterCopy);
        for(int i = 0; i < deviceCount; i++){
                free(deviceCopy[i].name);
        }
        free(deviceCopy);
        SDL_Delay(33);
    }
    return 0;
}