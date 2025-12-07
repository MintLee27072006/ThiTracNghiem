#include "Structures.h"

// ============================================
// ĐĂNG NHẬP
// ============================================

// Đăng nhập hệ thống
bool dangNhap(DS_Lop& dslop, CurrentUser& user) {
    clearScreen();
    
    cout << "\n";
    cout << "=============================================================\n";
    cout << "              HE THONG THI TRAC NGHIEM\n";
    cout << "=============================================================\n\n";
    
    char username[MAX_LEN_MA];
    char password[MAX_LEN_PASSWORD];
    
    cout << "  Tai khoan: ";
    cin.getline(username, MAX_LEN_MA);
    
    cout << "  Mat khau: ";
    cin.getline(password, MAX_LEN_PASSWORD);
    
    // Kiểm tra đăng nhập giáo viên
    if (strcmp(username, "GV") == 0 && strcmp(password, "GV") == 0) {
        user.isGV = true;
        strcpy(user.username, "GV");
        user.indexLop = -1;
        
        cout << "\n  >> Dang nhap thanh cong voi quyen Giao Vien!\n";
        cout << "\nNhan Enter de tiep tuc...";
        cin.get();
        return true;
    }
    
    // Kiểm tra đăng nhập sinh viên
    int indexLop = -1;
    PTRSV sv = timSinhVien(dslop, username, indexLop);
    
    if (sv != nullptr && strcmp(sv->data.password, password) == 0) {
        user.isGV = false;
        strcpy(user.username, username);
        user.indexLop = indexLop;
        
        cout << "\n  >> Dang nhap thanh cong!\n";
        cout << "\nNhan Enter de tiep tuc...";
        cin.get();
        return true;
    }
    
    cout << "\n  >> Sai tai khoan hoac mat khau!\n";
    cout << "\nNhan Enter de tiep tuc...";
    cin.get();
    return false;
}

// ============================================
// XỬ LÝ CHUỖI
// ============================================

// Xóa khoảng trắng thừa đầu cuối
void xoaKhoangTrangThua(char* str) {
    int len = strlen(str);
    
    // Xóa khoảng trắng đầu
    int start = 0;
    while (start < len && str[start] == ' ') {
        start++;
    }
    
    // Xóa khoảng trắng cuối
    int end = len - 1;
    while (end >= 0 && str[end] == ' ') {
        end--;
    }
    
    // Copy phần không có khoảng trắng thừa
    int index = 0;
    for (int i = start; i <= end; i++) {
        str[index++] = str[i];
    }
    str[index] = '\0';
}

// Chuẩn hóa chuỗi (xóa khoảng trắng thừa giữa các từ)
void chuanHoaChuoi(char* str) {
    xoaKhoangTrangThua(str);
    
    int len = strlen(str);
    int index = 0;
    bool space = false;
    
    for (int i = 0; i < len; i++) {
        if (str[i] == ' ') {
            if (!space) {
                str[index++] = ' ';
                space = true;
            }
        } else {
            str[index++] = str[i];
            space = false;
        }
    }
    
    str[index] = '\0';
}

// Viết hoa toàn bộ chuỗi
void inHoaChuoi(char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = toupper(str[i]);
    }
}

// Viết thường toàn bộ chuỗi
void inThuongChuoi(char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

// Viết hoa chữ cái đầu mỗi từ
void vietHoaTenRieng(char* str) {
    chuanHoaChuoi(str);
    inThuongChuoi(str);
    
    int len = strlen(str);
    bool newWord = true;
    
    for (int i = 0; i < len; i++) {
        if (str[i] == ' ') {
            newWord = true;
        } else if (newWord) {
            str[i] = toupper(str[i]);
            newWord = false;
        }
    }
}

// Kiểm tra chuỗi rỗng
bool kiemTraChuoiRong(const char* str) {
    if (str == nullptr) return true;
    
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] != ' ' && str[i] != '\t' && str[i] != '\n') {
            return false;
        }
    }
    
    return true;
}

// ============================================
// KIỂM TRA TRÙNG LẶP
// ============================================

// Kiểm tra mã trùng trong hệ thống
bool kiemTraMaTrung(DS_Lop& dslop, const char* ma, const char* loai) {
    if (strcmp(loai, "lop") == 0) {
        return timLop(dslop, ma) != -1;
    } else if (strcmp(loai, "sinhvien") == 0) {
        int index = -1;
        return timSinhVien(dslop, ma, index) != nullptr;
    }
    
    return false;
}

// ============================================
// TẠO MẬT KHẨU MẶC ĐỊNH
// ============================================

// Tạo mật khẩu mặc định = MASV
void taoMatKhauMacDinh(const char* masv, char* password) {
    strcpy(password, masv);
}

// ============================================
// VALIDATE DỮ LIỆU
// ============================================

// Kiểm tra email hợp lệ (có chứa @)
bool kiemTraEmail(const char* email) {
    int len = strlen(email);
    bool hasAt = false;
    
    for (int i = 0; i < len; i++) {
        if (email[i] == '@') {
            hasAt = true;
            break;
        }
    }
    
    return hasAt;
}

// Kiểm tra số điện thoại (chỉ chứa số)
bool kiemTraSoDienThoai(const char* sdt) {
    int len = strlen(sdt);
    
    if (len < 10 || len > 11) {
        return false;
    }
    
    for (int i = 0; i < len; i++) {
        if (!isdigit(sdt[i])) {
            return false;
        }
    }
    
    return true;
}