# Makefile for Boa 0.94.13 - Cross-compiled for ARM 32-bit (Zynq)
CC = /tmp/gcc-linaro-7.5.0-2019.12-x86_64_arm-linux-gnueabihf/bin/arm-linux-gnueabihf-gcc
CPP = /tmp/gcc-linaro-7.5.0-2019.12-x86_64_arm-linux-gnueabihf/bin/arm-linux-gnueabihf-gcc -E
STRIP = /tmp/gcc-linaro-7.5.0-2019.12-x86_64_arm-linux-gnueabihf/bin/arm-linux-gnueabihf-strip
AR = /tmp/gcc-linaro-7.5.0-2019.12-x86_64_arm-linux-gnueabihf/bin/arm-linux-gnueabihf-ar

CFLAGS = -O2 -I. -I../extras -Wall
LDFLAGS =

SOURCES = alias.c boa.c buffer.c cgi.c cgi_header.c config.c escape.c \
	get.c hash.c ip.c log.c mmap_cache.c pipe.c queue.c read.c \
	request.c response.c select.c signals.c util.c sublog.c timestamp.c

OBJS = lex.yy.o y.tab.o $(SOURCES:.c=.o)

all: boa

boa: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDFLAGS)
	$(STRIP) boa
	@echo "Build complete: boa (aarch64)"
	@file boa

.c.o:
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) boa core *~

distclean: clean
	rm -f config.h config.status config.cache Makefile config.log
