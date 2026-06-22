#include"includes/raylib.h"
#include"includes/lib3man.h"
#include"includes/game.h"
#include "sqlite3/sqlite3.h"
#include <math.h>

Rectangle textBox = {(SCREEN_WIDTH / 2.0) - (255  * 2/ 2.0), SCREEN_HEIGHT / 2.0, 255 * 2, 25};
string_buffer str = {0};
// dynamic_sb sbs = {0};
i32 latancy = 3;
i32 frames = 0; 
f32 cursorLatency = 0.25;
f32 cursor = 0.0;
const f32 BACKSPACE_DELAY = 0.5f;
const f32 BACKSPACE_REPEAT = 0.05f;
f32 backspaceTimer = 0.0f;
i32 box = false;
DA_Fish fish_da = {0};
Rectangle dest = {80 , 10 , 80, 80};
Font text_font = {0};
// Vector2 velocity = {2, 2};
Texture fish_txt = {0};
void GameInit(){
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "sql_app");
    SetTargetFPS(60);
    text_font = LoadFont("assets/Roboto-Black.ttf");
    str = create_sb_empty(255);
    fish_txt = LoadTexture("assets/fish.png");
    // f32 s = 10;
    read_db();
    // for( size_t i = 0; i < sbs.len; i++){
    //     sb_println(sbs.sbs[i]);  

    //     s += 20;
    // }

    // fish[0] = create_Fish(fish_txt, (Rectangle){960 - 96, 0, -96, 64}, (Rectangle){80 , 10 , 96, 64}, (Vector2){30, 20});
    // fish[1] = create_Fish(fish_txt, (Rectangle){960 - (96 * 2), 0, -96, 64}, (Rectangle){160 , random_range(70, 500) , 96, 64}, (Vector2){random_range(20.0, 32), 20});
    // fish[2] = create_Fish(fish_txt, (Rectangle){960 - (96 * 3), 0, -96, 64}, (Rectangle){160 , random_range(70, 500) , 96, 64}, (Vector2){random_range(20.0, 32), 20});
    // fish[3] = create_Fish(fish_txt, (Rectangle){960 - (96 * 4), 0, -96, 64}, (Rectangle){160 , random_range(70, 500) , 96, 64}, (Vector2){random_range(20.0, 32), 20});
    // fish[4] = create_Fish(fish_txt, (Rectangle){960 - (96 * 5), 0, -96, 64}, (Rectangle){160 , random_range(70, 500), 96, 64}, (Vector2){random_range(20.0, 32), 20});
    // fish[5] = create_Fish(fish_txt, (Rectangle){960 - (96 * 6), 0, -96, 64}, (Rectangle){160 , random_range(70, 500) , 96, 64}, (Vector2){random_range(20.0, 32), 20});
    // fish[6] = create_Fish(fish_txt, (Rectangle){960 - (96 * 7), 0, -96, 64}, (Rectangle){160 , random_range(70, 500), 96, 64}, (Vector2){random_range(20.0, 32), 20});
    // fish[7] = create_Fish(fish_txt, (Rectangle){960 - (96 * 8), 0, -96, 64}, (Rectangle){160 , random_range(70, 500) , 96, 64}, (Vector2){random_range(20.0, 32), 20});
    

        // fish_append(&fish_da, fish[i]);
    // fish_append(&fish_da, fish[1]);
    // fish_append(&fish_da, fish[2]);
    // fish_append(&fish_da, fish[3]);
    SetTargetFPS(60);
    printf("%zu %zu %p\n", str.len, str.cap, str.str);
}
int hover_id = -1;
void GameFrame(){
    i32 key = GetCharPressed();
    f32 dt = GetFrameTime();
    Vector2 mousepos = GetMousePosition();
    if(IsKeyPressed(KEY_F1) ){
        box = box ? false : true;
    }
    if(box == true){
        char_handeling(key, dt);
        // printf("count %d %p %p\n",textCount, str.str, &str);
    }
    BeginDrawing();
    ClearBackground((Color){0x29, 0x80, 0xB9, 0xff});
    char * cstring = cstr_from_sb(&str);
    size_t len = str.len;
    Vector2 text_mesures = MeasureTextEx(text_font, cstring, 20, 1);
    while(text_mesures.x >= textBox.width -20){
        u8 skip = (u8)((textBox.width -20 - 1)/(text_mesures.x/len) + 1) - 1;
        cstring += skip;
        len -= skip;
        text_mesures = MeasureTextEx(text_font, cstring, 20, 1);
    }
    for(size_t i = 0; i < fish_da.len; i++){
        if((fish_da.fish_arr[i].dest.x < 0 && fish_da.fish_arr[i].velocity.x < 0)|| (fish_da.fish_arr[i].dest.x  + fish_da.fish_arr[i].dest.width >= GetScreenWidth() && fish_da.fish_arr[i].velocity.x > 0 )){
            fish_da.fish_arr[i].velocity.x *= -1;
            fish_da.fish_arr[i].source.width *= -1;
        }
        if(CheckCollisionPointRec(mousepos, fish_da.fish_arr[i].dest)){
            hover_id = i;
        }
        fish_da.fish_arr[i].dest.x += fish_da.fish_arr[i].velocity.x * dt;
    }

    for(size_t i = 0; i < fish_da.len; i++){
        // if(i > 4){
        //     dest.y += velocity;
        // }
        // dest.x += velocity;
        // DrawTexturePro(t[0], (Rectangle){x, 0, 80, 80}, dest , (Vector2){0, 0}, 0, WHITE);
        // DrawTexturePro(t[1], (Rectangle){1679, 0, 80, 80}, (Rectangle){dest.x * 2, 160, 80, 80}, (Vector2){0, 0}, 0, WHITE);
        DrawFish(fish_da.fish_arr[i]);
        // fish_da.fish_arr[0].dest.x += velocity;
        // fish_da.fish_arr[1].dest.y += velocity;
        // x+= velocity;
    }
    if(hover_id != -1){
        // DrawText(cstr_from_sb(&fish_da.fish_arr[hover_id].sb), 20, 600, 16, BLACK);
        DrawTextEx(text_font, cstr_from_sb(&fish_da.fish_arr[hover_id].sb), (Vector2){20, 600}, 20, 1, BLACK);
        // DrawText(const char *text, int posX, int posY, int fontSize, Color color)
        printf("%lf", fish_da.fish_arr[hover_id].source.x);
        sb_println(fish_da.fish_arr[hover_id].sb);
        printf("%zu %s\n", fish_da.fish_arr[hover_id].sb.len, fish_da.fish_arr[hover_id].sb.str);
        if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
            DrawText("clicked", 20, 400, 16, BLACK);
        }
        hover_id = -1;
    }
    if(box == true){
        DrawRectangleRec(textBox, GRAY);
        // DrawText(cstring, textBox.x + 10, textBox.y + (textBox.height / 4), 16, BLACK);
        Vector2 text_mesures = MeasureTextEx(text_font, cstring, 20, 1);
        if(str.len ==0){
            text_mesures = MeasureTextEx(text_font, "|", 20, 1);
            text_mesures.x = 0;
        }
        DrawTextEx(text_font, cstring, (Vector2){textBox.x + 10, textBox.y + (textBox.height / 2) - (text_mesures.y / 2)}, 20, 1, BLACK);
        if(cursor >= cursorLatency){
            // DrawText("|", textBox.x + 10 + (MeasureText(cstring, 16)) , textBox.y + (textBox.height / 4), 16, BLACK);
            // (MeasureTextEx(text_font, cstring, 16, 1))
            DrawTextEx(text_font, "|", (Vector2){textBox.x + 10 + text_mesures.x + 2, textBox.y + (textBox.height / 2) - (text_mesures.y / 2)}, 20, 1, BLACK);
        }
    }
    // DrawTexturePro(t[1], (Rectangle){0, 0, 80, 80}, (Rectangle){80, 10, 80, 80}, (Vector2){0, 0}, 0, WHITE);
    DrawFPS(0, 0);
    EndDrawing();
}

