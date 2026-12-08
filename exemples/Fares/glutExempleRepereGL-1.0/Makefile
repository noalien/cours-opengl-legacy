#  Makefile 
#  Auteur : Fares BELHADJ (Lire COPYING)
#  Email  : amsi@ai.univ-paris8.fr
#  Date   : 12/10/2007

SHELL = /bin/sh
#definition des commandes utilisees
CC = gcc
ECHO = echo
RM = rm -f
TAR = tar
MKDIR = mkdir
CHMOD = chmod
CP = cp
#declaration des options du compilateur
PG_FLAGS =
CPPFLAGS = -I. -I/usr/X11R6/include
CFLAGS = -Wall -O2 $(PG_FLAGS)
LDFLAGS = -lm -L/usr/X11R6/lib -lGL -lGLU -lglut
#definition des fichiers et dossiers
PROGNAME = glutExempleRepereGL
PACKAGE=$(PROGNAME)
VERSION = 1.0
distdir = $(PACKAGE)-$(VERSION)
HEADERS = 
SOURCES = window.c
EXTRAFILES = COPYING exemple_repereGL.png Makefile
OBJ = $(SOURCES:.c=.o)
DISTFILES = $(SOURCES) $(EXTRAFILES) $(HEADERS)

all: $(PROGNAME)

$(PROGNAME): $(OBJ)
	$(CC) $(OBJ) $(LDFLAGS) -o $(PROGNAME)

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $<

dist: distdir
	$(CHMOD) -R a+r $(distdir)
	$(TAR) zcvf $(distdir).tgz $(distdir)
	$(RM) -r $(distdir)
distdir: $(DISTFILES)
	$(RM) -r $(distdir)
	$(MKDIR) $(distdir)
	$(CHMOD) 777 $(distdir)
	$(CP) -rf $(DISTFILES) $(distdir)
clean:
	@$(RM) $(PROGNAME) $(OBJ) *~ $(distdir).tgz gmon.out core.*
