#include "Structures.h"

// ============================================
// KHỞI TẠO VÀ GIẢI PHÓNG BỘ NHỚ
// ============================================

// Khởi tạo danh sách lớp rỗng
void initDSLop(DS_Lop& dslop) {
    dslop.n = 0;
    for (int i = 0; i < MAX_LOP; i++) {
        dslop.nodes[i] = nullptr;
    }
}

// Giải phóng danh sách điểm thi của sinh viên
void freeDanhSachDiem(PTRDiemThi& first) {
    PTRDiemThi p = first;
    while (p != nullptr) {
        PTRDiemThi temp = p;
        p = p->next;
        delete temp;
    }
    first = nullptr;
}

// Giải phóng danh sách sinh viên
void freeDanhSachSV(PTRSV& first) {
    PTRSV p = first;
    while (p != nullptr) {
        PTRSV temp = p;
        p = p->next;
        
        // Giải phóng danh sách điểm thi của sinh viên
        freeDanhSachDiem(temp->data.ds_diemthi);
        
        delete temp;
    }
    first = nullptr;
}

// Giải phóng toàn bộ danh sách lớp
void freeDSLop(DS_Lop& dslop) {
    for (int i = 0; i < dslop.n; i++) {
        if (dslop.nodes[i] != nullptr) {
            // Giải phóng danh sách sinh viên
            freeDanhSachSV(dslop.nodes[i]->FirstSV);
            
            // Giải phóng lớp
            delete dslop.nodes[i];
            dslop.nodes[i] = nullptr;
        }
    }
    dslop.n = 0;
}

// ============================================
// QUẢN LÝ LỚP
// ============================================

// Thêm lớp vào danh sách
bool themLop(DS_Lop& dslop, Lop lop) {
    // Kiểm tra đầy
    if (dslop.n >= MAX_LOP) {
        return false;
    }
    
    // Kiểm tra trùng mã lớp
    for (int i = 0; i < dslop.n; i++) {
        if (strcmp(dslop.nodes[i]->malop, lop.malop) == 0) {
            return false;
        }
    }
    
    // Tạo lớp mới
    Lop* newLop = new Lop;
    strcpy(newLop->malop, lop.malop);
    strcpy(newLop->tenlop, lop.tenlop);
    newLop->FirstSV = nullptr;
    
    // Thêm vào mảng
    dslop.nodes[dslop.n] = newLop;
    dslop.n++;
    
    return true;
}

// Tìm lớp theo mã lớp (trả về index)
int timLop(DS_Lop& dslop, const char* malop) {
    for (int i = 0; i < dslop.n; i++) {
        if (strcmp(dslop.nodes[i]->malop, malop) == 0) {
            return i;
        }
    }
    return -1;
}

// Xóa lớp
bool xoaLop(DS_Lop& dslop, const char* malop) {
    int index = timLop(dslop, malop);
    if (index == -1) return false;
    
    // Giải phóng danh sách sinh viên
    freeDanhSachSV(dslop.nodes[index]->FirstSV);
    
    // Giải phóng lớp
    delete dslop.nodes[index];
    
    // Dịch các phần tử về trước
    for (int i = index; i < dslop.n - 1; i++) {
        dslop.nodes[i] = dslop.nodes[i + 1];
    }
    
    dslop.nodes[dslop.n - 1] = nullptr;
    dslop.n--;
    
    return true;
}

// Sửa tên lớp
bool suaLop(DS_Lop& dslop, const char* malop, const char* tenMoi) {
    int index = timLop(dslop, malop);
    if (index == -1) return false;
    
    strcpy(dslop.nodes[index]->tenlop, tenMoi);
    return true;
}

// In danh sách lớp
void inDanhSachLop(DS_Lop& dslop) {
    clearScreen();
    
    cout << "\n";
    cout << "=============================================================\n";
    cout << "                    DANH SACH LOP\n";
    cout << "=============================================================\n";
    
    if (dslop.n == 0) {
        cout << "\n  >> Chua co lop nao!\n\n";
        return;
    }
    
    cout << left << setw(5) << "STT" 
         << setw(18) << "Ma Lop" 
         << setw(35) << "Ten Lop"
         << setw(10) << "So SV" << endl;
    cout << "-------------------------------------------------------------\n";
    
    for (int i = 0; i < dslop.n; i++) {
        int soSV = demSinhVienTrongLop(dslop.nodes[i]->FirstSV);
        
        cout << left << setw(5) << (i + 1)
             << setw(18) << dslop.nodes[i]->malop
             << setw(35) << dslop.nodes[i]->tenlop
             << setw(10) << soSV << endl;
    }
    
    cout << "=============================================================\n";
    cout << "  >> Tong so lop: " << dslop.n << "\n\n";
}

// ============================================
// QUẢN LÝ SINH VIÊN
// ============================================

// Thêm sinh viên vào lớp
bool themSinhVien(DS_Lop& dslop, int indexLop, SinhVien sv) {
    // Kiểm tra index hợp lệ
    if (indexLop < 0 || indexLop >= dslop.n) {
        return false;
    }
    
    // Kiểm tra trùng mã sinh viên trong toàn hệ thống
    int tempIndex = -1;
    if (timSinhVien(dslop, sv.masv, tempIndex) != nullptr) {
        return false;
    }
    
    // Tạo node mới
    PTRSV newNode = new NodeSV;
    newNode->data = sv;
    newNode->data.ds_diemthi = nullptr;
    newNode->next = dslop.nodes[indexLop]->FirstSV;
    
    // Thêm vào đầu danh sách
    dslop.nodes[indexLop]->FirstSV = newNode;
    
    return true;
}

