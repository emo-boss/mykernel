#define VIDEO_MEMORY 0xB8000
#define WHITE_ON_BLACK 0x0F
#define KEYBOARD_DATA_PORT 0x60

unsigned char inb(unsigned short port) {
    unsigned char result;
    __asm__ volatile("inb %1, %0" : "=a"(result) : "d"(port));
    return result;
}

void print_at(char *str, int row, int col) {
    char *video = (char*)VIDEO_MEMORY;
    int offset = (row * 80 + col) * 2;
    for (int i = 0; str[i] != '\0'; i++) {
        video[offset + i * 2] = str[i];
        video[offset + i * 2 + 1] = WHITE_ON_BLACK;
    }
}

void clear_screen() {
    char *video = (char*)VIDEO_MEMORY;
    for (int i = 0; i < 80 * 25; i++) {
        video[i * 2] = ' ';
        video[i * 2 + 1] = WHITE_ON_BLACK;
    }
}

void kernel_main() {
    clear_screen();
    
    print_at("=== AetherOS Keyboard Test ===", 0, 0);
    print_at("Press any key, scan code will show on row 2", 1, 0);
    print_at("", 2, 0);  // 扫描码会显示在这一行
    print_at("", 3, 0);
    
    while (1) {
        unsigned char scan_code = inb(KEYBOARD_DATA_PORT);
        
        if (scan_code != 0 && scan_code < 128) {
            // 显示扫描码（三位数）
            char code_str[4];
            code_str[0] = '0' + (scan_code / 100);
            code_str[1] = '0' + ((scan_code / 10) % 10);
            code_str[2] = '0' + (scan_code % 10);
            code_str[3] = '\0';
            print_at(code_str, 2, 0);
        }
    }
}
