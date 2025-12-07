#include "Structures.h"

// ============================================
// MENU QUẢN LÝ LỚP
// ============================================

void menuQuanLyLop(DS_Lop& dslop) {
    const char* options[] = {
        "1. Them lop",
        "2. Xoa lop",
        "3. Sua ten lop",
        "4. Xem danh sach lop",
        "5. Quay lai"
    };
    
    while (true) {
        int choice = menuWithArrow(options, 5, "QUAN LY LOP");
        
        if (choice == -1 || choice == 4) break;
        
        clearScreen();
        
        if (choice == 0) {
            cout << "\n========== THEM LOP ==========\n\n";
            Lop lop;
            cout << "  Nhap ma lop: ";
            cin.getline(lop.malop, MAX_LEN_MA);
            inHoaChuoi(lop.malop);
            
            if (timLop(dslop, lop.malop) != -1) {
                cout << "\n  >> Ma lop da ton tai!\n";
                cout << "\nNhan Enter de tiep tuc...";
                cin.get();
                continue;
            }
            
            cout << "  Nhap ten lop: ";
            cin.getline(lop.tenlop, MAX_LEN_TEN);
            chuanHoaChuoi(lop.tenlop);
            
            if (themLop(dslop, lop)) {
                cout << "\n  >> Them lop thanh cong!\n";
            } else {
                cout << "\n  >> Them lop that bai!\n";
            }
            cout << "\nNhan Enter de tiep tuc...";
            cin.get();
        }
        else if (choice == 1) {
            cout << "\n========== XOA LOP ==========\n\n";
            char malop[MAX_LEN_MA];
            cout << "  Nhap ma lop can xoa: ";
            cin.getline(malop, MAX_LEN_MA);
            inHoaChuoi(malop);
            
            int index = timLop(dslop, malop);
            if (index == -1) {
                cout << "\n  >> Khong tim thay lop!\n";
                cout << "\nNhan Enter de tiep tuc...";
                cin.get();
                continue;
            }
            
            int soSV = demSinhVienTrongLop(dslop.nodes[index]->FirstSV);
            if (soSV > 0) {
                cout << "\n  >> Lop co " << soSV << " sinh vien!\n";
                cout << "  Ban co chac chan muon xoa? (Y/N): ";
                char confirm;
                cin >> confirm;
                cin.ignore();
                
                if (confirm != 'Y' && confirm != 'y') {
                    cout << "\n  >> Da huy xoa lop!\n";
                    cout << "\nNhan Enter de tiep tuc...";
                    cin.get();
                    continue;
                }
            }
            
            if (xoaLop(dslop, malop)) {
                cout << "\n  >> Xoa lop thanh cong!\n";
            } else {
                cout << "\n  >> Xoa lop that bai!\n";
            }
            cout << "\nNhan Enter de tiep tuc...";
            cin.get();
        }
        else if (choice == 2) {
            cout << "\n========== SUA TEN LOP ==========\n\n";
            char malop[MAX_LEN_MA];
            cout << "  Nhap ma lop can sua: ";
            cin.getline(malop, MAX_LEN_MA);
            inHoaChuoi(malop);
            
            int index = timLop(dslop, malop);
            if (index == -1) {
                cout << "\n  >> Khong tim thay lop!\n";
                cout << "\nNhan Enter de tiep tuc...";
                cin.get();
                continue;
            }
            
            cout << "  Ten lop hien tai: " << dslop.nodes[index]->tenlop << endl;
            char tenMoi[MAX_LEN_TEN];
            cout << "  Nhap ten moi: ";
            cin.getline(tenMoi, MAX_LEN_TEN);
            chuanHoaChuoi(tenMoi);
            
            if (suaLop(dslop, malop, tenMoi)) {
                cout << "\n  >> Sua ten lop thanh cong!\n";
            } else {
                cout << "\n  >> Sua ten lop that bai!\n";
            }
            cout << "\nNhan Enter de tiep tuc...";
            cin.get();
        }
        else if (choice == 3) {
            inDanhSachLop(dslop);
            cout << "\nNhan Enter de tiep tuc...";
            cin.get();
        }
    }
}

// ============================================
// MENU QUẢN LÝ SINH VIÊN
// ============================================

