CC ?= cc
CFLAGS ?= -std=c99 -Wall -Wextra -I.

SOURCES = \
    CabinState_i.c \
    CabinCapacity_i.c \
    CabinDoor_i.c \
    ElevatorMaintenance_i.c \
    ElevatorPanels_i.c \
    ElevatorRequests_i.c \
    ElevatorTimers_i.c \
    RequestService_i.c \
    ElevatorContext_i.c \
    ElevatorControl_i.c

OBJECTS = $(SOURCES:.c=.o)

all: smoke_test

smoke_test: $(OBJECTS) smoke_test.o
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) smoke_test.o smoke_test

.PHONY: all clean
