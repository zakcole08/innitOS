#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <netinet/ip.h>
#include <netinet/ip_icmp.h>
#include "../command.h"

unsigned short checksum(void *data, int len) {
	unsigned int sum = 0;
	unsigned short *ptr = data;

	while (len > 1) {
		sum += *ptr++;
		len -= 2;
	}

	if (len)
		sum += *(unsigned char *)ptr;

	while (sum >> 16)
		sum = (sum & 0xffff) + (sum >> 16);

	return ~sum;
}

int cmd_ping(int argc, char **argv) {
	if (argc < 2) {
		printf("Usage: ping <ip>\n");
		return 1;
	}

	int fd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);

	if (fd < 0) {
		perror("socket");
		return 1;
	}

	struct sockaddr_in target = {0};
	target.sin_family = AF_INET;

	if (inet_pton(AF_INET, argv[1], &target.sin_addr) != 1) {
		printf("Invalid IP address\n");
		close(fd);
		return 1;
	}

	struct icmphdr packet = {0};
	packet.type = ICMP_ECHO;
	packet.code = 0;
	packet.un.echo.id = htons(getpid() & 0xffff);
	packet.un.echo.sequence = htons(1);
	packet.checksum = checksum(&packet, sizeof(packet));

	struct timeval timeout = {.tv_sec = 2};

	if (setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO,
				&timeout, sizeof(timeout)) < 0) {
		perror("setsockopt");
		close(fd);
		return 1;
	}

	struct timespec start, end;
	clock_gettime(CLOCK_MONOTONIC, &start);

	if (sendto(fd, &packet, sizeof(packet), 0,
				(struct sockaddr *)&target, sizeof(target)) < 0) {
		perror("sendto");
		close(fd);
		return 1;
	}

	unsigned char buffer[1500];

	while (1) {
		ssize_t bytes = recv(fd, buffer, sizeof(buffer), 0);

		if (bytes < 0) {
			perror("recv");
			close(fd);
			return 1;
		}

		clock_gettime(CLOCK_MONOTONIC, &end);

		if (bytes < (ssize_t)sizeof(struct iphdr))
			continue;

		struct iphdr *ip = (struct iphdr *)buffer;
		int header_size = ip->ihl * 4;

		if (header_size < 20 ||
				bytes < header_size + (int)sizeof(struct icmphdr))
			continue;

		struct icmphdr *reply =
			(struct icmphdr *)(buffer + header_size);

		if (reply->type != ICMP_ECHOREPLY ||
				reply->un.echo.id != packet.un.echo.id ||
				reply->un.echo.sequence != packet.un.echo.sequence)
			continue;

		double ms = (end.tv_sec - start.tv_sec) * 1000.0 +
			(end.tv_nsec - start.tv_nsec) / 1000000.0;

		printf("Reply from %s: time=%.2f ms\n", argv[1], ms);
		break;
	}

	close(fd);
	return 0;
}
