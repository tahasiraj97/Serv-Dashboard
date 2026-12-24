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
        SDL_Event event;
        while(SDL_PollEvent(&event)){
            if(event.type == SDL_EVENT_QUIT){
                return 0;
            }
        }
        SDL_LockMutex(screenMutex);
        Devices *deviceCopy = malloc(deviceCount * sizeof(*deviceCopy));
        Logs *logCopy = malloc(logCount * sizeof(*logCopy));
        Counter counterCopy;
        for(int i = 0; i < deviceCount; i++){
            deviceCopy[i] = devices[i];
            deviceCopy[i].name = devices[i].name != NULL ? strdup(devices[i].name) : NULL;
        }

        for(int i = 0; i < logCount; i++){
            logCopy[i] = logs[i];
            logCopy[i].message = strdup(logs[i].message);
        }
        counterCopy = counter;
        SDL_UnlockMutex(screenMutex);
        tick(deviceCopy, logCopy, counterCopy);
        for(int i = 0; i < deviceCount; i++){
             free(deviceCopy[i].name);
        }

        for(int i = 0; i < logCount; i++){
            free(logCopy[i].message);
        }
        free(deviceCopy);
        free(logCopy);
        SDL_Delay(33);
    }
    return 0;
}