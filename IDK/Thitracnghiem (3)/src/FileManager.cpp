#include "Structures.h"

// ============================================
// LƯU/ĐỌC CÂU HỎI
// ============================================

// Lưu danh sách câu hỏi vào file
bool luuCauHoi(const char* filename, PTRCH first) {
    ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    // Đếm số câu hỏi
    int soCauHoi = demSoCauHoi(first);
    file << soCauHoi << endl;
    
    // Lưu từng câu hỏi
    PTRCH p = first;
    while (p != nullptr) {
        file << p->data.id << endl;
        file << p->data.noidung << endl;
        file << p->data.A << endl;
        file << p->data.B << endl;
        file << p->data.C << endl;
        file << p->data.D << endl;
        file << p->data.dapan << endl;
        
        p = p->next;
    }
    
    file.close();
    return true;
}

// Đọc danh sách câu hỏi từ file
bool docCauHoi(const char* filename, PTRCH& first) {
    ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    int soCauHoi;
    file >> soCauHoi;
    file.ignore();
    
    for (int i = 0; i < soCauHoi; i++) {
        CauHoi ch;
        
        file >> ch.id;
        file.ignore();
        file.getline(ch.noidung, MAX_LEN_NOIDUNG);
        file.getline(ch.A, MAX_LEN_DAPAN);
        file.getline(ch.B, MAX_LEN_DAPAN);
        file.getline(ch.C, MAX_LEN_DAPAN);
        file.getline(ch.D, MAX_LEN_DAPAN);
        file >> ch.dapan;
        file.ignore();
        
        themCauHoi(first, ch);
    }
    
    file.close();
    return true;
}

// ============================================
// LƯU/ĐỌC MÔN HỌC
// ============================================

// Lưu cây AVL theo thứ tự inorder
void luuMonHocInOrder(ofstream& file, PTRMH root) {
    if (root == nullptr) return;
    
    // Duyệt trái
    luuMonHocInOrder(file, root->left);
    
    // Lưu node hiện tại
    file << root->data.mamh << endl;
    file << root->data.tenmh << endl;
    
    // Lưu câu hỏi của môn học
    int soCauHoi = demSoCauHoi(root->data.FirstCHT);
    file << soCauHoi << endl;
    
    PTRCH p = root->data.FirstCHT;
    while (p != nullptr) {
        file << p->data.id << endl;
        file << p->data.noidung << endl;
        file << p->data.A << endl;
        file << p->data.B << endl;
        file << p->data.C << endl;
        file << p->data.D << endl;
        file << p->data.dapan << endl;
        
        p = p->next;
    }
    
    // Duyệt phải
    luuMonHocInOrder(file, root->right);
}

// Lưu cây môn học vào file
bool luuMonHoc(const char* filename, PTRMH root) {
    ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    // Đếm số môn học
    int soMonHoc = demSoMonHoc(root);
    file << soMonHoc << endl;
    
    // Lưu theo thứ tự inorder
    luuMonHocInOrder(file, root);
    
    file.close();
    return true;
}

// Đọc cây môn học từ file
bool docMonHoc(const char* filename, PTRMH& root) {
    ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    int soMonHoc;
    file >> soMonHoc;
    file.ignore();
    
    for (int i = 0; i < soMonHoc; i++) {
        MonHoc mh;
        
        file.getline(mh.mamh, MAX_LEN_MA);
        file.getline(mh.tenmh, MAX_LEN_TEN);
        
        mh.FirstCHT = nullptr;
        mh.height = 1;
        
        // Đọc câu hỏi
        int soCauHoi;
        file >> soCauHoi;
        file.ignore();
        
        for (int j = 0; j < soCauHoi; j++) {
            CauHoi ch;
            
            file >> ch.id;
            file.ignore();
            file.getline(ch.noidung, MAX_LEN_NOIDUNG);
            file.getline(ch.A, MAX_LEN_DAPAN);
            file.getline(ch.B, MAX_LEN_DAPAN);
            file.getline(ch.C, MAX_LEN_DAPAN);
            file.getline(ch.D, MAX_LEN_DAPAN);
            file >> ch.dapan;
            file.ignore();
            
            themCauHoi(mh.FirstCHT, ch);
        }
        
        // Thêm môn học vào cây
        root = insertMonHoc(root, mh);
    }
    
    file.close();
    return true;
}

