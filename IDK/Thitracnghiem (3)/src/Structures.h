
#define STRUCTURES_H

// ============================================
// PHẦN 1: INCLUDE CÁC THƯ VIỆN CẦN THIẾT
// ============================================
#include <iostream>      // Thư viện cho cin, cout (nhập xuất cơ bản)
#include <cstring>       // Thư viện xử lý chuỗi: strcpy, strcmp, strlen...
#include <cstdlib>       // Thư viện cho rand(), srand(), system()...
#include <ctime>         // Thư viện xử lý thời gian: time(), clock()...
#include <cmath>         // Thư viện toán học: sqrt(), pow(), round()...
#include <conio.h>       // Thư viện cho getch(), kbhit() (nhận phím không cần Enter)
#include <windows.h>     // Thư viện Windows API cho gotoXY, màu sắc, console
#include <iomanip>       // Thư viện định dạng xuất: setw(), setprecision()...
#include <fstream>       // Thư viện xử lý file: ifstream, ofstream

using namespace std;

// ============================================
// PHẦN 2: KHAI BÁO CÁC HẰNG SỐ TOÀN CỤC
// ============================================
const int MAX_LOP = 10000;           // Số lượng lớp tối đa trong hệ thống (theo đề bài)
const int MAX_CAUHOI = 500;          // Số lượng câu hỏi tối đa cho 1 môn học
const int MAX_LEN_MA = 16;           // Độ dài tối đa của mã (MASV, MALOP, MAMH) - C15 + '\0'
const int MAX_LEN_TEN = 51;          // Độ dài tối đa của tên (họ, tên lớp, tên môn...)
const int MAX_LEN_NOIDUNG = 501;     // Độ dài tối đa của nội dung câu hỏi
const int MAX_LEN_DAPAN = 201;       // Độ dài tối đa của mỗi đáp án A, B, C, D
const int MAX_LEN_PASSWORD = 21;     // Độ dài tối đa của mật khẩu

// ============================================
// PHẦN 3: ĐỊNH NGHĨA MÃ PHÍM (CHO ĐIỀU KHIỂN MŨI TÊN)
// ============================================
const int KEY_UP = 72;               // Mã phím mũi tên lên
const int KEY_DOWN = 80;             // Mã phím mũi tên xuống
const int KEY_LEFT = 75;             // Mã phím mũi tên trái
const int KEY_RIGHT = 77;            // Mã phím mũi tên phải
const int KEY_ENTER = 13;            // Mã phím Enter (xác nhận)
const int KEY_ESC = 27;              // Mã phím ESC (thoát/hủy)
const int KEY_BACKSPACE = 8;         // Mã phím Backspace (xóa lùi)

// ============================================
// PHẦN 4: KHAI BÁO TRƯỚC CÁC KIỂU DỮ LIỆU
// ============================================
struct NodeCH;                       // Node của danh sách liên kết câu hỏi
struct NodeMH;                       // Node của cây AVL môn học
struct NodeDiem;                     // Node của danh sách liên kết điểm thi
struct NodeSV;                       // Node của danh sách liên kết sinh viên

typedef NodeCH* PTRCH;               // Con trỏ đến node câu hỏi
typedef NodeMH* PTRMH;               // Con trỏ đến node môn học (cây AVL)
typedef NodeDiem* PTRDiemThi;        // Con trỏ đến node điểm thi
typedef NodeSV* PTRSV;               // Con trỏ đến node sinh viên

// ============================================
// PHẦN 5: STRUCT CAU HOI (Câu hỏi trắc nghiệm)
// ============================================
// Mỗi câu hỏi có 1 nội dung, 4 đáp án (A, B, C, D) và 1 đáp án đúng
struct CauHoi {
    int id;                          // ID câu hỏi (số nguyên tự động tăng, do chương trình sinh)
    char noidung[MAX_LEN_NOIDUNG];   // Nội dung câu hỏi (tối đa 500 ký tự)
    char A[MAX_LEN_DAPAN];           // Đáp án A (tối đa 200 ký tự)
    char B[MAX_LEN_DAPAN];           // Đáp án B (tối đa 200 ký tự)
    char C[MAX_LEN_DAPAN];           // Đáp án C (tối đa 200 ký tự)
    char D[MAX_LEN_DAPAN];           // Đáp án D (tối đa 200 ký tự)
    char dapan;                      // Đáp án đúng: 'A', 'B', 'C', hoặc 'D'
};

