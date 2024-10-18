PLATFORM = $(shell uname)


## Compilation flags
##comment out one or the other 
##debugging 
CFLAGS = -g 
##release
#CFLAGS = -O3 -DNDEBUG
LDFLAGS=

CFLAGS+= -Wall

ifeq ($(PLATFORM),Darwin)
## Mac OS X
CFLAGS += -m64  -Wno-deprecated -std=c++11
INCLUDEPATH=-I/system/usr/local/include 
LDFLAGS+= -m64 -lc -framework AGL -framework OpenGL -framework GLUT -framework Foundation
else
## Linux
CFLAGS += -m64
INCLUDEPATH  = -I/usr/include/GL/ 
LIBPATH = -L/usr/lib64 -L/usr/X11R6/lib
LDFLAGS+=  -lGL -lglut -lrt -lGLU -lX11 -lm  -lXmu -lXext -lXi
endif


CC = g++ -O0 -Wall $(INCLUDEPATH)


PROGS = mondrian

# default: $(PROGS)

all: mondrian clean

mondrian: view_mondrian.o kdtree.o rtimer.o initializers.o
	$(CC) -o $@ view_mondrian.o kdtree.o rtimer.o initializers.o $(LDFLAGS)

view_mondrian.o: view_mondrian.cpp view_mondrian.h kdtree.h rtimer.h initializers.h
	$(CC) -c $(CFLAGS) view_mondrian.cpp -o $@

kdtree.o: kdtree.cpp kdtree.h 
	$(CC) -c $(CFLAGS) kdtree.cpp -o $@

rtimer.o: rtimer.h rtimer.c
	$(CC) -c $(CFLAGS) rtimer.c -o $@

initializers.o: initializers.cpp initializers.h
	$(CC) -c $(CFLAGS) initializers.cpp -o $@

clean:
	rm -f *.o