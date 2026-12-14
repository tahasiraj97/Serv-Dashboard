#include "00_dashboard.h"
#include <stdio.h>
#include <stdlib.h>

int analyzer(void *data){
  while(true){
    SDL_LockMutex(messageMutex);
    while(messageHead == NULL){
        SDL_WaitCondition(messageCondition, messageMutex);
    }
    messageQueue *current = messageHead;
    messageHead = messageHead->next;
    if(messageHead == NULL){
        messageTail = NULL;
    }
    SDL_UnlockMutex(messageMutex);
    if(current->type == 1){
      char name[256];
      int cpu;
      int ram;
      int space;
      int storage;
      int time;
      int agent;
      if(sscanf(current->message, "DeviceInfo|%255[^|]|%d|%d|%d|%d|%d|%d", name, &cpu, &ram, &space, &storage, &agent) == 6){
        SDL_LockMutex(screenMutex);
        if(getDevice(name)){
            editDevice(name, cpu, ram, space, storage, agent);
        }
        else{
            addDevice(name, cpu, ram, space, storage, agent);
        }
        SDL_UnlockMutex(screenMutex);
      }
    }
    else if(current->type == 2){
      char *time = strrchr(current->message, '|');
      *time = '\0';
      time++;
      SDL_LockMutex(screenMutex);
      addLog(current->message + 4, time, 0);
      addCount();
      SDL_UnlockMutex(screenMutex);
    }
    free(current->message);
    free(current);
  }
  return 0;
}