// Node cho danh sách liên kết đơn các câu hỏi
// Mỗi môn học có 1 danh sách liên kết các câu hỏi
struct NodeCH {
    CauHoi data;                     // Dữ liệu câu hỏi
    NodeCH* next;                    // Con trỏ đến câu hỏi tiếp theo (NULL nếu là cuối danh sách)
};

// ============================================
// PHẦN 6: STRUCT MON HOC (Môn học)
// ============================================
// Môn học được tổ chức thành cây AVL (cây nhị phân tìm kiếm cân bằng)
// Giúp tìm kiếm, thêm, xóa môn học nhanh chóng O(log n)
struct MonHoc {
    char mamh[MAX_LEN_MA];           // Mã môn học (C15) - khóa chính, duy nhất
    char tenmh[MAX_LEN_TEN];         // Tên môn học (VD: "Cau truc du lieu")
    PTRCH FirstCHT;                  // Con trỏ đến danh sách câu hỏi của môn học này
    int height;                      // Chiều cao của node trong cây AVL (dùng để cân bằng cây)
};

// Node của cây AVL môn học
// Mỗi node có 2 con trái và phải, tạo thành cây nhị phân
struct NodeMH {
    MonHoc data;                     // Dữ liệu môn học
    NodeMH* left;                    // Con trỏ đến node con trái (mã môn học nhỏ hơn)
    NodeMH* right;                   // Con trỏ đến node con phải (mã môn học lớn hơn)
};

// ============================================
// PHẦN 7: STRUCT DIEM THI (Điểm thi của sinh viên)
// ============================================
// Mỗi sinh viên có 1 danh sách điểm các môn đã thi
struct DiemThi {
    char mamh[MAX_LEN_MA];           // Mã môn học đã thi
    float diem;                      // Điểm số (làm tròn 1 số thập phân, VD: 8.5)
};

// Node cho danh sách liên kết đơn các điểm thi
struct NodeDiem {
    DiemThi data;                    // Dữ liệu điểm thi
    NodeDiem* next;                  // Con trỏ đến điểm thi tiếp theo
};

// ============================================
// PHẦN 8: STRUCT SINH VIEN (Sinh viên)
// ============================================
// Mỗi sinh viên có thông tin cá nhân và danh sách điểm các môn đã thi
struct SinhVien {
    char masv[MAX_LEN_MA];           // Mã sinh viên (C15) - khóa chính, duy nhất
    char ho[MAX_LEN_TEN];            // Họ và tên đệm (VD: "Nguyen Van")
    char ten[MAX_LEN_MA];            // Tên (VD: "An")
    char phai[4];                    // Giới tính: "Nam" hoặc "Nu"
    char password[MAX_LEN_PASSWORD]; // Mật khẩu đăng nhập (mặc định = MASV)
    PTRDiemThi ds_diemthi;           // Con trỏ đến danh sách điểm thi của sinh viên
};

// Node cho danh sách liên kết đơn các sinh viên
// Mỗi lớp có 1 danh sách sinh viên
struct NodeSV {
    SinhVien data;                   // Dữ liệu sinh viên
    NodeSV* next;                    // Con trỏ đến sinh viên tiếp theo trong lớp
};

// ============================================
// PHẦN 9: STRUCT LOP (Lớp học)
// ============================================
// Mỗi lớp có mã lớp, tên lớp và danh sách sinh viên
struct Lop {
    char malop[MAX_LEN_MA];          // Mã lớp (C15) - khóa chính, duy nhất
    char tenlop[MAX_LEN_TEN];        // Tên lớp (VD: "D21CQCN01-N")
    PTRSV FirstSV;                   // Con trỏ đến danh sách sinh viên của lớp
};

