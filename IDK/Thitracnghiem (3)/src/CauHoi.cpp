#include "Structures.h"

// ============================================
// KHỞI TẠO VÀ GIẢI PHÓNG BỘ NHỚ
// ============================================

// Khởi tạo danh sách câu hỏi rỗng
void initCauHoi(PTRCH& first) {
    first = nullptr;
}

// Giải phóng toàn bộ danh sách câu hỏi (tránh memory leak)
void freeCauHoi(PTRCH& first) {
    PTRCH p = first;
    while (p != nullptr) {
        PTRCH temp = p;
        p = p->next;
        delete temp;
    }
    first = nullptr;
}

// ============================================
// THÊM, XÓA, SỬA CÂU HỎI
// ============================================

// Tạo ID tự động tăng (tìm ID max + 1)
int generateIdCauHoi(PTRCH first) {
    if (first == nullptr) return 1;
    
    int maxId = 0;
    PTRCH p = first;
    while (p != nullptr) {
        if (p->data.id > maxId) {
            maxId = p->data.id;
        }
        p = p->next;
    }
    return maxId + 1;
}

// Thêm câu hỏi vào đầu danh sách
bool themCauHoi(PTRCH& first, CauHoi ch) {
    // Tạo node mới
    PTRCH newNode = new NodeCH;
    if (newNode == nullptr) return false;
    
    // Gán dữ liệu
    newNode->data = ch;
    newNode->next = first;
    first = newNode;
    
    return true;
}

// Kiểm tra câu hỏi đã có sinh viên thi chưa (duyệt toàn bộ sinh viên)
bool kiemTraCauHoiDaThi(int idCauHoi, DS_Lop& dslop, const char* mamh) {
    // Duyệt từng lớp
    for (int i = 0; i < dslop.n; i++) {
        PTRSV sv = dslop.nodes[i]->FirstSV;
        // Duyệt từng sinh viên trong lớp
        while (sv != nullptr) {
            // Kiểm tra sinh viên có thi môn này chưa
            PTRDiemThi diem = sv->data.ds_diemthi;
            while (diem != nullptr) {
                if (strcmp(diem->data.mamh, mamh) == 0) {
                    // Sinh viên đã thi môn này -> không cho xóa câu hỏi
                    return true;
                }
                diem = diem->next;
            }
            sv = sv->next;
        }
    }
    return false;
}

// Xóa câu hỏi theo ID (chỉ xóa nếu chưa có SV thi)
bool xoaCauHoi(PTRCH& first, int id, PTRMH treeMH) {
    if (first == nullptr) return false;
    
    // Trường hợp xóa node đầu
    if (first->data.id == id) {
        PTRCH temp = first;
        first = first->next;
        delete temp;
        return true;
    }
    
    // Tìm node trước node cần xóa
    PTRCH p = first;
    while (p->next != nullptr && p->next->data.id != id) {
        p = p->next;
    }
    
    // Không tìm thấy
    if (p->next == nullptr) return false;
    
    // Xóa node
    PTRCH temp = p->next;
    p->next = temp->next;
    delete temp;
    
    return true;
}

// Sửa câu hỏi theo ID
bool suaCauHoi(PTRCH first, int id, CauHoi chMoi) {
    PTRCH p = timCauHoi(first, id);
    if (p == nullptr) return false;
    
    // Giữ nguyên ID, chỉ sửa các thông tin khác
    chMoi.id = id;
    p->data = chMoi;
    
    return true;
}

// ============================================
// TÌM KIẾM VÀ THỐNG KÊ
// ============================================

// Tìm câu hỏi theo ID
PTRCH timCauHoi(PTRCH first, int id) {
    PTRCH p = first;
    while (p != nullptr) {
        if (p->data.id == id) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

// Đếm số câu hỏi trong danh sách
int demSoCauHoi(PTRCH first) {
    int count = 0;
    PTRCH p = first;
    while (p != nullptr) {
        count++;
        p = p->next;
    }
    return count;
}

// ============================================
// HIỂN THỊ
// ============================================

// In danh sách câu hỏi
void inDanhSachCauHoi(PTRCH first, const char* mamh) {
    clearScreen();
    
    cout << "\n";
    cout << "=========================================================\n";
    cout << "         DANH SACH CAU HOI MON: " << mamh << "\n";
    cout << "=========================================================\n\n";
    
    if (first == nullptr) {
        cout << "  >> Chua co cau hoi nao!\n\n";
        return;
    }
    
    int stt = 1;
    PTRCH p = first;
    
    while (p != nullptr) {
        cout << "Cau " << stt << " (ID: " << p->data.id << "):\n";
        cout << "  Noi dung: " << p->data.noidung << "\n";
        cout << "    A. " << p->data.A << "\n";
        cout << "    B. " << p->data.B << "\n";
        cout << "    C. " << p->data.C << "\n";
        cout << "    D. " << p->data.D << "\n";
        cout << "  Dap an dung: " << p->data.dapan << "\n";
        cout << "---------------------------------------------------------\n";
        
        stt++;
        p = p->next;
    }
    
    cout << "\n  >> Tong so cau hoi: " << stt - 1 << "\n\n";
}