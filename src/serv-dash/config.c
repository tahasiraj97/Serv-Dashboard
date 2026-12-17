#include "00_dashboard.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char metadataPath[] = "/usr/lib/serv-dashboard/data/metadata.conf";
static const char devicesPath[] = "/usr/lib/serv-dashboard/data/devices";
static const char logsPath[] = "/usr/lib/serv-dashboard/logs/logs";

in_addr_t getIP(){
    in_addr_t ip = 0;
    FILE *file = fopen(metadataPath, "r");
    char line[256];
    while(fgets(line, sizeof(line), file)){
        if(strncmp(line, "IP=", 3) == 0){
            if(strncmp(line, "IP=\"\"", 5) != 0){
                inet_pton(AF_INET, strtok(line + 4, "\""), &ip);
                break;
            }
            break;
        }
    }
    fclose(file);
    return ip;
}

void setIP(in_addr_t ip){
    char line[256];
    char metadata[4096] = "";
    char hostIP[INET_ADDRSTRLEN];

    FILE *file = fopen(metadataPath, "r");
    while(fgets(line, sizeof(line), file)){
        if(strncmp(line, "IP=", 3) == 0){
            inet_ntop(AF_INET, &ip, hostIP, sizeof(hostIP));
            snprintf(line, sizeof(line), "IP=\"%s\"\n", hostIP);
        }
        strcat(metadata, line);
    }
    fclose(file);

    file = fopen(metadataPath, "w");
    fputs(metadata, file);
    fclose(file);
}

void addDeviceFile(char *id, char *hostname, in_addr_t ip){
    FILE *file = fopen(devicesPath, "a");
    fprintf(file, "%s|%s|%s\n", id, hostname, inet_ntoa((struct in_addr){ip}));
    fclose(file);
}

void editDeviceFile(char *id, char *hostname, in_addr_t ip){
    char line[256];
    char content[65536] = "";
    FILE *file = fopen(devicesPath, "r");
    while(fgets(line, sizeof(line), file)){
        if(strncmp(line, id, 8) == 0 && line[8] == '|'){
            snprintf(line, sizeof(line), "%s|%s|%s\n", id, hostname, inet_ntoa((struct in_addr){ip}));
        }
        strcat(content, line);
    }
    fclose(file);
    file = fopen(devicesPath, "w");
    fputs(content, file);
    fclose(file);
}

void removeDeviceFile(char *id){
    char line[256];
    char content[65536] = "";
    FILE *file = fopen(devicesPath, "r");
    while(fgets(line, sizeof(line), file)){
        if(strncmp(line, id, 8) == 0 && line[8] == '|'){
            continue;
        }
        strcat(content, line);
    }
    fclose(file);
    file = fopen(devicesPath, "w");
    fputs(content, file);
    fclose(file);
}

void addlog(const char *log){
    FILE *file = fopen(logsPath, "a");
    fprintf(file, "%s\n", log);
    fclose(file);
}

void loadDevices(){
    char line[256];
    char id[9], name[256], ip[INET_ADDRSTRLEN];
    int i = 0;

    FILE *file = fopen(devicesPath, "r");
    while(i < deviceCount && fgets(line, sizeof(line), file)){
        if(sscanf(line, "%8[^|]|%255[^|]|%15s", id, name, ip) == 3){
            devices[i].id = strdup(id);
            devices[i].name = strdup(name);
            inet_pton(AF_INET, ip, &devices[i].ip);
            i++;
        }
    }
    fclose(file);
}