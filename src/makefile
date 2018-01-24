## makefile for MST Experiments (to compile code written by Yu Tang
## @author Matt Stallmann, 2010/07/14
## $Id: makefile 258 2010-08-09 19:10:24Z tmp00512 $

CC = gcc
OPTIONS = -std=c99 -g -Wall -W -pedantic
#OPTIONS = -std=c99 -Wall -W -O3 -pedantic -lm
LINKER = gcc
EXECUTABLES = prim kruskal ct pprim connect ctrr boruvka vprim D_Triangulation

DFLAGS =

all: $(EXECUTABLES)

.c.o :
	$(CC) -c $(OPTIONS) $(DFLAGS) $< 

prim: prim_new.o graph.o
	$(LINKER) prim_new.o graph.o -o prim 

kruskal: kruskal_new.o graph.o
	$(LINKER) kruskal_new.o graph.o -o kruskal

ct: ct_new.o graph.o
	$(LINKER) ct_new.o graph.o -o ct

ctrr: ct_robin.o graph.o
	$(LINKER) ct_robin.o graph.o -o ctrr

pprim: pprim_new.o graph.o
	$(LINKER) pprim_new.o graph.o -o pprim

vprim: vprim_new.o graph.o
	$(LINKER) vprim_new.o graph.o -lm -o vprim

boruvka: boruvka.o graph.o
	$(LINKER) boruvka.o graph.o -o boruvka

connect: connect.o graph.o
	$(LINKER) connect.o graph.o -o connect

D_Triangulation: D_Triangulation.o graph.o
	$(LINKER) D_Triangulation.o graph.o -o D_Triangulation

prim_new.o: prim_new.c graph.h

kruskal_new.o: kruskal_new.c graph.h

ct_new.o: ct_new.c graph.h 

ct_robin.o: ct_robin.c graph.h 

pprim_new.o: pprim_new.c graph.h

vprim_new.o: vprim_new.c graph.h

boruvka.o : boruvka.c graph.h

connect.o: connect.c graph.h

D_Triangulation.o: D_Triangulation.c graph.h

graph.o: graph.c graph.h

clean:
	rm -f *.o $(EXECUTABLES)
