# MIYOO MINI PLUS + RAYLIB C

0 - Unpack miyoomini-toolchain.tar.xz to miyoomini-toolchain folder:

```bash
tar -xvf miyoomini-toolchain.tar.xz
```

1 - First compile raylib for miyoo and copy libraylib.a to engine/raylib/miyoo/lib/libraylib.a:

```bash
./compile_raylib.sh
```

2 - Now you can compile any game for miyoo:
```bash
./compile_miyoo.sh example
```
3 - You can see the compile game in the build/example/miyoo folder, copy the "example" file to the miyoo-example folder.

4 - Copy the miyoo-example folder to SD Card "App" folder and can run it on the miyoo.

Note: If you have any problem in the launch.sh execution on miyoo, open it with vi in the miyoo terminal, and save again,
maybe is only windows new lines problem, the same to config.json.

Note: Importants files are the raylib backend ./raylib/src/platforms/rcore_miyoo_mini_plus.c and the game file ./engine/games/example/src/main.c
