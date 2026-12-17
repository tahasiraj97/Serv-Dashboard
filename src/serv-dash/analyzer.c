#include "00_dashboard.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
      char id[9];
      int cpu;
      int ram;
      int space;
      int storage;
      int agent;
      bool found = false;
      if(sscanf(current->message, "DeviceInfo|%255[^|]|%d|%d|%d|%d|%d|%8s", name, &cpu, &ram, &space, &storage, &agent, id) == 7){
        SDL_LockMutex(screenMutex);
        if(getDevice(id)){
            editDevice(name, cpu, ram, space, storage, agent, id);
            found = true;
        }
        else{
            addDevice(name, cpu, ram, space, storage, agent, id);
        }
        if(!found){
          addDeviceFile(id, name, 0);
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
    else if (current->type == 3){
      char device[256];
      char id[9];
      in_addr_t ip = 0;
      bool found = false;
      sscanf(current->message, "Discover|%8[^|]|%*[^|]|%255s", id, device);
      inet_pton(AF_INET, strtok(current->message + 18, "|"), &ip);
      sendDashboardIP(ip);

      SDL_LockMutex(screenMutex);
          for(int i = 0; i < deviceCount; i++){
              if(devices[i].id != NULL && strcmp(devices[i].id, id) == 0){
                  found = true;
                  break;
              }
          }
          if(!found){
              enrollDevice(device, ip, id);
          }
      if(!found){
        addDeviceFile(id, device, ip);
      }
      SDL_UnlockMutex(screenMutex);
    }
    free(current->message);
    free(current);
  }
  return 0;
}
