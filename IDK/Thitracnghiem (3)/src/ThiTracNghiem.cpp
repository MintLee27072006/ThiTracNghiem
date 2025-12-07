#include "Structures.h"

// ============================================
// KIỂM TRA ĐIỀU KIỆN THI
// ============================================

// Kiểm tra môn học có đủ điều kiện thi không
bool kiemTraDieuKienThi(PTRMH treeMH, const char* mamh, int soCauHoi) {
    // Tìm môn học
    PTRMH monHoc = timMonHoc(treeMH, mamh);
    if (monHoc == nullptr) {
        return false;
    }
    
    // Kiểm tra số câu hỏi
    int tongSoCauHoi = demSoCauHoi(monHoc->data.FirstCHT);
    if (tongSoCauHoi < soCauHoi) {
        return false;
    }
    
    return true;
}

// ============================================
// RANDOM CÂU HỎI (KHÔNG TRÙNG)
// ============================================

// Lấy ngẫu nhiên N câu hỏi từ danh sách
PTRCH* layNgauNhienCauHoi(PTRCH first, int soCauHoi, int& soLay) {
    // Đếm tổng số câu hỏi
    int tongSo = demSoCauHoi(first);
    if (tongSo < soCauHoi) {
        soCauHoi = tongSo;
    }
    
    soLay = soCauHoi;
    
    // Tạo mảng chứa tất cả câu hỏi
    PTRCH* allCauHoi = new PTRCH[tongSo];
    PTRCH p = first;
    int index = 0;
    
    while (p != nullptr) {
        allCauHoi[index] = p;
        index++;
        p = p->next;
    }
    
    // Thuật toán Fisher-Yates shuffle để random không trùng
    for (int i = tongSo - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        
        // Swap
        PTRCH temp = allCauHoi[i];
        allCauHoi[i] = allCauHoi[j];
        allCauHoi[j] = temp;
    }
    
    // Lấy N câu đầu tiên
    PTRCH* result = new PTRCH[soCauHoi];
    for (int i = 0; i < soCauHoi; i++) {
        result[i] = allCauHoi[i];
    }
    
    delete[] allCauHoi;
    return result;
}

// ============================================
// TÍNH ĐIỂM
// ============================================

// Tính điểm dựa trên đáp án sinh viên
float tinhDiem(char* dapAnSV, PTRCH* dsCauHoi, int soCau) {
    if (soCau == 0) return 0.0;
    
    int soCauDung = 0;
    
    for (int i = 0; i < soCau; i++) {
        if (dapAnSV[i] == dsCauHoi[i]->data.dapan) {
            soCauDung++;
        }
    }
    
    // Công thức: điểm = (số câu đúng / tổng số câu) * 10
    float diem = (float)soCauDung / soCau * 10.0;
    
    // Làm tròn 1 số thập phân
    diem = round(diem * 10) / 10.0;
    
    return diem;
}

// Làm tròn điểm 1 số thập phân
float lamTronDiem(float diem) {
    return round(diem * 10) / 10.0;
}

// ============================================
// THI TRẮC NGHIỆM
// ============================================

