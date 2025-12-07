#include "Structures.h"

// ============================================
// KHỞI TẠO VÀ GIẢI PHÓNG CÂY AVL
// ============================================

// Khởi tạo cây rỗng
void initTree(PTRMH& root) {
    root = nullptr;
}

// Giải phóng toàn bộ cây (duyệt hậu tố)
void freeTree(PTRMH& root) {
    if (root == nullptr) return;
    
    // Giải phóng cây con trái
    freeTree(root->left);
    // Giải phóng cây con phải
    freeTree(root->right);
    
    // Giải phóng danh sách câu hỏi của môn học
    freeCauHoi(root->data.FirstCHT);
    
    // Giải phóng node hiện tại
    delete root;
    root = nullptr;
}

// ============================================
// CÁC HÀM HỖ TRỢ CHO CÂY AVL
// ============================================

// Lấy chiều cao của node (NULL = 0)
int getHeight(PTRMH node) {
    if (node == nullptr) return 0;
    return node->data.height;
}

// Tính balance factor (BF = height_left - height_right)
int getBalance(PTRMH node) {
    if (node == nullptr) return 0;
    return getHeight(node->left) - getHeight(node->right);
}

// Cập nhật chiều cao node sau khi insert/delete
void updateHeight(PTRMH node) {
    if (node == nullptr) return;
    
    int leftHeight = getHeight(node->left);
    int rightHeight = getHeight(node->right);
    
    node->data.height = 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

// ============================================
// CÁC PHÉP XOAY CÂY AVL
// ============================================

// Xoay phải (dùng khi cây lệch trái)
//       y                    x
//      / \                  / \
//     x   C    ====>       A   y
//    / \                      / \
//   A   B                    B   C
PTRMH rotateRight(PTRMH y) {
    PTRMH x = y->left;
    PTRMH B = x->right;
    
    // Thực hiện xoay
    x->right = y;
    y->left = B;
    
    // Cập nhật chiều cao (y trước, x sau)
    updateHeight(y);
    updateHeight(x);
    
    return x; // x là root mới
}

// Xoay trái (dùng khi cây lệch phải)
//     x                      y
//    / \                    / \
//   A   y      ====>       x   C
//      / \                / \
//     B   C              A   B
PTRMH rotateLeft(PTRMH x) {
    PTRMH y = x->right;
    PTRMH B = y->left;
    
    // Thực hiện xoay
    y->left = x;
    x->right = B;
    
    // Cập nhật chiều cao (x trước, y sau)
    updateHeight(x);
    updateHeight(y);
    
    return y; // y là root mới
}

// Cân bằng node sau insert/delete
PTRMH balanceNode(PTRMH node) {
    if (node == nullptr) return nullptr;
    
    // Cập nhật chiều cao
    updateHeight(node);
    
    // Tính balance factor
    int balance = getBalance(node);
    
    // Trường hợp 1: Lệch trái-trái (Left-Left)
    if (balance > 1 && getBalance(node->left) >= 0) {
        return rotateRight(node);
    }
    
    // Trường hợp 2: Lệch trái-phải (Left-Right)
    if (balance > 1 && getBalance(node->left) < 0) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    
    // Trường hợp 3: Lệch phải-phải (Right-Right)
    if (balance < -1 && getBalance(node->right) <= 0) {
        return rotateLeft(node);
    }
    
    // Trường hợp 4: Lệch phải-trái (Right-Left)
    if (balance < -1 && getBalance(node->right) > 0) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    
    // Cây đã cân bằng
    return node;
}

// ============================================
// THÊM, XÓA, TÌM MÔN HỌC
// ============================================

// Thêm môn học vào cây AVL
PTRMH insertMonHoc(PTRMH root, MonHoc mh) {
    // Trường hợp cây rỗng
    if (root == nullptr) {
        PTRMH newNode = new NodeMH;
        newNode->data = mh;
        newNode->data.height = 1;
        newNode->data.FirstCHT = nullptr;
        newNode->left = nullptr;
        newNode->right = nullptr;
        return newNode;
    }
    
    // Chèn vào cây con trái hoặc phải
    int cmp = strcmp(mh.mamh, root->data.mamh);
    
    if (cmp < 0) {
        // Mã môn học nhỏ hơn -> chèn vào trái
        root->left = insertMonHoc(root->left, mh);
    } else if (cmp > 0) {
        // Mã môn học lớn hơn -> chèn vào phải
        root->right = insertMonHoc(root->right, mh);
    } else {
        // Mã môn học trùng -> không thêm
        return root;
    }
    
    // Cân bằng cây
    return balanceNode(root);
}

// Tìm node có giá trị nhỏ nhất (node trái nhất)
PTRMH timMinNode(PTRMH node) {
    PTRMH current = node;
    while (current != nullptr && current->left != nullptr) {
        current = current->left;
    }
    return current;
}

// Xóa môn học khỏi cây AVL
PTRMH xoaMonHoc(PTRMH root, const char* mamh, DS_Lop& dslop) {
    if (root == nullptr) return nullptr;
    
    int cmp = strcmp(mamh, root->data.mamh);
    
    if (cmp < 0) {
        // Xóa ở cây con trái
        root->left = xoaMonHoc(root->left, mamh, dslop);
    } else if (cmp > 0) {
        // Xóa ở cây con phải
        root->right = xoaMonHoc(root->right, mamh, dslop);
    } else {
        // Tìm thấy node cần xóa
        
        // Kiểm tra có sinh viên nào thi môn này chưa
        bool daThi = false;
        for (int i = 0; i < dslop.n; i++) {
            PTRSV sv = dslop.nodes[i]->FirstSV;
            while (sv != nullptr) {
                PTRDiemThi diem = sv->data.ds_diemthi;
                while (diem != nullptr) {
                    if (strcmp(diem->data.mamh, mamh) == 0) {
                        daThi = true;
                        break;
                    }
                    diem = diem->next;
                }
                if (daThi) break;
                sv = sv->next;
            }
            if (daThi) break;
        }
        
        if (daThi) {
            // Không cho xóa nếu đã có sinh viên thi
            return root;
        }
        
        // Trường hợp 1: Node không có con hoặc chỉ có 1 con
        if (root->left == nullptr || root->right == nullptr) {
            PTRMH temp = root->left ? root->left : root->right;
            
            // Không có con
            if (temp == nullptr) {
                temp = root;
                root = nullptr;
            } else {
                // Có 1 con: copy dữ liệu con lên
                *root = *temp;
            }
            
            // Giải phóng câu hỏi
            freeCauHoi(temp->data.FirstCHT);
            delete temp;
        } else {
            // Trường hợp 2: Node có 2 con
            // Tìm node nhỏ nhất bên phải (inorder successor)
            PTRMH temp = timMinNode(root->right);
            
            // Copy dữ liệu (giữ nguyên danh sách câu hỏi)
            strcpy(root->data.mamh, temp->data.mamh);
            strcpy(root->data.tenmh, temp->data.tenmh);
            
            // Xóa node successor
            root->right = xoaMonHoc(root->right, temp->data.mamh, dslop);
        }
    }
    
    // Nếu cây chỉ có 1 node
    if (root == nullptr) return nullptr;
    
    // Cân bằng cây
    return balanceNode(root);
}

// Tìm môn học theo mã
PTRMH timMonHoc(PTRMH root, const char* mamh) {
    if (root == nullptr) return nullptr;
    
    int cmp = strcmp(mamh, root->data.mamh);
    
    if (cmp == 0) {
        return root;
    } else if (cmp < 0) {
        return timMonHoc(root->left, mamh);
    } else {
        return timMonHoc(root->right, mamh);
    }
}

// Kiểm tra mã môn học có trùng không
bool kiemTraMaMonHocTrung(PTRMH root, const char* mamh) {
    return timMonHoc(root, mamh) != nullptr;
}

// Sửa tên môn học (không sửa mã)
bool suaMonHoc(PTRMH root, const char* mamh, const char* tenMoi) {
    PTRMH node = timMonHoc(root, mamh);
    if (node == nullptr) return false;
    
    strcpy(node->data.tenmh, tenMoi);
    return true;
}

// ============================================
// DUYỆT VÀ HIỂN THỊ CÂY
// ============================================

// Duyệt inorder với level (để in dạng cây)
void inOrderMonHoc(PTRMH root, int level) {
    if (root == nullptr) return;
    
    // Duyệt cây con phải trước (để in từ trên xuống)
    inOrderMonHoc(root->right, level + 1);
    
    // In node hiện tại với indent theo level
    for (int i = 0; i < level; i++) {
        cout << "    ";
    }
    cout << root->data.mamh << " - " << root->data.tenmh 
         << " (H:" << root->data.height << ")" << endl;
    
    // Duyệt cây con trái
    inOrderMonHoc(root->left, level + 1);
}

// In danh sách môn học dạng bảng
void inDanhSachMonHoc(PTRMH root) {
    if (root == nullptr) return;
    
    // Duyệt trái
    inDanhSachMonHoc(root->left);
    
    // In node hiện tại
    int soCauHoi = demSoCauHoi(root->data.FirstCHT);
    cout << left << setw(15) << root->data.mamh 
         << setw(35) << root->data.tenmh
         << setw(10) << soCauHoi << " cau" << endl;
    
    // Duyệt phải
    inDanhSachMonHoc(root->right);
}

// Đếm số môn học trong cây
int demSoMonHoc(PTRMH root) {
    if (root == nullptr) return 0;
    return 1 + demSoMonHoc(root->left) + demSoMonHoc(root->right);
}