int test(char* str) {
    sqlite3 *db;

    if (sqlite3_open("test.db", &db) != SQLITE_OK) {
        printf("DB error\n");
        return 1;
    }

    sqlite3_exec(db,
        "CREATE TABLE IF NOT EXISTS users ("
        "id INTEGER PRIMARY KEY,"
        "text TEXT);",
        0, 0, 0);

    sqlite3_stmt *stmt;
    sqlite3_stmt *insert_stmt;


    sqlite3_prepare_v2(db,
        "INSERT INTO users (text) VALUES (?);",
        -1, &insert_stmt, 0);

    sqlite3_bind_text(insert_stmt, 1, str, -1, SQLITE_STATIC);
    sqlite3_step(insert_stmt);

    /* cleanup */
    sqlite3_finalize(insert_stmt);

    sqlite3_prepare_v2(db, "SELECT * FROM users;", -1, &stmt, 0);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        printf("%d %s\n",
            sqlite3_column_int(stmt, 0),
            sqlite3_column_text(stmt, 1));
        
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 0;
}

void char_handeling(i32 key, f32 dt){
    if ((key >= 32) && (key <= 125)) {
            sb_push_char(&str, (char)key);
            key = GetCharPressed();
    }

    if(cursor >= cursorLatency){
        cursor = 0.0;
    }
    cursor += dt;

    if(IsKeyDown(KEY_BACKSPACE) ){
        if(str.len > 0 && frames >= latancy ){
            str.len--;
            str.str[str.len] = '\0';
        }
    }

    if(IsKeyPressed(KEY_ENTER) ){
        if(str.len > 0){
            string_buffer s = {.str = malloc(str.cap), .len = str.len, .cap = str.cap};
            memcpy(s.str, str.str, str.len);
            Fish fish = create_Fish(fish_da.fish_arr[fish_da.len - 1].id + 1, s,fish_txt, fish_src[(size_t)f32_random_range(0, 12)], (Rectangle){160 , u32_random_range(50, 600) , 96, 64}, (Vector2){f32_random_range(20.0, 36.0), 20});
            char * cstring = cstr_from_sb(&str);
            sb_println(s);
            test(cstring);
            fish_append(&fish_da, fish);
        }
        str.len = 0;
        str.str[str.len] = '\0';
        box = false;
    }

    if (IsKeyPressed(KEY_BACKSPACE)) {
        if (str.len > 0) {
            str.len--;
            str.str[str.len] = '\0';
        }
        backspaceTimer = 0.0f;
    }

    if (IsKeyDown(KEY_BACKSPACE)) {
        backspaceTimer += dt;
        if (backspaceTimer > BACKSPACE_DELAY) {

            if (fmod(backspaceTimer, BACKSPACE_REPEAT) < dt) {
                if (str.len > 0) {
                    str.len--;
                    str.str[str.len] = '\0';
                }
            }
        }
    }
}