// Thực hiện thi trắc nghiệm
void thucHienThiTracNghiem(PTRMH treeMH, DS_Lop& dslop, CurrentUser& user) {
    clearScreen();
    
    cout << "\n";
    cout << "=============================================================\n";
    cout << "                   THI TRAC NGHIEM\n";
    cout << "=============================================================\n\n";
    
    // Lấy thông tin sinh viên
    int indexLop = user.indexLop;
    PTRSV sv = timSinhVienTrongLop(dslop.nodes[indexLop]->FirstSV, user.username);
    
    if (sv == nullptr) {
        cout << "  >> Loi: Khong tim thay sinh vien!\n\n";
        waitForEnter();
        return;
    }
    
    // Nhập mã môn học
    char mamh[MAX_LEN_MA];
    cout << "  Nhap ma mon hoc: ";
    cin.getline(mamh, MAX_LEN_MA);
    
    // Kiểm tra môn học tồn tại
    PTRMH monHoc = timMonHoc(treeMH, mamh);
    if (monHoc == nullptr) {
        cout << "\n  >> Mon hoc khong ton tai!\n\n";
        waitForEnter();
        return;
    }
    
    // Kiểm tra đã thi chưa
    PTRDiemThi diemCu = timDiemThi(sv, mamh);
    if (diemCu != nullptr) {
        cout << "\n  >> Ban da thi mon nay roi! (Diem: " << diemCu->data.diem << ")\n";
        cout << "  >> Chi duoc thi 1 lan duy nhat.\n\n";
        waitForEnter();
        return;
    }
    
    int tongSoCauHoi = demSoCauHoi(monHoc->data.FirstCHT);
    
    if (tongSoCauHoi == 0) {
        cout << "\n  >> Mon hoc chua co cau hoi nao!\n\n";
        waitForEnter();
        return;
    }
    
    cout << "  >> Mon hoc: " << monHoc->data.tenmh << endl;
    cout << "  >> Tong so cau hoi: " << tongSoCauHoi << endl;
    
    // Nhập số câu hỏi thi
    int soCauHoi;
    cout << "\n  Nhap so cau hoi thi (1-" << tongSoCauHoi << "): ";
    cin >> soCauHoi;
    cin.ignore();
    
    if (soCauHoi <= 0 || soCauHoi > tongSoCauHoi) {
        cout << "\n  >> So cau hoi khong hop le!\n\n";
        waitForEnter();
        return;
    }
    
    // Nhập thời gian thi
    int soPhut;
    cout << "  Nhap thoi gian thi (phut): ";
    cin >> soPhut;
    cin.ignore();
    
    if (soPhut <= 0) {
        cout << "\n  >> Thoi gian khong hop le!\n\n";
        waitForEnter();
        return;
    }
    
    // Xác nhận bắt đầu thi
    cout << "\n  >> Ban co chac chan muon bat dau thi? (Y/N): ";
    char confirm;
    cin >> confirm;
    cin.ignore();
    
    if (confirm != 'Y' && confirm != 'y') {
        cout << "\n  >> Da huy thi!\n\n";
        waitForEnter();
        return;
    }
    
    // Random câu hỏi
    int soLay = 0;
    PTRCH* dsCauHoi = layNgauNhienCauHoi(monHoc->data.FirstCHT, soCauHoi, soLay);
    
    if (soLay == 0) {
        cout << "\n  >> Loi khi lay cau hoi!\n\n";
        delete[] dsCauHoi;
        waitForEnter();
        return;
    }
    
    // Tạo mảng lưu đáp án sinh viên
    char* dapAnSV = new char[soLay];
    for (int i = 0; i < soLay; i++) {
        dapAnSV[i] = ' '; // Chưa chọn
    }
    
    // Bắt đầu thi
    time_t thoiGianBatDau = time(nullptr);
    time_t thoiGianKetThuc = thoiGianBatDau + soPhut * 60;
    
    clearScreen();
    
    cout << "\n";
    cout << "=============================================================\n";
    cout << "                BẮT ĐẦU THI - " << monHoc->data.tenmh << "\n";
    cout << "=============================================================\n";
    cout << "  Thoi gian: " << soPhut << " phut\n";
    cout << "  So cau hoi: " << soLay << " cau\n";
    cout << "=============================================================\n\n";
    
    // Làm bài
    for (int i = 0; i < soLay; i++) {
        // Kiểm tra hết giờ
        time_t thoiGianHienTai = time(nullptr);
        if (thoiGianHienTai >= thoiGianKetThuc) {
            cout << "\n\n  >> HET GIO! Bai thi tu dong nop.\n\n";
            break;
        }
        
        int phutConLai = (thoiGianKetThuc - thoiGianHienTai) / 60;
        int giayConLai = (thoiGianKetThuc - thoiGianHienTai) % 60;
        
        cout << "-------------------------------------------------------------\n";
        cout << "Cau " << (i + 1) << "/" << soLay << " (Thoi gian con lai: " 
             << phutConLai << ":" << (giayConLai < 10 ? "0" : "") << giayConLai << ")\n";
        cout << "-------------------------------------------------------------\n";
        cout << dsCauHoi[i]->data.noidung << endl;
        cout << "  A. " << dsCauHoi[i]->data.A << endl;
        cout << "  B. " << dsCauHoi[i]->data.B << endl;
        cout << "  C. " << dsCauHoi[i]->data.C << endl;
        cout << "  D. " << dsCauHoi[i]->data.D << endl;
        
        // Nhập đáp án
        char dapAn;
        do {
            cout << "\n  Chon dap an (A/B/C/D): ";
            cin >> dapAn;
            cin.ignore();
            
            dapAn = toupper(dapAn);
            
            if (dapAn != 'A' && dapAn != 'B' && dapAn != 'C' && dapAn != 'D') {
                cout << "  >> Dap an khong hop le! Vui long chon A, B, C hoac D.\n";
            }
        } while (dapAn != 'A' && dapAn != 'B' && dapAn != 'C' && dapAn != 'D');
        
        dapAnSV[i] = dapAn;
        
        cout << "\n";
    }
    
    // Tính điểm
    float diem = tinhDiem(dapAnSV, dsCauHoi, soLay);
    
    // Lưu điểm
    DiemThi dt;
    strcpy(dt.mamh, mamh);
    dt.diem = diem;
    themDiemThi(sv, dt);
    
    // Hiển thị kết quả
    clearScreen();
    
    cout << "\n";
    cout << "=============================================================\n";
    cout << "                   KET QUA THI\n";
    cout << "=============================================================\n";
    cout << "  Sinh vien: " << sv->data.ho << " " << sv->data.ten << endl;
    cout << "  MASV: " << sv->data.masv << endl;
    cout << "  Mon hoc: " << monHoc->data.tenmh << endl;
    cout << "  So cau hoi: " << soLay << endl;
    
    int soCauDung = 0;
    for (int i = 0; i < soLay; i++) {
        if (dapAnSV[i] == dsCauHoi[i]->data.dapan) {
            soCauDung++;
        }
    }
    
    cout << "  So cau dung: " << soCauDung << "/" << soLay << endl;
    cout << "\n  ==> DIEM: " << fixed << setprecision(1) << diem << endl;
    cout << "=============================================================\n\n";
    
    // Giải phóng bộ nhớ
    delete[] dsCauHoi;
    delete[] dapAnSV;
    
    waitForEnter();
}

