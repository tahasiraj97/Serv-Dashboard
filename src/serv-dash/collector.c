#include "00_dashboard.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

struct sockaddr_in address = {
  .sin_family = AF_INET,
  .sin_addr.s_addr = INADDR_ANY
};

char message[65508];

int collector(void *data){
  int socketFD = socket(AF_INET, SOCK_DGRAM, 0);
  address.sin_port = htons(5500);
  address.sin_addr.s_addr = INADDR_ANY;
  bind(socketFD, (struct sockaddr *)&address, sizeof(address));
  SDL_SignalSemaphore(startup);

  while(true){
      int size = recv(socketFD, message, sizeof(message) - 1, 0);
      message[size] = '\0';
      if(strncmp(message, "DeviceInfo|", 11) == 0){
        SDL_LockMutex(messageMutex);
          if(messageHead == NULL){
            messageQueue *newMessage = malloc(sizeof(messageQueue));
            newMessage->message = strdup(message);
            newMessage->type = 1;
            newMessage->next = NULL;
            messageHead = newMessage;
            messageTail = newMessage;
          }
          else{
            messageQueue *newMessage = malloc(sizeof(messageQueue));
            newMessage->message = strdup(message);
            newMessage->type = 1;
            newMessage->next = NULL;
            messageTail->next = newMessage;
            messageTail = newMessage;
          }
        SDL_UnlockMutex(messageMutex);
      }
      else if(strncmp(message, "Discover|", 9) == 0){
          SDL_LockMutex(messageMutex);
              if(messageHead == NULL){
                  messageQueue *newMessage = malloc(sizeof(messageQueue));
                  newMessage->message = strdup(message);
                  newMessage->type = 3;
                  newMessage->next = NULL;
                  messageHead = newMessage;
                  messageTail = newMessage;
              }
              else{
                  messageQueue *newMessage = malloc(sizeof(messageQueue));
                  newMessage->message = strdup(message);
                  newMessage->type = 3;
                  newMessage->next = NULL;
                  messageTail->next = newMessage;
                  messageTail = newMessage;
              }
          SDL_UnlockMutex(messageMutex);
      }
      SDL_SignalCondition(messageCondition);
  }

  return 0;
}

void getLocalIP(){
  int socketFD = socket(AF_INET, SOCK_DGRAM, 0);
  address.sin_port = htons(5500);
  address.sin_addr.s_addr = INADDR_BROADCAST;
  setsockopt(socketFD, SOL_SOCKET, SO_BROADCAST, &(int){1}, sizeof(int));
  connect(socketFD, (struct sockaddr *)&address, sizeof(address));
  getsockname(socketFD, (struct sockaddr *)&address, &(socklen_t){sizeof(address)});
  dashboardIP = address.sin_addr.s_addr;
  address.sin_addr.s_addr = INADDR_ANY;
  close(socketFD);
}

void sendDashboardIP(in_addr_t ip){
  int socketFD = socket(AF_INET, SOCK_DGRAM, 0);
  char response[64];
  address.sin_port = htons(5510);
  address.sin_addr.s_addr = ip;
  snprintf(response, sizeof(response), "Configure|%s", inet_ntoa((struct in_addr){dashboardIP}));
  sendto(socketFD, response, strlen(response), 0, (struct sockaddr *)&address, sizeof(address));
  close(socketFD);
}

int collector1(void *data){
  int socketFD = socket(AF_INET, SOCK_DGRAM, 0);
  address.sin_port = htons(5501);
  address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  bind(socketFD, (struct sockaddr *)&address, sizeof(address));
  SDL_SignalSemaphore(startup);
  char payload[65508];

  while(true){
    ssize_t size = recv(socketFD, payload, sizeof(payload) - 1, 0);
    payload[size] = '\0';
    if(strstr(payload, "ossec:") != NULL){
      SDL_LockMutex(messageMutex);
      if(messageHead == NULL){
          messageQueue *newMessage = malloc(sizeof(messageQueue));
          newMessage->message = strdup(payload);
          newMessage->type = 2;
          newMessage->next = NULL;
          messageHead = newMessage;
          messageTail = newMessage;
      }
      else{
          messageQueue *newMessage = malloc(sizeof(messageQueue));
          newMessage->message = strdup(payload);
          newMessage->type = 2;
          newMessage->next = NULL;
          messageTail->next = newMessage;
          messageTail = newMessage;
      }
      SDL_UnlockMutex(messageMutex);
    }
    SDL_SignalCondition(messageCondition);
  }
  return 0;
}
