CC := gcc
CFLAGS = -Wall -Wextra -Werror -g -std=c11 -O2 -MMD -MP

LDFLAGS = 

SRCS := main.c shape.c circle.c rect.c square.c
OBJS := $(SRCS:%.c=%.o)
DEPS := $(SRCS:%.c=%.d)

TARGET := shape

.PHONY: all clean purge run

all:$(TARGET)

$(TARGET):$(OBJS)
	$(CC) $^ -o $@ $(LDFLAGS)

%.o:%.c
	$(CC) -c $< -o $@ $(CFLAGS)

-include $(DEPS)

clean:
	rm -f $(TARGET) $(OBJS)

purge:clean
	rm -f $(DEPS)

run:$(TARGET)
	./$(TARGET)