void menuQuanLySinhVien(DS_Lop& dslop) {
    const char* options[] = {
        "1. Them sinh vien vao lop",
        "2. Xoa sinh vien",
        "3. Sua thong tin sinh vien",
        "4. Xem danh sach sinh vien theo lop",
        "5. Quay lai"
    };
    
    while (true) {
        int choice = menuWithArrow(options, 5, "QUAN LY SINH VIEN");
        
        if (choice == -1 || choice == 4) break;
        
        clearScreen();
        
        if (choice == 0) {
            cout << "\n========== THEM SINH VIEN ==========\n\n";
            char malop[MAX_LEN_MA];
            cout << "  Nhap ma lop: ";
            cin.getline(malop, MAX_LEN_MA);
            inHoaChuoi(malop);
            
            int indexLop = timLop(dslop, malop);
            if (indexLop == -1) {
                cout << "\n  >> Khong tim thay lop!\n";
                cout << "\nNhan Enter de tiep tuc...";
                cin.get();
                continue;
            }
            
            SinhVien sv;
            cout << "  Nhap ma sinh vien: ";
            cin.getline(sv.masv, MAX_LEN_MA);
            inHoaChuoi(sv.masv);
            
            int temp = -1;
            if (timSinhVien(dslop, sv.masv, temp) != nullptr) {
                cout << "\n  >> Ma sinh vien da ton tai!\n";
                cout << "\nNhan Enter de tiep tuc...";
                cin.get();
                continue;
            }
            
            cout << "  Nhap ho: ";
            cin.getline(sv.ho, MAX_LEN_TEN);
            vietHoaTenRieng(sv.ho);
            
            cout << "  Nhap ten: ";
            cin.getline(sv.ten, MAX_LEN_MA);
            vietHoaTenRieng(sv.ten);
            
            cout << "  Nhap phai (Nam/Nu): ";
            cin.getline(sv.phai, 4);
            vietHoaTenRieng(sv.phai);
            
            taoMatKhauMacDinh(sv.masv, sv.password);
            
            if (themSinhVien(dslop, indexLop, sv)) {
                cout << "\n  >> Them sinh vien thanh cong!\n";
                cout << "  >> Mat khau mac dinh: " << sv.password << endl;
            } else {
                cout << "\n  >> Them sinh vien that bai!\n";
            }
            cout << "\nNhan Enter de tiep tuc...";
            cin.get();
        }
        else if (choice == 1) {
            cout << "\n========== XOA SINH VIEN ==========\n\n";
            char masv[MAX_LEN_MA];
            cout << "  Nhap ma sinh vien can xoa: ";
            cin.getline(masv, MAX_LEN_MA);
            inHoaChuoi(masv);
            
            int indexLop = -1;
            PTRSV sv = timSinhVien(dslop, masv, indexLop);
            
            if (sv == nullptr) {
                cout << "\n  >> Khong tim thay sinh vien!\n";
                cout << "\nNhan Enter de tiep tuc...";
                cin.get();
                continue;
            }
            
            cout << "  >> Sinh vien: " << sv->data.ho << " " << sv->data.ten << endl;
            cout << "  >> Lop: " << dslop.nodes[indexLop]->tenlop << endl;
            
            cout << "\n  Ban co chac chan muon xoa? (Y/N): ";
            char confirm;
            cin >> confirm;
            cin.ignore();
            
            if (confirm != 'Y' && confirm != 'y') {
                cout << "\n  >> Da huy xoa sinh vien!\n";
                cout << "\nNhan Enter de tiep tuc...";
                cin.get();
                continue;
            }
            
            if (xoaSinhVien(dslop, indexLop, masv)) {
                cout << "\n  >> Xoa sinh vien thanh cong!\n";
            } else {
                cout << "\n  >> Xoa sinh vien that bai!\n";
            }
            cout << "\nNhan Enter de tiep tuc...";
            cin.get();
        }
        else if (choice == 2) {
            cout << "\n========== SUA THONG TIN SINH VIEN ==========\n\n";
            char masv[MAX_LEN_MA];
            cout << "  Nhap ma sinh vien can sua: ";
            cin.getline(masv, MAX_LEN_MA);
            inHoaChuoi(masv);
            
            int indexLop = -1;
            PTRSV sv = timSinhVien(dslop, masv, indexLop);
            
            if (sv == nullptr) {
                cout << "\n  >> Khong tim thay sinh vien!\n";
                cout << "\nNhan Enter de tiep tuc...";
                cin.get();
                continue;
            }
            
            cout << "\n  Thong tin hien tai:\n";
            cout << "  Ho: " << sv->data.ho << endl;
            cout << "  Ten: " << sv->data.ten << endl;
            cout << "  Phai: " << sv->data.phai << endl;
            
            SinhVien svMoi = sv->data;
            
            cout << "\n  Nhap ho moi: ";
            cin.getline(svMoi.ho, MAX_LEN_TEN);
            vietHoaTenRieng(svMoi.ho);
            
            cout << "  Nhap ten moi: ";
            cin.getline(svMoi.ten, MAX_LEN_MA);
            vietHoaTenRieng(svMoi.ten);
            
            cout << "  Nhap phai moi (Nam/Nu): ";
            cin.getline(svMoi.phai, 4);
            vietHoaTenRieng(svMoi.phai);
            
            cout << "  Doi mat khau? (Y/N): ";
            char doiMK;
            cin >> doiMK;
            cin.ignore();
            
            if (doiMK == 'Y' || doiMK == 'y') {
                cout << "  Nhap mat khau moi: ";
                cin.getline(svMoi.password, MAX_LEN_PASSWORD);
            }
            
            if (suaSinhVien(dslop, masv, svMoi)) {
                cout << "\n  >> Sua thong tin thanh cong!\n";
            } else {
                cout << "\n  >> Sua thong tin that bai!\n";
            }
            cout << "\nNhan Enter de tiep tuc...";
            cin.get();
        }
        else if (choice == 3) {
            clearScreen();
            cout << "\n========== CHON LOP ==========\n\n";
            
            if (dslop.n == 0) {
                cout << "  >> Chua co lop nao!\n";
                cout << "\nNhan Enter de tiep tuc...";
                cin.get();
                continue;
            }
            
            for (int i = 0; i < dslop.n; i++) {
                cout << "  " << (i + 1) << ". " << dslop.nodes[i]->malop 
                     << " - " << dslop.nodes[i]->tenlop << endl;
            }
            
            int chonLop = nhapSoNguyen("\n  Chon lop", 1, dslop.n);
            inDanhSachSinhVien(dslop.nodes[chonLop - 1]);
            cout << "\nNhan Enter de tiep tuc...";
            cin.get();
        }
    }
}

