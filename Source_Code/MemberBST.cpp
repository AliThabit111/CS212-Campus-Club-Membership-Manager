// =====================================================================
// MemberBST.cpp  -  تنفيذ الـ Binary Search Tree
// القاعدة: أي ID أصغر من الـ node يروح شمال، أكبر يروح يمين.
// =====================================================================
#include "MemberBST.h"
#include <iostream>

MemberBST::MemberBST() : root(nullptr), count(0) {}

MemberBST::~MemberBST() {
    clear();
}

void MemberBST::clear() {
    destroyRec(root);
    root = nullptr;
    count = 0;
}

// postorder deletion: بنمسح الأولاد قبل الأب، عشان لو مسحنا الأب الأول
// هنفقد الـ pointers بتوع الأولاد (memory leak).
// ملحوظة: بنمسح الـ node بس، الـ Member نفسه ملك الـ MemberList.
void MemberBST::destroyRec(Node* node) {
    if (node == nullptr) {
        return;
    }
    destroyRec(node->left);
    destroyRec(node->right);
    delete node;
}

// ------------------------------- Insert ------------------------------
bool MemberBST::insert(Member* member) {
    if (member == nullptr) {
        return false;
    }
    if (insertRec(root, member)) {
        ++count;
        return true;
    }
    return false;
}

// Node*& (reference لـ pointer): عشان لما نوصل لـ nullptr نقدر نعلّق
// الـ node الجديدة مكانها مباشرة من غير ما نرجع نربطها بالأب.
bool MemberBST::insertRec(Node*& node, Member* member) {
    if (node == nullptr) {
        node = new Node(member);
        return true;
    }
    const int key = member->id;
    if (key < node->member->id) {
        return insertRec(node->left, member);
    }
    if (key > node->member->id) {
        return insertRec(node->right, member);
    }
    return false;   // key مساوي = Duplicate ID → مرفوض
}

// ------------------------------- Search ------------------------------
// بحث iterative (مش recursive) عشان أبسط وأسرع شوية.
Member* MemberBST::search(int key) {
    Node* current = root;
    while (current != nullptr) {
        if (key == current->member->id) {
            return current->member;
        }
        current = (key < current->member->id) ? current->left : current->right;
    }
    return nullptr;
}

const Member* MemberBST::search(int key) const {
    const Node* current = root;
    while (current != nullptr) {
        if (key == current->member->id) {
            return current->member;
        }
        current = (key < current->member->id) ? current->left : current->right;
    }
    return nullptr;
}

// ------------------------------- Remove ------------------------------
bool MemberBST::remove(int key) {
    bool removed = false;
    root = removeRec(root, key, removed);
    if (removed) {
        --count;
    }
    return removed;
}

MemberBST::Node* MemberBST::findMin(Node* node) const {
    while (node != nullptr && node->left != nullptr) {
        node = node->left;
    }
    return node;
}

// الدالة بترجع الـ root الجديد للـ sub-tree بعد الحذف.
MemberBST::Node* MemberBST::removeRec(Node* node, int key, bool& removed) {
    if (node == nullptr) {
        return nullptr;                       // الـ key مش موجود
    }
    if (key < node->member->id) {
        node->left = removeRec(node->left, key, removed);
        return node;
    }
    if (key > node->member->id) {
        node->right = removeRec(node->right, key, removed);
        return node;
    }

    // لقينا الـ node المطلوبة
    // حالة 1: leaf (ملهاش أولاد) → نمسحها ونرجع nullptr
    if (node->left == nullptr && node->right == nullptr) {
        delete node;
        removed = true;
        return nullptr;
    }
    // حالة 2: ليها child واحد بس → الـ child ياخد مكانها
    if (node->left == nullptr) {
        Node* child = node->right;
        delete node;
        removed = true;
        return child;
    }
    if (node->right == nullptr) {
        Node* child = node->left;
        delete node;
        removed = true;
        return child;
    }
    // حالة 3: ليها two children →
    // نجيب الـ inorder successor (أصغر عنصر في الـ right subtree)،
    // ننقل الـ pointer بتاعه مكان الـ node دي، وبعدين نمسح الـ successor
    // من الـ right subtree (وهو أكيد ملوش left child، فحذفه حالة 1 أو 2).
    Node* successor = findMin(node->right);
    node->member = successor->member;
    node->right  = removeRec(node->right, successor->member->id, removed);
    return node;
}

// ------------------------------ Traversals ---------------------------
void MemberBST::inorderRec(const Node* node) const {
    if (node == nullptr) return;
    inorderRec(node->left);
    printMemberRow(*node->member);
    inorderRec(node->right);
}

void MemberBST::preorderRec(const Node* node) const {
    if (node == nullptr) return;
    printMemberRow(*node->member);
    preorderRec(node->left);
    preorderRec(node->right);
}

void MemberBST::postorderRec(const Node* node) const {
    if (node == nullptr) return;
    postorderRec(node->left);
    postorderRec(node->right);
    printMemberRow(*node->member);
}

void MemberBST::displayInorder() const {
    if (root == nullptr) { std::cout << "  (BST is empty.)\n"; return; }
    printMemberTableHeader();
    inorderRec(root);
}

void MemberBST::displayPreorder() const {
    if (root == nullptr) { std::cout << "  (BST is empty.)\n"; return; }
    printMemberTableHeader();
    preorderRec(root);
}

void MemberBST::displayPostorder() const {
    if (root == nullptr) { std::cout << "  (BST is empty.)\n"; return; }
    printMemberTableHeader();
    postorderRec(root);
}

// ------------------------------- Height ------------------------------
int MemberBST::heightRec(const Node* node) const {
    if (node == nullptr) return 0;
    const int leftHeight  = heightRec(node->left);
    const int rightHeight = heightRec(node->right);
    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

int MemberBST::height() const {
    return heightRec(root);
}
