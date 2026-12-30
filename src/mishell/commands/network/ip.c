#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include "../../global.h"

int interface_set(const char *name, const char *ip) {
	int fd = socket(AF_INET, SOCK_DGRAM, 0);

	if (fd < 0) {
		perror("socket");
		return 1;
	}

	struct ifreq ifr = {0};
	struct sockaddr_in addr = {0};

	strncpy(ifr.ifr_name, name, IFNAMSIZ - 1);

	addr.sin_family = AF_INET;

	if (inet_pton(AF_INET, ip, &addr.sin_addr) != 1) {
		printf("Invalid IP address\n");
		close(fd);
		return 1;
	}

	memcpy(&ifr.ifr_addr, &addr, sizeof(addr));

	if (ioctl(fd, SIOCSIFADDR, &ifr) < 0) {
		perror("SIOCSIFADDR");
		close(fd);
		return 1;
	}

	close(fd);
	return 0;
}

int interface_up(const char *name) {
	int fd = socket(AF_INET, SOCK_DGRAM, 0);

	if (fd < 0) {
		perror("socket");
		return 1;
	}

	struct ifreq ifr = {0};

	strncpy(ifr.ifr_name, name, IFNAMSIZ - 1);

	if (ioctl(fd, SIOCGIFFLAGS, &ifr) < 0) {
		perror("SIOCGIFFLAGS");
		close(fd);
		return 1;
	}

	ifr.ifr_flags |= IFF_UP;

	if (ioctl(fd, SIOCSIFFLAGS, &ifr) < 0) {
		perror("SIOCSIFFLAGS");
		close(fd);
		return 1;
	}

	close(fd);
	return 0;
}


int cmd_ip(int argc, char **argv) {
	if (argc == 3 && strcmp(argv[1], "up") == 0)
		return interface_up(argv[2]);
	if (argc == 4 && strcmp(argv[1], "set") == 0) {
		return interface_set(argv[2], argv[3]);
	}

	struct ifaddrs *interfaces;

	if (getifaddrs(&interfaces) == -1) {
		perror("getifaddrs");
		return 1;
	}

	for (struct ifaddrs *i = interfaces; i; i = i->ifa_next) {
		if (!i->ifa_addr || i->ifa_addr->sa_family != AF_PACKET)
			continue;

		printf("Interface: " PUR "%s\n" RST, i->ifa_name);
		printf("Status: %s\n", (i->ifa_flags & IFF_UP) ? "UP" : "DOWN");

		for (struct ifaddrs *a = interfaces; a; a = a->ifa_next) {
			if (!a->ifa_addr || a->ifa_addr->sa_family != AF_INET)
				continue;

			if (strcmp(i->ifa_name, a->ifa_name) != 0)
				continue;

			struct sockaddr_in *addr = (struct sockaddr_in *)a->ifa_addr;
			struct sockaddr_in *mask = (struct sockaddr_in *)a->ifa_netmask;

			char ip[INET_ADDRSTRLEN];
			char netmask[INET_ADDRSTRLEN];

			inet_ntop(AF_INET, &addr->sin_addr, ip, sizeof(ip));
			inet_ntop(AF_INET, &mask->sin_addr, netmask, sizeof(netmask));

			printf("IP address: %s\n", ip);
			printf("Netmask: %s\n", netmask);
		}

		printf("---\n");
	}

	freeifaddrs(interfaces);
	return 0;
}
