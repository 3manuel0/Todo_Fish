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
    u64 id;
    string_buffer sb;
    Texture2D texture;
    Rectangle source;
    Rectangle dest;
    Vector2 velocity;
} Fish;

typedef struct DA_Fish{
    Fish   *fish_arr;
    size_t len;
    size_t cap;
}DA_Fish;

static Rectangle fish_src[] = {
    (Rectangle){960 - (96 * 0), 0, -96, 64},
    (Rectangle){960 - (96 * 1), 0, -96, 64},
    (Rectangle){960 - (96 * 2), 0, -96, 64},
    (Rectangle){960 - (96 * 3), 0, -96, 64},
    (Rectangle){960 - (96 * 4), 0, -96, 64},
    (Rectangle){960 - (96 * 5), 0, -96, 64},
    (Rectangle){960 - (96 * 6), 0, -96, 64},
    (Rectangle){960 - (96 * 7), 0, -96, 64},
    (Rectangle){960 - (96 * 8), 0, -96, 64},
    (Rectangle){960 - (96 * 9), 0, -96, 64},
    (Rectangle){960 - (96 * 0), 64, -96, 64},
    (Rectangle){960 - (96 * 1), 64, -96, 64},
    (Rectangle){960 - (96 * 2), 64, -96, 64},
    (Rectangle){960 - (96 * 3), 64, -96, 64},
    (Rectangle){960 - (96 * 4), 64, -96, 64},
    (Rectangle){960 - (96 * 5), 64, -96, 64},
    (Rectangle){960 - (96 * 6), 64, -96, 64},
    (Rectangle){960 - (96 * 7), 64, -96, 64},
    (Rectangle){960 - (96 * 8), 64, -96, 64},
    (Rectangle){960 - (96 * 9), 64, -96, 64},
};

void char_handeling(i32 key, f32 dt);
int test(char *text);
i32 read_db(void);
i32 sbs_append(dynamic_sb *sbs, string_buffer sb);
Fish create_Fish(u64 id, string_buffer sb, Texture2D texture, Rectangle source, Rectangle dest, Vector2 velocity);
void DrawFish(Fish fish);
i32 fish_append(DA_Fish *sbs, Fish fish);
void DrawButton(const char *text, f32 x, f32 y);

#endif