// Tìm sinh viên trong 1 lớp cụ thể
PTRSV timSinhVienTrongLop(PTRSV first, const char* masv) {
    PTRSV p = first;
    while (p != nullptr) {
        if (strcmp(p->data.masv, masv) == 0) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

// Tìm sinh viên trong toàn bộ hệ thống
PTRSV timSinhVien(DS_Lop& dslop, const char* masv, int& indexLop) {
    for (int i = 0; i < dslop.n; i++) {
        PTRSV sv = timSinhVienTrongLop(dslop.nodes[i]->FirstSV, masv);
        if (sv != nullptr) {
            indexLop = i;
            return sv;
        }
    }
    indexLop = -1;
    return nullptr;
}

// Xóa sinh viên
bool xoaSinhVien(DS_Lop& dslop, int indexLop, const char* masv) {
    if (indexLop < 0 || indexLop >= dslop.n) {
        return false;
    }
    
    PTRSV first = dslop.nodes[indexLop]->FirstSV;
    
    // Trường hợp xóa node đầu
    if (first != nullptr && strcmp(first->data.masv, masv) == 0) {
        PTRSV temp = first;
        dslop.nodes[indexLop]->FirstSV = first->next;
        
        // Giải phóng điểm thi
        freeDanhSachDiem(temp->data.ds_diemthi);
        delete temp;
        
        return true;
    }
    
    // Tìm node trước node cần xóa
    PTRSV p = first;
    while (p != nullptr && p->next != nullptr) {
        if (strcmp(p->next->data.masv, masv) == 0) {
            PTRSV temp = p->next;
            p->next = temp->next;
            
            // Giải phóng điểm thi
            freeDanhSachDiem(temp->data.ds_diemthi);
            delete temp;
            
            return true;
        }
        p = p->next;
    }
    
    return false;
}

// Sửa thông tin sinh viên
bool suaSinhVien(DS_Lop& dslop, const char* masv, SinhVien svMoi) {
    int indexLop = -1;
    PTRSV sv = timSinhVien(dslop, masv, indexLop);
    
    if (sv == nullptr) return false;
    
    // Giữ nguyên mã sinh viên và danh sách điểm
    strcpy(sv->data.ho, svMoi.ho);
    strcpy(sv->data.ten, svMoi.ten);
    strcpy(sv->data.phai, svMoi.phai);
    strcpy(sv->data.password, svMoi.password);
    
    return true;
}

// Đếm số sinh viên trong lớp
int demSinhVienTrongLop(PTRSV first) {
    int count = 0;
    PTRSV p = first;
    while (p != nullptr) {
        count++;
        p = p->next;
    }
    return count;
}

// In danh sách sinh viên của lớp
void inDanhSachSinhVien(Lop* lop) {
    clearScreen();
    
    cout << "\n";
    cout << "=============================================================\n";
    cout << "        DANH SACH SINH VIEN LOP: " << lop->tenlop << "\n";
    cout << "=============================================================\n";
    
    if (lop->FirstSV == nullptr) {
        cout << "\n  >> Lop chua co sinh vien nao!\n\n";
        return;
    }
    
    cout << left << setw(5) << "STT" 
         << setw(15) << "MASV" 
         << setw(25) << "Ho"
         << setw(10) << "Ten"
         << setw(8) << "Phai" << endl;
    cout << "-------------------------------------------------------------\n";
    
    int stt = 1;
    PTRSV p = lop->FirstSV;
    
    while (p != nullptr) {
        cout << left << setw(5) << stt
             << setw(15) << p->data.masv
             << setw(25) << p->data.ho
             << setw(10) << p->data.ten
             << setw(8) << p->data.phai << endl;
        
        stt++;
        p = p->next;
    }
    
    cout << "=============================================================\n";
    cout << "  >> Tong so sinh vien: " << (stt - 1) << "\n\n";
}

// ============================================
// QUẢN LÝ ĐIỂM THI
// ============================================

// Thêm hoặc cập nhật điểm thi
bool themDiemThi(PTRSV sv, DiemThi dt) {
    if (sv == nullptr) return false;
    
    // Kiểm tra đã có điểm môn này chưa
    PTRDiemThi p = sv->data.ds_diemthi;
    while (p != nullptr) {
        if (strcmp(p->data.mamh, dt.mamh) == 0) {
            // Cập nhật điểm
            p->data.diem = dt.diem;
            return true;
        }
        p = p->next;
    }
    
    // Chưa có -> thêm mới
    PTRDiemThi newNode = new NodeDiem;
    newNode->data = dt;
    newNode->next = sv->data.ds_diemthi;
    sv->data.ds_diemthi = newNode;
    
    return true;
}

// Tìm điểm thi theo môn học
PTRDiemThi timDiemThi(PTRSV sv, const char* mamh) {
    if (sv == nullptr) return nullptr;
    
    PTRDiemThi p = sv->data.ds_diemthi;
    while (p != nullptr) {
        if (strcmp(p->data.mamh, mamh) == 0) {
            return p;
        }
        p = p->next;
    }
    
    return nullptr;
}