// ============================================
// MENU QUẢN LÝ MÔN HỌC
// ============================================

void menuQuanLyMonHoc(PTRMH& treeMH) {
    const char* options[] = {
        "1. Them mon hoc",
        "2. Xoa mon hoc",
        "3. Sua ten mon hoc",
        "4. Xem danh sach mon hoc",
        "5. Quay lai"
    };
    
    while (true) {
        int choice = menuWithArrow(options, 5, "QUAN LY MON HOC");
        
        if (choice == -1 || choice == 4) break;
        
        clearScreen();
        
        if (choice == 0) {
            cout << "\n========== THEM MON HOC ==========\n\n";
            MonHoc mh;
            cout << "  Nhap ma mon hoc: ";
            cin.getline(mh.mamh, MAX_LEN_MA);
            inHoaChuoi(mh.mamh);
            
            if (timMonHoc(treeMH, mh.mamh) != nullptr) {
                cout << "\n  >> Ma mon hoc da ton tai!\n";
                cout << "\nNhan Enter de tiep tuc...";
                cin.get();
                continue;
            }
            
            cout << "  Nhap ten mon hoc: ";
            cin.getline(mh.tenmh, MAX_LEN_TEN);
            vietHoaTenRieng(mh.tenmh);
            
            mh.FirstCHT = nullptr;
            mh.height = 1;
            
            treeMH = insertMonHoc(treeMH, mh);
            cout << "\n  >> Them mon hoc thanh cong!\n";
            cout << "\nNhan Enter de tiep tuc...";
            cin.get();
        }
        else if (choice == 1) {
            cout << "\n========== XOA MON HOC ==========\n\n";
            char mamh[MAX_LEN_MA];
            cout << "  Nhap ma mon hoc can xoa: ";
            cin.getline(mamh, MAX_LEN_MA);
            inHoaChuoi(mamh);
            
            PTRMH mh = timMonHoc(treeMH, mamh);
            if (mh == nullptr) {
                cout << "\n  >> Khong tim thay mon hoc!\n";
                cout << "\nNhan Enter de tiep tuc...";
                cin.get();
                continue;
            }
            
            cout << "  >> Mon hoc: " << mh->data.tenmh << endl;
            cout << "\n  Ban co chac chan muon xoa? (Y/N): ";
            char confirm;
            cin >> confirm;
            cin.ignore();
            
            if (confirm != 'Y' && confirm != 'y') {
                cout << "\n  >> Da huy xoa mon hoc!\n";
                cout << "\nNhan Enter de tiep tuc...";
                cin.get();
                continue;
            }
            
            cout << "\n  >> Chuc nang nay can kiem tra sinh vien da thi!\n";
            cout << "\nNhan Enter de tiep tuc...";
            cin.get();
        }
        else if (choice == 2) {
            cout << "\n========== SUA TEN MON HOC ==========\n\n";
            char mamh[MAX_LEN_MA];
            cout << "  Nhap ma mon hoc can sua: ";
            cin.getline(mamh, MAX_LEN_MA);
            inHoaChuoi(mamh);
            
            PTRMH mh = timMonHoc(treeMH, mamh);
            if (mh == nullptr) {
                cout << "\n  >> Khong tim thay mon hoc!\n";
                cout << "\nNhan Enter de tiep tuc...";
                cin.get();
                continue;
            }
            
            cout << "  Ten mon hoc hien tai: " << mh->data.tenmh << endl;
            char tenMoi[MAX_LEN_TEN];
            cout << "  Nhap ten moi: ";
            cin.getline(tenMoi, MAX_LEN_TEN);
            vietHoaTenRieng(tenMoi);
            
            if (suaMonHoc(treeMH, mamh, tenMoi)) {
                cout << "\n  >> Sua ten mon hoc thanh cong!\n";
            } else {
                cout << "\n  >> Sua ten mon hoc that bai!\n";
            }
            cout << "\nNhan Enter de tiep tuc...";
            cin.get();
        }
        else if (choice == 3) {
            cout << "\n========== DANH SACH MON HOC ==========\n\n";
            
            if (treeMH == nullptr) {
                cout << "  >> Chua co mon hoc nao!\n";
                cout << "\nNhan Enter de tiep tuc...";
                cin.get();
                continue;
            }
            
            cout << left << setw(15) << "Ma Mon"
                 << setw(35) << "Ten Mon"
                 << setw(15) << "So Cau Hoi" << endl;
            cout << "-------------------------------------------------------------\n";
            
            inDanhSachMonHoc(treeMH);
            cout << "\n  >> Tong so mon hoc: " << demSoMonHoc(treeMH) << "\n\n";
            cout << "\nNhan Enter de tiep tuc...";
            cin.get();
        }
    }
}

