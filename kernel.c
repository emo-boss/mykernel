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

void putchar(char c, int row, int col) {
    char *video = (char*)VIDEO_MEMORY;
    int offset = (row * 80 + col) * 2;
    video[offset] = c;
    video[offset + 1] = WHITE_ON_BLACK;
}

void print_num(unsigned char num, int row, int col) {
    char str[4];
    str[0] = '0' + (num / 100);
    str[1] = '0' + ((num / 10) % 10);
    str[2] = '0' + (num % 10);
    str[3] = '\0';
    print_at(str, row, col);
}

void kernel_main() {
    char *video = (char*)VIDEO_MEMORY;
    
    // 清屏
    for (int i = 0; i < 80 * 25 * 2; i++) {
        video[i] = 0;
    }
    
    print_at("Keyboard Test - Press any key", 0, 0);
    print_at("Scan code (decimal):", 2, 0);
    
    while (1) {
        unsigned char scan_code = inb(KEYBOARD_DATA_PORT);
        
        // 只处理按下事件（scan_code < 128）
        if (scan_code != 0 && scan_code < 128) {
            print_num(scan_code, 2, 20);
            
            // 显示按下的键对应的字符
            char c = '?';
            
            // 字母键
            if (scan_code == 16) c = 'Q';
            else if (scan_code == 17) c = 'W';
            else if (scan_code == 18) c = 'E';
            else if (scan_code == 19) c = 'R';
            else if (scan_code == 20) c = 'T';
            else if (scan_code == 21) c = 'Y';
            else if (scan_code == 22) c = 'U';
            else if (scan_code == 23) c = 'I';
            else if (scan_code == 24) c = 'O';
            else if (scan_code == 25) c = 'P';
            else if (scan_code == 30) c = 'A';
            else if (scan_code == 31) c = 'S';
            else if (scan_code == 32) c = 'D';
            else if (scan_code == 33) c = 'F';
            else if (scan_code == 34) c = 'G';
            else if (scan_code == 35) c = 'H';
            else if (scan_code == 36) c = 'J';
            else if (scan_code == 37) c = 'K';
            else if (scan_code == 38) c = 'L';
            else if (scan_code == 44) c = 'Z';
            else if (scan_code == 45) c = 'X';
            else if (scan_code == 46) c = 'C';
            else if (scan_code == 47) c = 'V';
            else if (scan_code == 48) c = 'B';
            else if (scan_code == 49) c = 'N';
            else if (scan_code == 50) c = 'M';
            // 数字键（关键修复）
            else if (scan_code == 2) c = '1';
            else if (scan_code == 3) c = '2';
            else if (scan_code == 4) c = '3';
            else if (scan_code == 5) c = '4';
            else if (scan_code == 6) c = '5';
            else if (scan_code == 7) c = '6';
            else if (scan_code == 8) c = '7';
            else if (scan_code == 9) c = '8';
            else if (scan_code == 10) c = '9';
            else if (scan_code == 11) c = '0';
            // 特殊键
            else if (scan_code == 28) c = '\n';   // Enter
            else if (scan_code == 57) c = ' ';    // Space
            
            if (c == '\n') {
                print_at("ENTER ", 4, 0);
            } else {
                putchar(c, 4, 0);
                print_at("     ", 4, 1);  // 清除多余字符
            }
        }
    }
}
