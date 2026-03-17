# Simple Makefile for building a static C library for 2D vector operations

PREFIX ?= /usr/local
CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -Iinclude
AR ?= ar
ARFLAGS := rcs
RM ?= rm -f

SRCDIR := src
INCDIR := include
BUILDDIR := build
LIBNAME := vec
LIB := lib$(LIBNAME).a

SRC := $(wildcard $(SRCDIR)/*.c)
OBJ := $(patsubst $(SRCDIR)/%.c,$(BUILDDIR)/%.o,$(SRC))

.PHONY: all clean test install uninstall

all: $(LIB)

$(BUILDDIR)/%.o: $(SRCDIR)/%.c | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(LIB): $(OBJ)
	$(AR) $(ARFLAGS) $@ $^

$(BUILDDIR):
	mkdir -p $(BUILDDIR)

test: all
	$(CC) $(CFLAGS) -o test/test_vec test/test_vec.c $(LIB) -lm
	./test/test_vec

clean:
	$(RM) -r $(BUILDDIR) $(LIB) test/test_vec