// ============================================
// IN CHI TIẾT BÀI THI
// ============================================

// In chi tiết bài thi của sinh viên
void inChiTietBaiThi(PTRSV sv, const char* mamh, PTRMH treeMH) {
    clearScreen();
    
    cout << "\n";
    cout << "=============================================================\n";
    cout << "              CHI TIET BAI THI\n";
    cout << "=============================================================\n";
    
    // Kiểm tra sinh viên có thi môn này chưa
    PTRDiemThi diem = timDiemThi(sv, mamh);
    if (diem == nullptr) {
        cout << "\n  >> Sinh vien chua thi mon nay!\n\n";
        waitForEnter();
        return;
    }
    
    cout << "  Sinh vien: " << sv->data.ho << " " << sv->data.ten << endl;
    cout << "  MASV: " << sv->data.masv << endl;
    cout << "  Diem: " << fixed << setprecision(1) << diem->data.diem << endl;
    cout << "=============================================================\n\n";
    
    cout << "  >> Khong luu tru chi tiet cau tra loi cua sinh vien.\n";
    cout << "  >> Chi hien thi diem tong ket.\n\n";
    
    waitForEnter();
}

// ============================================
// IN BẢNG ĐIỂM LỚP
// ============================================

// In bảng điểm của lớp theo môn học
void inBangDiemLop(DS_Lop& dslop, int indexLop, const char* mamh, PTRMH treeMH) {
    clearScreen();
    
    if (indexLop < 0 || indexLop >= dslop.n) {
        cout << "\n  >> Lop khong ton tai!\n\n";
        waitForEnter();
        return;
    }
    
    Lop* lop = dslop.nodes[indexLop];
    
    // Kiểm tra môn học
    PTRMH monHoc = timMonHoc(treeMH, mamh);
    if (monHoc == nullptr) {
        cout << "\n  >> Mon hoc khong ton tai!\n\n";
        waitForEnter();
        return;
    }
    
    cout << "\n";
    cout << "=============================================================\n";
    cout << "                  BANG DIEM TRAC NGHIEM\n";
    cout << "=============================================================\n";
    cout << "  Lop: " << lop->tenlop << endl;
    cout << "  Mon hoc: " << monHoc->data.tenmh << " (" << mamh << ")\n";
    cout << "=============================================================\n\n";
    
    if (lop->FirstSV == nullptr) {
        cout << "  >> Lop chua co sinh vien!\n\n";
        waitForEnter();
        return;
    }
    
    cout << left << setw(5) << "STT"
         << setw(15) << "MASV"
         << setw(25) << "Ho"
         << setw(10) << "Ten"
         << setw(10) << "Diem" << endl;
    cout << "-------------------------------------------------------------\n";
    
    int stt = 1;
    PTRSV sv = lop->FirstSV;
    
    while (sv != nullptr) {
        cout << left << setw(5) << stt
             << setw(15) << sv->data.masv
             << setw(25) << sv->data.ho
             << setw(10) << sv->data.ten;
        
        // Kiểm tra có điểm không
        PTRDiemThi diem = timDiemThi(sv, mamh);
        if (diem != nullptr) {
            cout << fixed << setprecision(1) << diem->data.diem;
        } else {
            cout << "Chua thi";
        }
        
        cout << endl;
        
        stt++;
        sv = sv->next;
    }
    
    cout << "=============================================================\n\n";
    
    waitForEnter();
}