// ============================================
// MENU QUẢN LÝ CÂU HỎI
// ============================================

void menuQuanLyCauHoi(PTRMH& treeMH, DS_Lop& dslop) {
    const char* options[] = {
        "1. Them cau hoi",
        "2. Xoa cau hoi",
        "3. Sua cau hoi",
        "4. Xem danh sach cau hoi cua mon",
        "5. Quay lai"
    };
    
    while (true) {
        int choice = menuWithArrow(options, 5, "QUAN LY CAU HOI");
        
        if (choice == -1 || choice == 4) break;
        
        clearScreen();
        
        if (choice == 0) {
            cout << "\n========== THEM CAU HOI ==========\n\n";
            char mamh[MAX_LEN_MA];
            cout << "  Nhap ma mon hoc: ";
            cin.getline(mamh, MAX_LEN_MA);
            inHoaChuoi(mamh);
            
            PTRMH mh = timMonHoc(treeMH, mamh);
            if (mh == nullptr) {
                cout << "\n  >> Khong tim thay mon hoc!\n";
                cout << "\nNhan Enter de tiep tuc...";
                cin.get();
                continue;
            }
            
            CauHoi ch;
            ch.id = generateIdCauHoi(mh->data.FirstCHT);
            
            cout << "  >> ID tu dong: " << ch.id << endl;
            cout << "  Nhap noi dung cau hoi: ";
            cin.getline(ch.noidung, MAX_LEN_NOIDUNG);
            
            cout << "  Nhap dap an A: ";
            cin.getline(ch.A, MAX_LEN_DAPAN);
            
            cout << "  Nhap dap an B: ";
            cin.getline(ch.B, MAX_LEN_DAPAN);
            
            cout << "  Nhap dap an C: ";
            cin.getline(ch.C, MAX_LEN_DAPAN);
            
            cout << "  Nhap dap an D: ";
            cin.getline(ch.D, MAX_LEN_DAPAN);
            
            ch.dapan = nhapKyTu("Nhap dap an dung (A/B/C/D)", "ABCD");
            
            if (themCauHoi(mh->data.FirstCHT, ch)) {
                cout << "\n  >> Them cau hoi thanh cong!\n";
            } else {
                cout << "\n  >> Them cau hoi that bai!\n";
            }
            cout << "\nNhan Enter de tiep tuc...";
            cin.get();
        }
        else if (choice == 1) {
            cout << "\n========== XOA CAU HOI ==========\n\n";
            char mamh[MAX_LEN_MA];
            cout << "  Nhap ma mon hoc: ";
            cin.getline(mamh, MAX_LEN_MA);
            inHoaChuoi(mamh);
            
            PTRMH mh = timMonHoc(treeMH, mamh);
            if (mh == nullptr) {
                cout << "\n  >> Khong tim thay mon hoc!\n";
                cout << "\nNhan Enter de tiep tuc...";
                cin.get();
                continue;
            }
            
            int id = nhapSoNguyen("Nhap ID cau hoi can xoa", 1, 999999);
            
            if (kiemTraCauHoiDaThi(id, dslop, mamh)) {
                cout << "\n  >> Khong the xoa! Co sinh vien da thi cau hoi nay!\n";
                cout << "\nNhan Enter de tiep tuc...";
                cin.get();
                continue;
            }
            
            if (xoaCauHoi(mh->data.FirstCHT, id, treeMH)) {
                cout << "\n  >> Xoa cau hoi thanh cong!\n";
            } else {
                cout << "\n  >> Khong tim thay cau hoi!\n";
            }
            cout << "\nNhan Enter de tiep tuc...";
            cin.get();
        }
        else if (choice == 2) {
            cout << "\n========== SUA CAU HOI ==========\n\n";
            char mamh[MAX_LEN_MA];
            cout << "  Nhap ma mon hoc: ";
            cin.getline(mamh, MAX_LEN_MA);
            inHoaChuoi(mamh);
            
            PTRMH mh = timMonHoc(treeMH, mamh);
            if (mh == nullptr) {
                cout << "\n  >> Khong tim thay mon hoc!\n";
                cout << "\nNhan Enter de tiep tuc...";
                cin.get();
                continue;
            }
            
            int id = nhapSoNguyen("Nhap ID cau hoi can sua", 1, 999999);
            
            PTRCH ch = timCauHoi(mh->data.FirstCHT, id);
            if (ch == nullptr) {
                cout << "\n  >> Khong tim thay cau hoi!\n";
                cout << "\nNhan Enter de tiep tuc...";
                cin.get();
                continue;
            }
            
            cout << "\n  Thong tin hien tai:\n";
            cout << "  Noi dung: " << ch->data.noidung << endl;
            cout << "  A: " << ch->data.A << endl;
            cout << "  B: " << ch->data.B << endl;
            cout << "  C: " << ch->data.C << endl;
            cout << "  D: " << ch->data.D << endl;
            cout << "  Dap an: " << ch->data.dapan << endl;
            
            CauHoi chMoi;
            chMoi.id = id;
            
            cout << "\n  Nhap noi dung moi: ";
            cin.getline(chMoi.noidung, MAX_LEN_NOIDUNG);
            
            cout << "  Nhap dap an A moi: ";
            cin.getline(chMoi.A, MAX_LEN_DAPAN);
            
            cout << "  Nhap dap an B moi: ";
            cin.getline(chMoi.B, MAX_LEN_DAPAN);
            
            cout << "  Nhap dap an C moi: ";
            cin.getline(chMoi.C, MAX_LEN_DAPAN);
            
            cout << "  Nhap dap an D moi: ";
            cin.getline(chMoi.D, MAX_LEN_DAPAN);
            
            chMoi.dapan = nhapKyTu("Nhap dap an dung moi (A/B/C/D)", "ABCD");
            
            if (suaCauHoi(mh->data.FirstCHT, id, chMoi)) {
                cout << "\n  >> Sua cau hoi thanh cong!\n";
            } else {
                cout << "\n  >> Sua cau hoi that bai!\n";
            }
            cout << "\nNhan Enter de tiep tuc...";
            cin.get();
        }
        else if (choice == 3) {
            cout << "\n========== CHON MON HOC ==========\n\n";
            char mamh[MAX_LEN_MA];
            cout << "  Nhap ma mon hoc: ";
            cin.getline(mamh, MAX_LEN_MA);
            inHoaChuoi(mamh);
            
            PTRMH mh = timMonHoc(treeMH, mamh);
            if (mh == nullptr) {
                cout << "\n  >> Khong tim thay mon hoc!\n";
                cout << "\nNhan Enter de tiep tuc...";
                cin.get();
                continue;
            }
            
            inDanhSachCauHoi(mh->data.FirstCHT, mamh);
            cout << "\nNhan Enter de tiep tuc...";
            cin.get();
        }
    }
}