// ============================================
// LƯU/ĐỌC LỚP
// ============================================

// Lưu danh sách lớp vào file
bool luuLop(const char* filename, DS_Lop& dslop) {
    ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    // Lưu số lượng lớp
    file << dslop.n << endl;
    
    // Lưu từng lớp
    for (int i = 0; i < dslop.n; i++) {
        file << dslop.nodes[i]->malop << endl;
        file << dslop.nodes[i]->tenlop << endl;
        
        // Đếm số sinh viên
        int soSV = demSinhVienTrongLop(dslop.nodes[i]->FirstSV);
        file << soSV << endl;
        
        // Lưu từng sinh viên
        PTRSV sv = dslop.nodes[i]->FirstSV;
        while (sv != nullptr) {
            file << sv->data.masv << endl;
            file << sv->data.ho << endl;
            file << sv->data.ten << endl;
            file << sv->data.phai << endl;
            file << sv->data.password << endl;
            
            // Đếm số điểm thi
            int soDiem = 0;
            PTRDiemThi diem = sv->data.ds_diemthi;
            while (diem != nullptr) {
                soDiem++;
                diem = diem->next;
            }
            
            file << soDiem << endl;
            
            // Lưu từng điểm thi
            diem = sv->data.ds_diemthi;
            while (diem != nullptr) {
                file << diem->data.mamh << endl;
                file << diem->data.diem << endl;
                
                diem = diem->next;
            }
            
            sv = sv->next;
        }
    }
    
    file.close();
    return true;
}

// Đọc danh sách lớp từ file
bool docLop(const char* filename, DS_Lop& dslop) {
    ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    int soLop;
    file >> soLop;
    file.ignore();
    
    for (int i = 0; i < soLop; i++) {
        Lop lop;
        
        file.getline(lop.malop, MAX_LEN_MA);
        file.getline(lop.tenlop, MAX_LEN_TEN);
        lop.FirstSV = nullptr;
        
        int soSV;
        file >> soSV;
        file.ignore();
        
        // Thêm lớp
        themLop(dslop, lop);
        int indexLop = timLop(dslop, lop.malop);
        
        // Đọc từng sinh viên
        for (int j = 0; j < soSV; j++) {
            SinhVien sv;
            
            file.getline(sv.masv, MAX_LEN_MA);
            file.getline(sv.ho, MAX_LEN_TEN);
            file.getline(sv.ten, MAX_LEN_MA);
            file.getline(sv.phai, 4);
            file.getline(sv.password, MAX_LEN_PASSWORD);
            
            sv.ds_diemthi = nullptr;
            
            int soDiem;
            file >> soDiem;
            file.ignore();
            
            // Thêm sinh viên
            themSinhVien(dslop, indexLop, sv);
            
            // Tìm sinh viên vừa thêm
            PTRSV svMoi = timSinhVienTrongLop(dslop.nodes[indexLop]->FirstSV, sv.masv);
            
            // Đọc từng điểm thi
            for (int k = 0; k < soDiem; k++) {
                DiemThi dt;
                
                file.getline(dt.mamh, MAX_LEN_MA);
                file >> dt.diem;
                file.ignore();
                
                themDiemThi(svMoi, dt);
            }
        }
    }
    
    file.close();
    return true;
}

// ============================================
// LƯU/ĐỌC TẤT CẢ DỮ LIỆU
// ============================================

// Lưu tất cả dữ liệu vào file
void luuTatCaDuLieu(PTRMH treeMH, DS_Lop& dslop) {
    luuMonHoc("monhoc.txt", treeMH);
    luuLop("lop.txt", dslop);
    
    cout << "\n  >> Da luu du lieu thanh cong!\n";
}

// Đọc tất cả dữ liệu từ file
void docTatCaDuLieu(PTRMH& treeMH, DS_Lop& dslop) {
    docMonHoc("monhoc.txt", treeMH);
    docLop("lop.txt", dslop);
}