// ============================================
// PHẦN 10: STRUCT DS_LOP (Danh sách các lớp)
// ============================================
// Danh sách lớp được tổ chức dưới dạng mảng con trỏ
// Tối đa 10000 lớp (theo đề bài)
struct DS_Lop {
    int n;                           // Số lượng lớp hiện có trong hệ thống (0 <= n <= 10000)
    Lop* nodes[MAX_LOP];             // Mảng con trỏ, mỗi phần tử trỏ đến 1 lớp
    // VD: nodes[0] trỏ đến lớp đầu tiên, nodes[1] trỏ đến lớp thứ 2...
};

// ============================================
// PHẦN 11: STRUCT CURRENT USER (Người dùng hiện tại)
// ============================================
// Lưu thông tin người dùng đã đăng nhập (Giáo viên hoặc Sinh viên)
struct CurrentUser {
    bool isGV;                       // true = Giáo viên (toàn quyền), false = Sinh viên
    char username[MAX_LEN_MA];       // Tên đăng nhập: "GV" (giáo viên) hoặc MASV (sinh viên)
    int indexLop;                    // Vị trí lớp của sinh viên trong mảng DS_Lop (-1 nếu là GV)
};

// ============================================
// PHẦN 12: STRUCT THI TRAC NGHIEM (Phiên thi trắc nghiệm)
// ============================================
// Lưu thông tin về 1 lần thi của sinh viên
struct ThiTracNghiem {
    char mamh[MAX_LEN_MA];           // Mã môn học đang thi
    int soCauHoi;                    // Số câu hỏi trong đề thi (do sinh viên chọn)
    int soPhut;                      // Thời gian thi (phút) - do sinh viên chọn
    PTRCH* dsCauHoi;                 // Mảng con trỏ đến các câu hỏi đã random (cấp phát động)
    char* dapAnSV;                   // Mảng lưu đáp án sinh viên chọn (A/B/C/D cho từng câu)
    time_t thoiGianBatDau;           // Thời điểm bắt đầu thi (dùng để tính thời gian còn lại)
};


void waitForEnter();
// ============================================
// PHẦN 13: KHAI BÁO HÀM XỬ LÝ CÂU HỎI
// ============================================
// Khởi tạo danh sách câu hỏi rỗng
void initCauHoi(PTRCH& first);

// Giải phóng toàn bộ bộ nhớ của danh sách câu hỏi (tránh memory leak)
void freeCauHoi(PTRCH& first);

// Tạo ID tự động cho câu hỏi mới (tìm ID lớn nhất hiện có + 1)
int generateIdCauHoi(PTRCH first);

// Thêm 1 câu hỏi vào đầu danh sách
// Tham số: first - con trỏ đến đầu danh sách, ch - câu hỏi cần thêm
// Trả về: true nếu thêm thành công, false nếu thất bại
bool themCauHoi(PTRCH& first, CauHoi ch);

// Xóa 1 câu hỏi theo ID
// Chỉ xóa được nếu câu hỏi chưa có sinh viên nào thi
// Tham số: first - danh sách câu hỏi, id - ID câu hỏi cần xóa, treeMH - cây môn học
bool xoaCauHoi(PTRCH& first, int id, PTRMH treeMH);

// Kiểm tra xem câu hỏi có ID này đã có sinh viên thi chưa
// Nếu đã thi thì không được xóa (theo yêu cầu đề bài)
bool kiemTraCauHoiDaThi(int idCauHoi, DS_Lop& dslop, const char* mamh);

// Tìm câu hỏi theo ID
// Trả về: con trỏ đến node chứa câu hỏi, hoặc NULL nếu không tìm thấy
PTRCH timCauHoi(PTRCH first, int id);

// In ra màn hình danh sách tất cả câu hỏi của 1 môn học
void inDanhSachCauHoi(PTRCH first, const char* mamh);

// Đếm số lượng câu hỏi trong danh sách
int demSoCauHoi(PTRCH first);

