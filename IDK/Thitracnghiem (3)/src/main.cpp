#include "Structures.h"

int main() {
    // Khởi tạo seed cho random
    srand(time(NULL));
    
    // Khởi tạo dữ liệu
    PTRMH treeMH = nullptr;
    DS_Lop dslop;
    initTree(treeMH);
    initDSLop(dslop);
    
    // Đọc dữ liệu từ file
    docTatCaDuLieu(treeMH, dslop);
    
    CurrentUser user;
    
    // Vòng lặp chính
    while (true) {
        // Đăng nhập
        if (!dangNhap(dslop, user)) {
            continue;
        }
        
        // Phân quyền menu
        if (user.isGV) {
            menuGiaoVien(treeMH, dslop, user);
        } else {
            menuSinhVien(treeMH, dslop, user);
        }
        
        // Hỏi có muốn thoát không
        clearScreen();
        cout << "\n  Ban co muon thoat chuong trinh? (Y/N): ";
        char thoat;
        cin >> thoat;
        cin.ignore();
        
        if (thoat == 'Y' || thoat == 'y') {
            // Lưu dữ liệu trước khi thoát
            luuTatCaDuLieu(treeMH, dslop);
            
            // Giải phóng bộ nhớ
            freeTree(treeMH);
            freeDSLop(dslop);
            
            clearScreen();
            cout << "\n  >> Cam on ban da su dung he thong!\n";
            cout << "  >> Tam biet!\n\n";
            
            break;
        }
    }
    
    return 0;
}