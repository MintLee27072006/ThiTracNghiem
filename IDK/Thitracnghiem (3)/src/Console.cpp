#include "Structures.h"

// ============================================
// XÓA MÀN HÌNH VÀ DI CHUYỂN CON TRỎ
// ============================================

// Xóa màn hình
void clearScreen() {
    system("cls");
}

// Di chuyển con trỏ đến vị trí (x, y)
void gotoXY(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

// Ẩn con trỏ nhấp nháy
void hideCursor() {
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
}

// Hiện con trỏ nhấp nháy
void showCursor() {
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    cursorInfo.bVisible = true;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
}

// ============================================
// VẼ KHUNG VÀ TIÊU ĐỀ
// ============================================

// Vẽ khung hộp tại vị trí (x, y)
void drawBox(int x, int y, int width, int height) {
    // Góc trên trái
    gotoXY(x, y);
    cout << char(201);
    
    // Cạnh trên
    for (int i = 1; i < width - 1; i++) {
        cout << char(205);
    }
    
    // Góc trên phải
    cout << char(187);
    
    // Các cạnh dọc
    for (int i = 1; i < height - 1; i++) {
        gotoXY(x, y + i);
        cout << char(186);
        
        gotoXY(x + width - 1, y + i);
        cout << char(186);
    }
    
    // Góc dưới trái
    gotoXY(x, y + height - 1);
    cout << char(200);
    
    // Cạnh dưới
    for (int i = 1; i < width - 1; i++) {
        cout << char(205);
    }
    
    // Góc dưới phải
    cout << char(188);
}

// Vẽ tiêu đề ở giữa màn hình
void drawTitle(const char* title) {
    int len = strlen(title);
    int x = (80 - len) / 2;
    
    gotoXY(x, 2);
    cout << title;
}

// ============================================
// MENU VỚI MŨI TÊN
// ============================================

// Menu điều khiển bằng mũi tên
int menuWithArrow(const char* options[], int numOptions, const char* title) {
    int selected = 0;
    int key;
    
    hideCursor();
    
    while (true) {
        clearScreen();
        
        // Vẽ tiêu đề
        cout << "\n";
        cout << "=============================================================\n";
        cout << "  " << title << "\n";
        cout << "=============================================================\n\n";
        
        // Hiển thị các lựa chọn
        for (int i = 0; i < numOptions; i++) {
            if (i == selected) {
                cout << "  >> " << options[i] << " <<\n";
            } else {
                cout << "     " << options[i] << "\n";
            }
        }
        
        cout << "\n=============================================================\n";
        cout << "  Su dung mui ten len/xuong de chon, Enter de xac nhan\n";
        cout << "  Nhan ESC de thoat\n";
        cout << "=============================================================\n";
        
        // Nhận phím
        key = getch();
        
        if (key == 224 || key == 0) {
            key = getch();
            
            if (key == KEY_UP) {
                selected--;
                if (selected < 0) selected = numOptions - 1;
            } else if (key == KEY_DOWN) {
                selected++;
                if (selected >= numOptions) selected = 0;
            }
        } else if (key == KEY_ENTER) {
            showCursor();
            return selected;
        } else if (key == KEY_ESC) {
            showCursor();
            return -1;
        }
    }
}

// ============================================
// HIỂN THỊ THÔNG BÁO
// ============================================

// Hiển thị thông báo
// type: 0=info, 1=success, 2=error, 3=warning
void showMessage(const char* msg, int type) {
    cout << "\n";
    
    switch (type) {
        case 0: // Info
            cout << "  [INFO] " << msg << "\n";
            break;
        case 1: // Success
            cout << "  [THANH CONG] " << msg << "\n";
            break;
        case 2: // Error
            cout << "  [LOI] " << msg << "\n";
            break;
        case 3: // Warning
            cout << "  [CANH BAO] " << msg << "\n";
            break;
    }
    
    cout << "\n";
}

// Hiển thị xác nhận (Yes/No)
bool showConfirm(const char* msg) {
    cout << "\n  " << msg << " (Y/N): ";
    char choice;
    cin >> choice;
    cin.ignore();
    
    return (choice == 'Y' || choice == 'y');
}

// ============================================
// THANH PROGRESS BAR
// ============================================

// Vẽ thanh progress bar
void drawProgressBar(int current, int total, int x, int y, const char* label) {
    gotoXY(x, y);
    
    int percent = (current * 100) / total;
    int barLength = 30;
    int filled = (current * barLength) / total;
    
    cout << label << " [";
    
    for (int i = 0; i < barLength; i++) {
        if (i < filled) {
            cout << "=";
        } else {
            cout << " ";
        }
    }
    
    cout << "] " << percent << "%";
}

// ============================================
// XỬ LÝ PHÍM
// ============================================

// Lấy mã phím (hỗ trợ phím đặc biệt)
int getKey() {
    int key = getch();
    
    if (key == 224 || key == 0) {
        key = getch();
    }
    
    return key;
}

// Chờ người dùng nhấn Enter
void waitForEnter() {
    cout << "\n  Nhan Enter de tiep tuc...";
    cin.ignore(1000, '\n');
    cin.get();
}

// ============================================
// NHẬP LIỆU
// ============================================

// Nhập chuỗi với label
void nhapChuoi(const char* label, char* buffer, int maxLen) {
    cout << "  " << label << ": ";
    cin.getline(buffer, maxLen);
}

// Nhập số nguyên với giới hạn
int nhapSoNguyen(const char* label, int min, int max) {
    int value;
    
    while (true) {
        cout << "  " << label << " (" << min << "-" << max << "): ";
        cin >> value;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "  >> Vui long nhap so!\n";
            continue;
        }
        
        cin.ignore();
        
        if (value < min || value > max) {
            cout << "  >> Gia tri phai nam trong khoang " << min << "-" << max << "!\n";
            continue;
        }
        
        return value;
    }
}

// Nhập số thực với giới hạn
float nhapSoThuc(const char* label, float min, float max) {
    float value;
    
    while (true) {
        cout << "  " << label << " (" << min << "-" << max << "): ";
        cin >> value;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "  >> Vui long nhap so!\n";
            continue;
        }
        
        cin.ignore();
        
        if (value < min || value > max) {
            cout << "  >> Gia tri phai nam trong khoang " << min << "-" << max << "!\n";
            continue;
        }
        
        return value;
    }
}

// Nhập ký tự hợp lệ
char nhapKyTu(const char* label, const char* validChars) {
    char value;
    
    while (true) {
        cout << "  " << label << ": ";
        cin >> value;
        cin.ignore();
        
        value = toupper(value);
        
        bool valid = false;
        for (int i = 0; validChars[i] != '\0'; i++) {
            if (value == validChars[i]) {
                valid = true;
                break;
            }
        }
        
        if (!valid) {
            cout << "  >> Ky tu khong hop le! Vui long chon: " << validChars << "\n";
            continue;
        }
        
        return value;
    }
}