// Sửa thông tin câu hỏi (nội dung, đáp án A/B/C/D, đáp án đúng)
bool suaCauHoi(PTRCH first, int id, CauHoi chMoi);

// ============================================
// PHẦN 14: KHAI BÁO HÀM XỬ LÝ CÂY AVL (MÔN HỌC)
// ============================================
// Khởi tạo cây AVL rỗng
void initTree(PTRMH& root);

// Giải phóng toàn bộ bộ nhớ của cây AVL (duyệt hậu tố để xóa)
void freeTree(PTRMH& root);

// Lấy chiều cao của 1 node (NULL có chiều cao 0)
int getHeight(PTRMH node);

// Tính balance factor của node (chiều cao cây trái - chiều cao cây phải)
// BF > 1: cây lệch trái, BF < -1: cây lệch phải
int getBalance(PTRMH node);

// Cập nhật chiều cao của node sau khi insert/delete
// height = 1 + max(height(left), height(right))
void updateHeight(PTRMH node);

// Xoay phải node y (dùng khi cây lệch trái-trái hoặc trái-phải)
//       y                    x
//      / \                  / \
//     x   C    ====>       A   y
//    / \                      / \
//   A   B                    B   C
PTRMH rotateRight(PTRMH y);

// Xoay trái node x (dùng khi cây lệch phải-phải hoặc phải-trái)
//     x                      y
//    / \                    / \
//   A   y      ====>       x   C
//      / \                / \
//     B   C              A   B
PTRMH rotateLeft(PTRMH x);

// Cân bằng lại node sau khi insert/delete
// Kiểm tra balance factor và thực hiện các phép xoay phù hợp
PTRMH balanceNode(PTRMH node);

// Thêm 1 môn học vào cây AVL
// Nếu mã môn học đã tồn tại thì không thêm
PTRMH insertMonHoc(PTRMH root, MonHoc mh);

// Tìm node có giá trị nhỏ nhất trong cây (node trái nhất)
// Dùng khi xóa node có 2 con: thay bằng node nhỏ nhất bên phải
PTRMH timMinNode(PTRMH node);

// Xóa môn học theo mã môn học
// Chỉ xóa được nếu chưa có sinh viên nào thi môn này
PTRMH xoaMonHoc(PTRMH root, const char* mamh, DS_Lop& dslop);

// Tìm môn học theo mã môn học trong cây AVL
// Trả về: con trỏ đến node chứa môn học, hoặc NULL nếu không tìm thấy
PTRMH timMonHoc(PTRMH root, const char* mamh);

// Duyệt cây theo thứ tự inorder (trái - gốc - phải)
// In ra màn hình theo dạng cây với level (mức độ)
void inOrderMonHoc(PTRMH root, int level);

// In danh sách tất cả môn học theo thứ tự tăng dần của mã môn học
void inDanhSachMonHoc(PTRMH root);

// Sửa tên môn học (không sửa được mã môn học vì là khóa chính)
bool suaMonHoc(PTRMH root, const char* mamh, const char* tenMoi);

// Đếm số lượng môn học trong cây
int demSoMonHoc(PTRMH root);

int menuWithArrow(const char* options[], int numOptions, const char* title);  // THÊM DÒNG NÀY

// ============================================
// PHẦN 15: KHAI BÁO HÀM XỬ LÝ LỚP & SINH VIÊN
// ============================================
// Khởi tạo danh sách lớp rỗng (n = 0)
void initDSLop(DS_Lop& dslop);

// Giải phóng toàn bộ bộ nhớ của danh sách lớp
// Phải giải phóng: danh sách sinh viên -> danh sách điểm -> lớp
void freeDSLop(DS_Lop& dslop);

// Trong phần khai báo hàm Console
int nhapSoNguyen(const char* label, int min, int max);  

// Giải phóng danh sách sinh viên của 1 lớp
void freeDanhSachSV(PTRSV& first);

// Giải phóng danh sách điểm thi của 1 sinh viên
void freeDanhSachDiem(PTRDiemThi& first);

