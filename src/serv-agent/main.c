#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netdb.h>
#include <sys/statvfs.h>
#include <stdlib.h>

void *deviceInfo(void *data){
    FILE *file;
    struct addrinfo *dashboard;
    struct statvfs disk;
    struct addrinfo hints = {0};
    char message[256], hostname[256], name[64];
    char *dashboardIP = data;
    unsigned long long user, nice, system, idle, iowait, irq, softirq, steal, currentIdle, currentTotal, storage, space;
    unsigned long long previousIdle = 0, previousTotal = 0;
    unsigned long value, total, available;
    int cpu, ram;
    int agent;
    int socketFD = socket(AF_INET, SOCK_DGRAM, 0);

    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_DGRAM;
    getaddrinfo(dashboardIP, "5500", &hints, &dashboard);
    gethostname(hostname, sizeof(hostname));

    while(true){
        file = fopen("/proc/stat", "r");
        fscanf(file, "cpu %llu %llu %llu %llu %llu %llu %llu %llu", &user, &nice, &system, &idle, &iowait, &irq, &softirq, &steal);
        fclose(file);
        currentIdle = idle + iowait;
        currentTotal = user + nice + system + idle + iowait + irq + softirq + steal;
        cpu = 0;
        if(previousTotal != 0){
            cpu = 100 * ((currentTotal - previousTotal) - (currentIdle - previousIdle)) / (currentTotal - previousTotal);
        }
        previousIdle = currentIdle;
        previousTotal = currentTotal;

        file = fopen("/proc/meminfo", "r");
        total = 0;
        available = 0;
        while(fscanf(file, "%63s %lu kB\n", name, &value) == 2){
            if(strcmp(name, "MemTotal:") == 0){
                total = value;
            }
            else if(strcmp(name, "MemAvailable:") == 0){
                available = value;
            }
        }
        fclose(file);
        agent = 0;
        ram = ((total - available) * 100) / total;
        statvfs("/", &disk);
        storage = ((unsigned long long)disk.f_blocks * disk.f_frsize) / 1073741824;
        space = ((unsigned long long)(disk.f_blocks - disk.f_bfree) * disk.f_frsize) / 1073741824;
        snprintf(message, sizeof(message), "DeviceInfo|%s|%d|%d|%llu|%llu|%d", hostname, cpu, ram, space, storage, agent);
        sendto(socketFD, message, strlen(message), 0, dashboard->ai_addr, dashboard->ai_addrlen);
        sleep(1);
    }
    freeaddrinfo(dashboard);
    close(socketFD);

    return NULL;
}

int main(void){
    char dashboardIP[] = "dashboard";
    deviceInfo(dashboardIP);
    return 0;
}