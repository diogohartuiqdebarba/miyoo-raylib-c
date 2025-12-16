#!/bin/sh


cd $(dirname "$0")

if [ -f /mnt/SDCARD/.tmp_update/script/stop_audioserver.sh ]; then
    /mnt/SDCARD/.tmp_update/script/stop_audioserver.sh
else
    killall audioserver
fi

echo performance > /sys/devices/system/cpu/cpu0/cpufreq/scaling_governor
/mnt/SDCARD/.tmp_update/bin/cpuclock 1800

export HOME=$(pwd)
export LD_LIBRARY_PATH="./lib:$LD_LIBRARY_PATH"

export SDL_VIDEODRIVER=miyoofb
#export EGL_VIDEODRIVER=miyoofb
export EGL_PLATFORM=fbdev
export SDL_AUDIODRIVER=dsp
export vblank_mode=0
export __GL_SYNC_TO_VBLANK=0
export SDL_RENDER_VSYNC=0

./example > log.txt 2>&1

echo ondemand > /sys/devices/system/cpu/cpu0/cpufreq/scaling_governor

# /mnt/SDCARD/.tmp_update/script/start_audioserver.sh