int read_db(void) {
    sqlite3 *db;

    if (sqlite3_open("test.db", &db) != SQLITE_OK) {
        printf("DB error\n");
        return 1;
    }

    sqlite3_stmt *stmt;

    sqlite3_prepare_v2(db, "SELECT * FROM users;", -1, &stmt, 0);

    while (sqlite3_step(stmt) == SQLITE_ROW) {

        char * sql_str = (char *)sqlite3_column_text(stmt, 1);
        u64 id = (u64)sqlite3_column_int64(stmt, 0);
        sb temp = sb_from_cstr(sql_str);
        Fish fish = create_Fish(id, temp,fish_txt,
            fish_src[(size_t)u32_random_range(0, (sizeof(fish_src) / sizeof(fish_src[0])) - 1)],
            (Rectangle){160 , f32_random_range(10, SCREEN_HEIGHT - 100), 96 - 20, 64 - 10},
            (Vector2){f32_random_range(20.0, 36.0), 20});
        fish_append(&fish_da, fish);
        printf("id = %zu\n", id);
        // sbs_append(&sbs, temp);
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return 0;
}

int main(){
    GameInit();
    // Main game loop
    while (!WindowShouldClose())
    {   

        GameFrame();
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------
    return 0;
}

Fish create_Fish(u64 id, string_buffer sb, Texture2D texture, Rectangle source, Rectangle dest, Vector2 velocity){
    return (Fish){.id = id, .sb = sb, .texture = texture, .source = source, .dest = dest, .velocity = velocity};
}

// i32 sbs_append(dynamic_sb *sbs, string_buffer sb){
//     if(sbs->sbs == NULL){
//         size_t size = 100;
//         sbs->sbs = malloc(size * sizeof(sb));
//         if(sbs->sbs == NULL){
//             printf("Failed to allocate\n");
//             exit(1);
//         }
//         sbs->len = 0;
//         sbs->cap = 100;
//     }

//     if(sbs->len + 1 < sbs->cap){

//         sbs->sbs[sbs->len] = sb;
//         sbs->len ++;
//         return str_succ;
//     }
//     size_t size = sbs->cap * 2 * sizeof(sb);
//     string_buffer *temp = realloc(sbs->sbs, size);
//     if(temp == NULL){
//         printf("Failed to Reallocate\n");
//         exit(1);
//     }
//     sbs->sbs = temp;
//     sbs->cap = size;
//     sbs->sbs[sbs->len] = sb;
//     sbs->len ++;
//     return str_succ;
// }


i32 fish_append(DA_Fish *da_fish, Fish fish){
     if(da_fish->fish_arr == NULL){
        size_t size = 100;
        da_fish->fish_arr = malloc(size * sizeof(Fish));
        if(da_fish->fish_arr == NULL){
            printf("Failed to allocate\n");
            exit(1);
        }
        da_fish->len = 0;
        da_fish->cap = 40;
    }

    if(da_fish->len + 1 < da_fish->cap){

        da_fish->fish_arr[da_fish->len] = fish;
        da_fish->len ++;
        return str_succ;
    }
    size_t size = da_fish->cap * 2 * sizeof(Fish);
    Fish *temp = realloc(da_fish->fish_arr, size);
    if(temp == NULL){
        printf("Failed to Reallocate\n");
        exit(1);
    }
    da_fish->fish_arr = temp;
    da_fish->cap = size;
    da_fish->fish_arr[da_fish->len] = fish;
    da_fish->len ++;
    return str_succ;
}

void DrawFish(Fish fish){
    DrawTexturePro(fish.texture, fish.source, fish.dest , (Vector2){0, 0}, 0, WHITE);
}

