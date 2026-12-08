# Vincent Boyer 

CC=gcc
LD=gcc
LDFLAGS= -lm -L/usr/X11R6/lib -lX11 -lglut -lGL -lGLU 	
CFLAGS= -Wall -Werror -m3dnow -O3 -funroll-loops -fomit-frame-pointer -ffast-math -fstrength-reduce -freg-struct-return -minline-all-stringops 

SPE1= 10_I 10_II 10_III 10_IV
SPE2= 22_I 22_II 22_III  

PRG= 1 2 3 4 5 6 7 8 9 $(SPE1) 11 12 14 16 18 20 21 $(SPE2) 23 24 25 26 27 28 29 31 38 

all : $(PRG)

%.o: %.c 
	$(CC) $(CFLAGS) -c $<

10: $(SPE1)
22: $(SPE2)

%: exemple%.o 
	$(LD) $(LDFLAGS) $< -o $@

clean:
	rm -f $(PRG) *~
