CC = gcc
CFLAGS = -Wall -O2 -static -I src/mishell/commands

DISK_IMG = innitOS.img
DISK_SIZE = 512
MOUNT_DIR = ./mnt_disk

ROOTFS = rootfs
CONFIG = config/rootfs

GCC_URL = https://musl.cc/x86_64-linux-musl-native.tgz
	GCC_STAMP = $(ROOTFS)/usr/bin/gcc

CURL_URL = https://github.com/elohmeier/static-binaries/releases/download/v2026.06.01/curl-8.20.0-x86_64-unknown-linux-musl
	CURL_SHA256 = 871142ee46bc0d36d768fc4679175dd8f6960f42fbbbcacf55cc997be2d9990c
	CURL_BIN = $(ROOTFS)/usr/bin/curl

CA_CERT = $(ROOTFS)/etc/ssl/certs/ca-certificates.crt

all: $(DISK_IMG)

filesystem:
	@echo "Creating root filesystem..."
	mkdir -p $(ROOTFS)/bin $(ROOTFS)/sbin
	mkdir -p $(ROOTFS)/usr/bin
	mkdir -p $(ROOTFS)/tmp $(ROOTFS)/dev
	mkdir -p $(ROOTFS)/proc $(ROOTFS)/sys
	mkdir -p $(ROOTFS)/etc/ssl/certs
	cp -a $(CONFIG)/. $(ROOTFS)/

binaries: filesystem
	@echo "Compiling innitOS..."
	$(CC) $(CFLAGS) src/innit.c src/utils/*.c -o $(ROOTFS)/sbin/init
	$(CC) $(CFLAGS) src/mishell/mishell.c src/utils/*.c src/mishell/commands/*.c src/mishell/commands/*/*.c -o $(ROOTFS)/bin/mishell

$(GCC_STAMP): filesystem
	@echo "Bundling GCC toolchain..."
	curl -fL $(GCC_URL) -o gcc_toolchain.tgz
	mkdir -p tmp_gcc
	tar -xzf gcc_toolchain.tgz -C tmp_gcc --strip-components=1
	cp -a tmp_gcc/. $(ROOTFS)/usr/
	rm -rf tmp_gcc gcc_toolchain.tgz
	@test -f $(GCC_STAMP)

$(CURL_BIN): filesystem
	@echo "Downloading static curl..."
	curl -fL $(CURL_URL) -o curl_download
	echo "$(CURL_SHA256)  curl_download" | sha256sum -c -
	cp curl_download $(CURL_BIN)
	chmod 755 $(CURL_BIN)
	rm curl_download

certificates: filesystem
	@echo "Installing CA certificates..."
	@if [ -f /etc/ssl/ca-bundle.pem ]; then \
		cp -L /etc/ssl/ca-bundle.pem $(CA_CERT); \
		elif [ -f /etc/ssl/certs/ca-certificates.crt ]; then \
		cp -L /etc/ssl/certs/ca-certificates.crt $(CA_CERT); \
		else \
		echo "ERROR: No CA certificate bundle found"; \
		exit 1; \
		fi

$(DISK_IMG): binaries $(GCC_STAMP) $(CURL_BIN) certificates
	@echo "Baking disk image..."
	dd if=/dev/zero of=$(DISK_IMG) bs=1M count=$(DISK_SIZE)
	mkfs.ext4 -F $(DISK_IMG)

	mkdir -p $(MOUNT_DIR)
	sudo mount -o loop $(DISK_IMG) $(MOUNT_DIR)
	sudo cp -a $(ROOTFS)/. $(MOUNT_DIR)/

	sudo mknod -m 600 $(MOUNT_DIR)/dev/console c 5 1
	sudo mknod -m 666 $(MOUNT_DIR)/dev/null c 1 3
	sudo mknod -m 666 $(MOUNT_DIR)/dev/ttyS0 c 4 64

	sudo umount $(MOUNT_DIR)
	rmdir $(MOUNT_DIR)

	@echo "innitOS build complete!"

clean:
	rm -rf $(ROOTFS) $(DISK_IMG) tmp_gcc gcc_toolchain.tgz curl_download

.PHONY: all filesystem binaries certificates clean