// Thêm 1 lớp vào mảng danh sách lớp
// Kiểm tra trùng mã lớp và kiểm tra đầy (n < MAX_LOP)
bool themLop(DS_Lop& dslop, Lop lop);

// Tìm vị trí (index) của lớp trong mảng theo mã lớp
// Trả về: index (0 đến n-1) nếu tìm thấy, -1 nếu không tìm thấy
int timLop(DS_Lop& dslop, const char* malop);

void menuGiaoVien(PTRMH& treeMH, DS_Lop& dslop, CurrentUser& user);     
void menuSinhVien(PTRMH& treeMH, DS_Lop& dslop, CurrentUser& user);     

// Xóa lớp khỏi danh sách
// Phải giải phóng tất cả sinh viên trong lớp trước khi xóa
bool xoaLop(DS_Lop& dslop, const char* malop);

// In danh sách tất cả các lớp (mã lớp, tên lớp, số sinh viên)
void inDanhSachLop(DS_Lop& dslop);

// Sửa tên lớp (không sửa được mã lớp vì là khóa chính)
bool suaLop(DS_Lop& dslop, const char* malop, const char* tenMoi);

// Thêm sinh viên vào 1 lớp cụ thể
// Kiểm tra trùng mã sinh viên trong toàn bộ hệ thống
bool themSinhVien(DS_Lop& dslop, int indexLop, SinhVien sv);

// Xóa sinh viên khỏi lớp
// Phải giải phóng danh sách điểm thi của sinh viên
bool xoaSinhVien(DS_Lop& dslop, int indexLop, const char* masv);

// Tìm sinh viên theo mã sinh viên trong toàn bộ hệ thống
// Trả về: con trỏ đến sinh viên và indexLop (tham chiếu)
PTRSV timSinhVien(DS_Lop& dslop, const char* masv, int& indexLop);

// Tìm sinh viên trong 1 lớp cụ thể
PTRSV timSinhVienTrongLop(PTRSV first, const char* masv);

// In danh sách sinh viên của 1 lớp
void inDanhSachSinhVien(Lop* lop);

// Sửa thông tin sinh viên (họ, tên, giới tính, password)
bool suaSinhVien(DS_Lop& dslop, const char* masv, SinhVien svMoi);

// Thêm điểm thi cho sinh viên
// Nếu đã có điểm môn này thì cập nhật, chưa có thì thêm mới
bool themDiemThi(PTRSV sv, DiemThi dt);

// Tìm điểm thi của sinh viên theo mã môn học
PTRDiemThi timDiemThi(PTRSV sv, const char* mamh);

// Đếm số sinh viên trong 1 lớp
int demSinhVienTrongLop(PTRSV first);

// ============================================
// PHẦN 16: KHAI BÁO HÀM THI TRẮC NGHIỆM
// ============================================
// Kiểm tra điều kiện trước khi thi:
// - Môn học có tồn tại không?
// - Môn học có đủ số câu hỏi không?
bool kiemTraDieuKienThi(PTRMH treeMH, const char* mamh, int soCauHoi);

// Lấy ngẫu nhiên N câu hỏi từ danh sách (không trùng lặp)
// Thuật toán: Fisher-Yates shuffle hoặc random không trùng
// Trả về: mảng con trỏ đến các câu hỏi đã chọn
PTRCH* layNgauNhienCauHoi(PTRCH first, int soCauHoi, int& soLay);

// Tính điểm dựa trên đáp án sinh viên chọn và đáp án đúng
// Công thức: điểm = (số câu đúng / tổng số câu) * 10
// Làm tròn 1 số thập phân (VD: 8.33 -> 8.3)
float tinhDiem(char* dapAnSV, PTRCH* dsCauHoi, int soCau);

// Thực hiện thi trắc nghiệm cho sinh viên
// Quy trình: nhập thông tin -> random câu hỏi -> làm bài -> tính điểm -> lưu
void thucHienThiTracNghiem(PTRMH treeMH, DS_Lop& dslop, CurrentUser& user);

