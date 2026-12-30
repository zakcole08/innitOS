#include <stdio.h>
#include <ifaddrs.h>
#include <net/if.h>
#include "../../utils/utils.h"

int cmd_ip(int argc, char **argv) {
	struct ifaddrs *interfaces;

	if (getifaddrs(&interfaces) == -1) {
		perror("getifaddrs");
		return 1;
	}

	for (struct ifaddrs *i = interfaces; i; i = i->ifa_next) {
		if (i->ifa_name) {
			print_pur("%s\n", i->ifa_name);
		}
	}

	freeifaddrs(interfaces);
	return 0;
}
