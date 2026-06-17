#ifndef GAME_H
#define GAME_H

#include "lib3man.h"
#include "raylib.h"
#define SCREEN_WIDTH 600
#define SCREEN_HEIGHT 820

typedef struct dysb{
    string_buffer *sbs;
    size_t len;
    size_t cap;
}dynamic_sb;


typedef struct Fish {
    string_buffer sb;
    u32 id;
    Texture2D texture;
    Rectangle source;
    Rectangle dest;
    Vector2 velocity;
} Fish;

typedef struct DA_Fish{
    Fish *fish_arr;
    size_t len;
    size_t cap;
}DA_Fish;

void char_handeling(i32 key, f32 dt);
int test(char *text);
i32 read_db(void);
i32 sbs_append(dynamic_sb *sbs, string_buffer sb);
Fish create_Fish(Texture2D texture, Rectangle source, Rectangle dest, Vector2 velocity, string_buffer sb);
void DrawFish(Fish fish);
i32 fish_append(DA_Fish *sbs, Fish fish);

// f32 random_range(double min, double max);
// u32 random_range_u32(u32 min, u32 max);
// u32 u32_random(void);

// #ifdef _WIN32
//   #include <windows.h>
//   #include <bcrypt.h>
//   #pragma comment(lib, "bcrypt.lib")

// #elif defined(__APPLE__) || defined(__FreeBSD__) || defined(__OpenBSD__) || defined(__NetBSD__)
//   #include <stdlib.h> // arc4random_buf

// #else
//   #include <sys/random.h>
//   #include <errno.h>
// #endif

#endif