// In chi tiết bài thi của sinh viên (câu hỏi, đáp án chọn, đáp án đúng)
// Chỉ in được nếu sinh viên đã thi môn này
void inChiTietBaiThi(PTRSV sv, const char* mamh, PTRMH treeMH);

// In bảng điểm của 1 lớp cho 1 môn học
// Hiển thị: MASV, Họ tên, Điểm (hoặc "Chưa thi" nếu chưa thi)
void inBangDiemLop(DS_Lop& dslop, int indexLop, const char* mamh, PTRMH treeMH);

// ============================================
// PHẦN 17: KHAI BÁO HÀM XỬ LÝ FILE
// ============================================
// Lưu danh sách câu hỏi vào file text
// Format: số lượng câu hỏi, sau đó từng câu hỏi (id, nội dung, A, B, C, D, đáp án)
bool luuCauHoi(const char* filename, PTRCH first);

// Đọc danh sách câu hỏi từ file
bool docCauHoi(const char* filename, PTRCH& first);

// Lưu cây AVL môn học theo thứ tự inorder vào file
// Giúp khi đọc lại có thể tái tạo cây cân bằng
void luuMonHocInOrder(ofstream& file, PTRMH root);

// Lưu toàn bộ cây môn học vào file
// Format: mỗi môn học 1 dòng (mamh, tenmh, số câu hỏi, các câu hỏi...)
bool luuMonHoc(const char* filename, PTRMH root);

// Đọc cây môn học từ file và tái tạo cây AVL
bool docMonHoc(const char* filename, PTRMH& root);

// Lưu danh sách lớp vào file
// Format: số lớp, thông tin từng lớp (malop, tenlop, số SV, danh sách SV, điểm...)
bool luuLop(const char* filename, DS_Lop& dslop);

// Đọc danh sách lớp từ file
bool docLop(const char* filename, DS_Lop& dslop);

// Lưu tất cả dữ liệu (môn học, câu hỏi, lớp, sinh viên, điểm) vào file
// Gọi khi thoát chương trình để không mất dữ liệu
void luuTatCaDuLieu(PTRMH treeMH, DS_Lop& dslop);

// Đọc tất cả dữ liệu từ file khi khởi động chương trình
void docTatCaDuLieu(PTRMH& treeMH, DS_Lop& dslop);

// ============================================
// PHẦN 18: KHAI BÁO HÀM GIAO DIỆN CONSOLE
// ============================================
// Xóa toàn bộ màn hình console
void clearScreen();

// Di chuyển con trỏ đến vị trí (x, y) trên console
// x: cột (0-79), y: dòng (0-24)
void gotoXY(int x, int y);

// Ẩn con trỏ nhấp nháy trên console (để giao diện đẹp hơn)
void hideCursor();

// Hiện con trỏ nhấp nháy (dùng khi nhập liệu)
void showCursor();

// Vẽ khung hộp chữ nhật tại vị trí (x, y) với độ rộng width và chiều cao height
// Dùng ký tự đặc biệt: ┌ ┐ └ ┘


// ============ FUNCTION DECLARATIONS - UTILS ============
bool dangNhap(DS_Lop& dslop, CurrentUser& user);
void chuanHoaChuoi(char* str);           // THÊM DÒNG NÀY
void xoaKhoangTrangThua(char* str);
void inHoaChuoi(char* str);              // THÊM DÒNG NÀY
void inThuongChuoi(char* str);
bool kiemTraChuoiRong(const char* str);
bool kiemTraMaTrung(DS_Lop& dslop, const char* ma, const char* loai);
bool kiemTraMaMonHocTrung(PTRMH root, const char* mamh);
void vietHoaTenRieng(char* str);
bool kiemTraEmail(const char* email);
bool kiemTraSoDienThoai(const char* sdt);
float lamTronDiem(float diem);
void taoMatKhauMacDinh(const char* masv, char* password);

// Trong phần khai báo hàm Console (dòng ~290)
char nhapKyTu(const char* label, const char* validChars);  // THÊM DÒNG NÀY