// ============================================
// MENU BÁO CÁO
// ============================================

void menuBaoCao(PTRMH treeMH, DS_Lop& dslop, CurrentUser& user) {
    const char* options[] = {
        "1. In bang diem lop theo mon",
        "2. In chi tiet bai thi cua sinh vien",
        "3. Quay lai"
    };
    
    while (true) {
        int choice = menuWithArrow(options, 3, "BAO CAO");
        
        if (choice == -1 || choice == 2) break;
        
        clearScreen();
        
        if (choice == 0) {
            cout << "\n========== IN BANG DIEM LOP ==========\n\n";
            char malop[MAX_LEN_MA];
            cout << "  Nhap ma lop: ";
            cin.getline(malop, MAX_LEN_MA);
            inHoaChuoi(malop);
            
            int indexLop = timLop(dslop, malop);
            if (indexLop == -1) {
                cout << "\n  >> Khong tim thay lop!\n";
                cout << "\nNhan Enter de tiep tuc...";
                cin.get();
                continue;
            }
            
            char mamh[MAX_LEN_MA];
            cout << "  Nhap ma mon hoc: ";
            cin.getline(mamh, MAX_LEN_MA);
            inHoaChuoi(mamh);
            
            inBangDiemLop(dslop, indexLop, mamh, treeMH);
        }
        else if (choice == 1) {
            cout << "\n========== CHI TIET BAI THI ==========\n\n";
            char masv[MAX_LEN_MA];
            cout << "  Nhap ma sinh vien: ";
            cin.getline(masv, MAX_LEN_MA);
            inHoaChuoi(masv);
            
            int indexLop = -1;
            PTRSV sv = timSinhVien(dslop, masv, indexLop);
            
            if (sv == nullptr) {
                cout << "\n  >> Khong tim thay sinh vien!\n";
                cout << "\nNhan Enter de tiep tuc...";
                cin.get();
                continue;
            }
            
            char mamh[MAX_LEN_MA];
            cout << "  Nhap ma mon hoc: ";
            cin.getline(mamh, MAX_LEN_MA);
            inHoaChuoi(mamh);
            
            inChiTietBaiThi(sv, mamh, treeMH);
        }
    }
}

