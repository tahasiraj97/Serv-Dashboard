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
      char time[16] = {0};
      char host[256];
      char *message = strstr(current->message, "ossec: ") + 7;
      sscanf(current->message, "<%*u>%15c %255s", time, host);
      char *rule = strstr(message, "\"rule\":");
      if(rule != NULL){
        rule += 7;
        char *level = strstr(rule, "\"level\":");
        char *description = strstr(rule, "\"description\":");
        if(level != NULL && description != NULL){
          int alertLevel = atoi(level + 8);
          int severity = 0;
          char *text = description + 15;
          char *end = text;
          while(*end && *end != '"'){
              if(*end == '\\' && end[1]) end++;
              end++;
          }
          *end = '\0';
          char log[strlen(host) + strlen(text) + 4];
          if(alertLevel >= 10){
              severity = 1;
          }
          else if(alertLevel >= 4){
              severity = 2;
          }
          else if(alertLevel == 3){
              severity = 3;
          }
          snprintf(log, sizeof(log), "%s | %s", host, text);
          SDL_LockMutex(screenMutex);
          addLog(log, time, severity);
          addCount();
          SDL_UnlockMutex(screenMutex);
          char logEntry[strlen(time) + strlen(host) + strlen(text) + 7];
          snprintf(logEntry, sizeof(logEntry), "%s - %s - %s", time, host, text);
          addlog(logEntry);
        }
      }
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
