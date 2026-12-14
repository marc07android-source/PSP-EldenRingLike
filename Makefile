TARGET = psp_elden
OBJS = src/core/main.o src/gfx/gfx.o src/input/input.o src/world/world.o src/player/player.o src/camera/camera.o src/core/assets.o
INCDIR = src
CFLAGS = -O2 -G0 -Wall -std=gnu99
LIBS = -lpspgum -lpspvfpu -lpspgu -lpspctrl -lpspdisplay -lpspge -lpsppower -lm
EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = PSP Elden
PSPSDK = $(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak
