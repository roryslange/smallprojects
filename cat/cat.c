#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

typedef int8_t i8;
typedef int8_t i16;
typedef int8_t i32;
typedef int8_t i64;
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef struct {
    u8 *str;
    u64 size;
} string8;

string8 read_file(char* path);

int main(int argc, char** argv) {
    if (argc > 2) {
        perror("too many arguments");
        return -1;
    }

    string8 content = read_file(argv[1]);

    for (int i = 0; i < content.size; i++) {
        printf("%c", (char)content.str[i]);
    }

    return 0;
}

string8 read_file(char* path) {
    string8 out = { 0 };
    FILE* f = fopen(path, "rb");

    if (!f) {
        perror("error opening file");
        return out;
    }

    fseek(f, 0, SEEK_END);
    out.size = ftell(f);
    out.str = malloc(out.size);
    fseek(f, 0, SEEK_SET);

    fread(out.str, 1, out.size, f);

    fclose(f);
    return out;
}
