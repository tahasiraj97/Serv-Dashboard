#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netdb.h>
#include <sys/statvfs.h>
#include <stdlib.h>
#include <sys/random.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/time.h>

struct {
    int fd;
    struct sockaddr_in address;
    struct sockaddr_in local;
} udp;

int generateID(char id[9]){
    const char characters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    unsigned char value;
    for(int i = 0; i < 8;){
        if(getrandom(&value, 1, 0) != 1){
            if(errno == EINTR){
                continue;
            }
            return -1;
        }
        if(value < 248){
            id[i++] = characters[value % 62];
        }
    }
    id[8] = '\0';
    return 0;
}

in_addr_t discover(char *id){
    in_addr_t ip = 0;
    char message[512];
    char hostname[256];
    char response[256];
    bool init = false;
    int i = 0;
    while(i < 10){
        if(init == false){
            setsockopt(udp.fd, SOL_SOCKET, SO_BROADCAST, &(int){1}, sizeof(int));
            connect(udp.fd, (struct sockaddr *)&udp.address, sizeof(udp.address));
            getsockname(udp.fd, (struct sockaddr *)&udp.local, &(socklen_t){sizeof(udp.local)});
            connect(udp.fd, (struct sockaddr *)&(struct sockaddr){.sa_family = AF_UNSPEC}, sizeof(struct sockaddr));
            gethostname(hostname, sizeof(hostname));
            snprintf(message, sizeof(message), "Discover|%s|%s|%s", id, inet_ntoa(udp.local.sin_addr), hostname);
            setsockopt(udp.fd, SOL_SOCKET, SO_RCVTIMEO, &(struct timeval){.tv_sec = 10}, sizeof(struct timeval));
            init = true;
        }
        sendto(udp.fd, message, strlen(message), 0, (struct sockaddr *)&udp.address, sizeof(udp.address));
        int bytes = recvfrom(udp.fd, response, sizeof(response) - 1, 0, NULL, NULL);
        if (bytes == -1){
            i++;
        }
        else{
            response[bytes] = '\0';
            if(strncmp(response, "Configure|", 10) == 0){
                if(inet_pton(AF_INET, response + 10, &ip) == 1){
                    break;
                }
            }
            i++;
        }
    }
    return ip;
}

void *deviceInfo(char *dashboardIP, char *id){
    FILE *file;
    struct statvfs disk;
    char message[256], hostname[256], name[64];
    unsigned long long user, nice, systemTime, idle, iowait, irq, softirq, steal, currentIdle, currentTotal, storage, space;
    unsigned long long previousIdle = 0, previousTotal = 0;
    unsigned long value, total, available;
    int cpu, ram;
    int agent;

    inet_pton(AF_INET, dashboardIP, &udp.address.sin_addr);
    gethostname(hostname, sizeof(hostname));

    while(true){
        file = fopen("/proc/stat", "r");
        fscanf(file, "cpu %llu %llu %llu %llu %llu %llu %llu %llu", &user, &nice, &systemTime, &idle, &iowait, &irq, &softirq, &steal);
        fclose(file);
        currentIdle = idle + iowait;
        currentTotal = user + nice + systemTime + idle + iowait + irq + softirq + steal;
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
        agent = system("systemctl is-active --quiet wazuh-agent && grep -q \"^status='connected'\" /var/ossec/var/run/wazuh-agentd.state") == 0 ? 1 : 0;
        ram = ((total - available) * 100) / total;
        statvfs("/", &disk);
        storage = ((unsigned long long)disk.f_blocks * disk.f_frsize) / 1073741824;
        space = ((unsigned long long)(disk.f_blocks - disk.f_bfree) * disk.f_frsize) / 1073741824;
        snprintf(message, sizeof(message), "DeviceInfo|%s|%d|%d|%llu|%llu|%d|%s", hostname, cpu, ram, space, storage, agent, id);
        sendto(udp.fd, message, strlen(message), 0, (struct sockaddr *)&udp.address, sizeof(udp.address));
        sleep(1);
    }

    return NULL;
}

int main(void){
    char id[9];
    char line[256];
    char metadata[4096] = "";
    char dashboardIP[64] = "";
    bool modified = false;
    bool broadcast = false;
    in_addr_t ip = 0;

    udp.fd = socket(AF_INET, SOCK_DGRAM, 0);
    udp.local.sin_family = AF_INET;
    udp.local.sin_port = htons(5510);
    udp.local.sin_addr.s_addr = INADDR_ANY;
    bind(udp.fd, (struct sockaddr *)&udp.local, sizeof(udp.local));
    udp.address.sin_family = AF_INET;
    udp.address.sin_port = htons(5500);
    udp.address.sin_addr.s_addr = INADDR_BROADCAST;

    FILE *file = fopen("/usr/lib/serv-agent/metadata.conf", "r");
    while(fgets(line, sizeof(line), file)){
        if(strncmp(line, "ID=", 3) == 0){
            if(strncmp(line, "ID=\"\"", 5) == 0){
                generateID(id);
                snprintf(line, sizeof(line), "ID=\"%s\"\n", id);
                modified = true;
            }
            else{
                sscanf(line, "ID=\"%8[^\"]\"", id);
            }
        }
        else if(strncmp(line, "DASHBOARD_IP=", 13) == 0){
            if(strncmp(line, "DASHBOARD_IP=\"0.0.0.0\"", 22) == 0){
                broadcast = true;
            }
            else{
                sscanf(line, "DASHBOARD_IP=\"%63[^\"]\"", dashboardIP);
            }
        }
        strcat(metadata, line);
    }
    fclose(file);

    if(modified){
        file = fopen("/usr/lib/serv-agent/metadata.conf", "w");
        fputs(metadata, file);
        fclose(file);
    }

    if(broadcast){
        ip = discover(id);
        inet_ntop(AF_INET, &ip, dashboardIP, sizeof(dashboardIP));
        metadata[0] = '\0';
        file = fopen("/usr/lib/serv-agent/metadata.conf", "r");
        while(fgets(line, sizeof(line), file)){
            if(strncmp(line, "DASHBOARD_IP=", 13) == 0){
                snprintf(line, sizeof(line), "DASHBOARD_IP=\"%s\"\n", dashboardIP);
            }
            strcat(metadata, line);
        }
        fclose(file);
        file = fopen("/usr/lib/serv-agent/metadata.conf", "w");
        fputs(metadata, file);
        fclose(file);
    }

    if(strcmp(dashboardIP, "0.0.0.0") != 0){
        deviceInfo(dashboardIP, id);
    }
    else{
        printf("Dashboard discovery failed. Please configure the dashboard IP address manually using the following command:\n");
        printf("sudo serv-agent configure <IP_ADDRESS>\n");
    }

    close(udp.fd);
    return 0;
}