// ============================================
// MENU GIÁO VIÊN
// ============================================

void menuGiaoVien(PTRMH& treeMH, DS_Lop& dslop, CurrentUser& user) {
    const char* options[] = {
        "1. Quan ly lop",
        "2. Quan ly sinh vien",
        "3. Quan ly mon hoc",
        "4. Quan ly cau hoi",
        "5. Bao cao diem",
        "6. Luu du lieu",
        "7. Dang xuat"
    };
    
    while (true) {
        int choice = menuWithArrow(options, 7, "MENU GIAO VIEN");
        
        if (choice == -1 || choice == 6) break;
        
        if (choice == 0) menuQuanLyLop(dslop);
        else if (choice == 1) menuQuanLySinhVien(dslop);
        else if (choice == 2) menuQuanLyMonHoc(treeMH);
        else if (choice == 3) menuQuanLyCauHoi(treeMH, dslop);
        else if (choice == 4) menuBaoCao(treeMH, dslop, user);
        else if (choice == 5) {luuTatCaDuLieu(treeMH, dslop);
cout << "\nNhan Enter de tiep tuc...";
cin.get();
}
}
}
// ============================================
// MENU SINH VIÊN
// ============================================
void menuSinhVien(PTRMH& treeMH, DS_Lop& dslop, CurrentUser& user) {
const char* options[] = {
"1. Thi trac nghiem",
"2. Xem diem cua ban",
"3. Doi mat khau",
"4. Dang xuat"
};
while (true) {
    int choice = menuWithArrow(options, 4, "MENU SINH VIEN");
    
    if (choice == -1 || choice == 3) break;
    
    if (choice == 0) {
        thucHienThiTracNghiem(treeMH, dslop, user);
    }
    else if (choice == 1) {
        clearScreen();
        cout << "\n========== DIEM THI CUA BAN ==========\n\n";
        
        int indexLop = user.indexLop;
        PTRSV sv = timSinhVienTrongLop(dslop.nodes[indexLop]->FirstSV, user.username);
        
        if (sv == nullptr) {
            cout << "\n  >> Loi: Khong tim thay thong tin!\n";
            cout << "\nNhan Enter de tiep tuc...";
            cin.get();
            continue;
        }
        
        cout << "  Sinh vien: " << sv->data.ho << " " << sv->data.ten << endl;
        cout << "  MASV: " << sv->data.masv << endl;
        cout << "  Lop: " << dslop.nodes[indexLop]->tenlop << endl;
        cout << "\n-------------------------------------------------------------\n";
        
        if (sv->data.ds_diemthi == nullptr) {
            cout << "\n  >> Ban chua thi mon nao!\n\n";
            cout << "\nNhan Enter de tiep tuc...";
            cin.get();
            continue;
        }
        
        cout << left << setw(15) << "Ma Mon"
             << setw(35) << "Ten Mon"
             << setw(10) << "Diem" << endl;
        cout << "-------------------------------------------------------------\n";
        
        PTRDiemThi diem = sv->data.ds_diemthi;
        while (diem != nullptr) {
            PTRMH mh = timMonHoc(treeMH, diem->data.mamh);
            cout << left << setw(15) << diem->data.mamh;
            
            if (mh != nullptr) {
                cout << setw(35) << mh->data.tenmh;
            } else {
                cout << setw(35) << "(Khong xac dinh)";
            }
            
            cout << fixed << setprecision(1) << diem->data.diem << endl;
            diem = diem->next;
        }
        
        cout << "-------------------------------------------------------------\n\n";
        cout << "\nNhan Enter de tiep tuc...";
        cin.get();
    }
    else if (choice == 2) {
        clearScreen();
        cout << "\n========== DOI MAT KHAU ==========\n\n";
        
        int indexLop = user.indexLop;
        PTRSV sv = timSinhVienTrongLop(dslop.nodes[indexLop]->FirstSV, user.username);
        
        if (sv == nullptr) {
            cout << "\n  >> Loi: Khong tim thay thong tin sinh vien!\n";
            cout << "\nNhan Enter de tiep tuc...";
            cin.get();
            continue;
        }
        
        char mkCu[MAX_LEN_PASSWORD];
        cout << "  Nhap mat khau cu: ";
        cin.getline(mkCu, MAX_LEN_PASSWORD);
        
        if (strcmp(sv->data.password, mkCu) != 0) {
            cout << "\n  >> Mat khau cu khong dung!\n";
            cout << "\nNhan Enter de tiep tuc...";
            cin.get();
            continue;
        }
        
        char mkMoi[MAX_LEN_PASSWORD];
        cout << "  Nhap mat khau moi: ";
        cin.getline(mkMoi, MAX_LEN_PASSWORD);
        
        char xacNhan[MAX_LEN_PASSWORD];
        cout << "  Xac nhan mat khau moi: ";
        cin.getline(xacNhan, MAX_LEN_PASSWORD);
        
        if (strcmp(mkMoi, xacNhan) != 0) {
            cout << "\n  >> Mat khau xac nhan khong khop!\n";
            cout << "\nNhan Enter de tiep tuc...";
            cin.get();
            continue;
        }
        
        strcpy(sv->data.password, mkMoi);
        cout << "\n  >> Doi mat khau thanh cong!\n";
        cout << "\nNhan Enter de tiep tuc...";
        cin.get();
    }
}
}
