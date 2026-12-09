# <h1 align="center">Laporan Praktikum Modul 10 - TREE (BAGIAN PERTAMA)</h1>
<p align="center">Brilyant Keyza Hidayat - 109082500106</p>

## Dasar Teori

### A. Konsep Rekursif<br/>
Rekursif adalah suatu proses atau sub-program (fungsi/prosedur) yang memanggil dirinya sendiri selama kondisi tertentu masih terpenuhi [2]. Penggunaan sub-program rekursif sangat membantu untuk menyelesaikan permasalahan yang memiliki pola berulang dan terstruktur—seperti perhitungan pangkat, faktorial, hingga penelusuran struktur pohon—karena dapat menyederhanakan penulisan kode agar lebih ringkas dan mudah dibaca. Agar proses rekursif tidak berjalan tanpa henti (*infinite recursion*), setiap fungsi rekursif wajib memiliki dua syarat utama, yaitu **kondisi khusus (*base case*)** yang menghentikan pemanggilan diri, serta **pemanggilan diri (*recursive case*)** dengan parameter yang terus bergerak mendekati kondisi berhenti tersebut [2].

### B. Pengertian dan Terminologi Tree<br/>
Berbeda dengan *linked list*, *stack*, dan *queue* yang bersifat linear, **Tree** (pohon) merupakan struktur data **non-linear** yang merepresentasikan hubungan hierarkis antar data [1]. Secara matematis, tree digambarkan sebagai graf tak berarah yang terhubung dan tidak memiliki sirkuit, dengan satu simpul puncak tanpa pendahulu yang disebut **Root (akar)**, sedangkan setiap simpul lainnya hanya memiliki tepat satu pendahulu (*parent*) [2].

Beberapa terminologi penting dalam struktur data tree meliputi [2]:
- **Parent dan Child:** *Parent* adalah simpul pendahulu, sedangkan *child* (anak) adalah simpul cabang yang berada tepat di bawah *parent*-nya.
- **Sibling (Saudara Kandung):** Simpul-simpul yang memiliki *parent* yang sama.
- **Leaf (Daun):** Simpul yang tidak memiliki anak (berderajat nol).
- **Internal Node (Simpul Dalam):** Simpul yang memiliki minimal satu anak.
- **Degree (Derajat):** Jumlah anak yang dimiliki oleh suatu simpul.
- **Path (Lintasan):** Rangkaian simpul yang menghubungkan satu simpul ke simpul lainnya.
- **Height / Depth (Tinggi / Kedalaman):** Jumlah maksimum tingkatan simpul yang terdapat pada cabang terpanjang sebuah tree.

### C. Binary Search Tree (BST) dan Traversal<br/>
Salah satu jenis pohon yang paling banyak digunakan adalah **Binary Tree**, di mana setiap simpul maksimal hanya boleh memiliki dua anak, yaitu anak kiri (*left child*) dan anak kanan (*right child*) [1]. Pengembangan dari pohon biner yang terurut disebut **Binary Search Tree (BST)** dengan aturan utama bahwa seluruh nilai pada *left subtree* harus lebih kecil daripada nilai *parent*-nya, sedangkan seluruh nilai pada *right subtree* harus lebih besar daripada nilai *parent*-nya [2].

Aturan BST ini membuat operasi penyisipan (*insert*), pencarian (*search*), penghapusan (*delete*), serta pencarian nilai ekstrem (**Most-Left** untuk nilai terkecil dan **Most-Right** untuk nilai terbesar) menjadi jauh lebih terarah dan efisien [2]. Untuk mengunjungi dan mencetak seluruh elemen pada Binary Tree, digunakan tiga metode penelusuran (**Traversal**) secara rekursif [2]:
- **Pre-order (Root $\rightarrow$ Left $\rightarrow$ Right):** Mengunjungi simpul akar terlebih dahulu, lalu menelusuri cabang kiri, dan terakhir cabang kanan.
- **In-order (Left $\rightarrow$ Root $\rightarrow$ Right):** Menelusuri cabang kiri terlebih dahulu, mengunjungi simpul akar, lalu menelusuri cabang kanan. Pada BST, traversal *In-order* selalu menghasilkan urutan data dari kecil ke besar.
- **Post-order (Left $\rightarrow$ Right $\rightarrow$ Root):** Menelusuri cabang kiri dan cabang kanan terlebih dahulu, lalu mengunjungi simpul akar paling akhir.

## Guided

### 1. Implementasi Fungsi Rekursif (Pangkat 2)

#### rekursif.h
```C++
#ifndef REKURISF_H
#define REKURSIF_H

// Deklarasi fungsi rekursif pangkat 2
int pangkat_2(int x);

#endif
```

#### rekursif.cpp
```C++
#include "rekursif.h"

// Implementasi fungsi rekursif pangkat 2
int pangkat_2(int x) {
    // Kondisi khusus (base case)
    if (x == 0) {
        return 1;
    }
    // Pemanggilan fungsi itu sendiri (recursive case)
    else {
        return 2 * pangkat_2(x - 1);
    }
}
```

#### main.cpp
```C++
#include <iostream>
#include "rekursif.h"

using namespace std;

int main() {
    int x;

    cout << "Menghitung pangkat 2 secara rekursif" << endl;
    cout << "Masukkan nilai x: ";
    cin >> x;

    if (x < 0) {
        cout << "Nilai x harus lebih besar atau sama dengan 0." << endl;
    } else {
        cout << "2^" << x << " = " << pangkat_2(x) << endl;
    }

    return 0;
}
```
Program ini berfungsi untuk mendemonstrasikan cara kerja fungsi rekursif melalui perhitungan pangkat dua ($2^x$) secara modular. Cara kerjanya, fungsi `main` meminta input bilangan `x` dan memvalidasi agar nilainya tidak negatif demi mencegah pemanggilan rekursif tanpa henti. Selanjutnya, fungsi `pangkat_2` akan memanggil dirinya sendiri secara berulang dengan mengurangi nilai `x` sebesar 1 (`2 * pangkat_2(x - 1)`) hingga mencapai kondisi berhenti (*base case*) saat `x == 0` yang mengembalikan nilai `1`, lalu mengalikan seluruh hasilnya kembali hingga diperoleh nilai akhir.

### 2. Implementasi Binary Search Tree (BST) Interaktif

#### bst.h
```C++
#ifndef BST_H
#define BST_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef struct BST *node;

struct BST
{
    int angka;
    node left, right;
};

typedef node BinTree;

bool isEmpty(BinTree tree);
void createTree(BinTree &tree);
node alokasi(int angka);
void dealokasi(node nodeHapus);

void insertNode(BinTree &tree, node nodeBaru);
void searchByData(BinTree tree, int angka);
void preOrder(BinTree tree);
void inOrder(BinTree tree);
void postOrder(BinTree tree);

bool deleteNode(BinTree &tree, int angka);
node mostRight(BinTree tree);
node mostLeft(BinTree tree);
void deleteTree(BinTree &tree);
int size(BinTree tree);
int height(BinTree tree);
#endif
```

#### bst.cpp
```C++
#include "bst.h"
#include <iostream>

using namespace std;
// NOTE : parameter tree disini maksudnya merujuk ke node; baik itu node root atau node lain dari tree

bool isEmpty(BinTree tree)
{
    if (tree == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createTree(BinTree &tree)
{
    tree = Nil;
}

node alokasi(int angkaInput)
{
    node nodeBaru = new BST;
    nodeBaru->angka = angkaInput;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void dealokasi(node nodeHapus)
{
    delete nodeHapus;
}

void insertNode(BinTree &tree, node nodeBaru)
{
    if (isEmpty(tree) == true)
    {
        tree = nodeBaru;
        cout << "Node " << nodeBaru->angka << " berhasil ditambahkan ke dalam tree!" << endl;
        return;
    }
    else if (nodeBaru->angka < tree->angka)
    {
        insertNode(tree->left, nodeBaru);
    }
    else if (nodeBaru->angka > tree->angka)
    {
        insertNode(tree->right, nodeBaru);
    }
}

void searchByData(BinTree tree, int angkaCari)
{
    if (isEmpty(tree) == true)
    {
        cout << "Tree kosong!" << endl;
    }
    else
    {
        node nodeBantu = tree;
        node parent = Nil;
        bool ketemu = false;
        while (nodeBantu != Nil)
        {
            if (angkaCari < nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->left;
            }
            else if (angkaCari > nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->right;
            }
            else if (angkaCari == nodeBantu->angka)
            {
                ketemu = true;
                break;
            }
        }
        if (ketemu == false)
        {
            cout << "Data tidak ditemukan" << endl;
        }
        else if (ketemu == true)
        {
            cout << "Data ditemukan didalam tree!" << endl;
            cout << "Data Angka : " << nodeBantu->angka << endl;

            // menampilkan parentnya & pengecekan sibling
            node sibling = Nil;
            if (parent != Nil)
            {
                cout << "Parent : " << parent->angka << endl;
                if (parent->left == nodeBantu)
                {
                    sibling = parent->right;
                }
                else if (parent->right == nodeBantu)
                {
                    sibling = parent->left;
                }
            }
            else
            {
                cout << "Parent : - (node root)" << endl;
            }

            // menampilkan siblingnya
            if (sibling != Nil)
            {
                cout << "Sibling : " << sibling->angka << endl;
            }
            else
            {
                cout << "Sibling : - " << endl;
            }

            // menampilkan childnya
            if (nodeBantu->left != Nil)
            {
                cout << "Child kiri : " << nodeBantu->left->angka << endl;
            }
            else if (nodeBantu->left == Nil)
            {
                cout << "Child kiri : -" << endl;
            }
            if (nodeBantu->right != Nil)
            {
                cout << "Child kanan : " << nodeBantu->right->angka << endl;
            }
            else if (nodeBantu->right == Nil)
            {
                cout << "Child kanan : -" << endl;
            }
        }
    }
}

void preOrder(BinTree tree)
{
    if (tree == Nil)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{
    if (tree == Nil)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{
    if (tree == Nil)
    {
        return;
    }
    postOrder(tree->left);
    postOrder(tree->right);
    cout << tree->angka << " - ";
}

bool deleteNode(BinTree &tree, int angka)
{
    if (tree == Nil)
    {
        return false;
    }
    else
    {
        if (angka < tree->angka)
        {
            return deleteNode(tree->left, angka);
        }
        else if (angka > tree->angka)
        {
            return deleteNode(tree->right, angka);
        }
        else
        {
            // Case 1 : leaf
            if (tree->left == Nil && tree->right == Nil)
            {
                node tmp = tree;
                tree = Nil;
                dealokasi(tmp);
            }
            // Case 2 : hanya punya right child
            else if (tree->left == Nil)
            {
                node tmp = tree;
                tree = tree->right;
                dealokasi(tmp);
            }
            // Case 3 : hanya punya left child
            else if (tree->right == Nil)
            {
                node tmp = tree;
                tree = tree->left;
                dealokasi(tmp);
            }
            // Case 4 : punya dua child, ambil mostLeft dari subtree kanan
            else
            {
                node successor = mostLeft(tree->right);
                tree->angka = successor->angka;
                return deleteNode(tree->right, successor->angka);
            }
            return true;
        }
    }
}

node mostRight(BinTree tree)
{
    while (tree->right != Nil)
    {
        tree = tree->right;
    }
    return tree;
}

node mostLeft(BinTree tree)
{
    while (tree->left != Nil)
    {
        tree = tree->left;
    }
    return tree;
}

void deleteTree(BinTree &tree)
{
    if (isEmpty(tree) == true)
    {
        return;
    }
    else
    {
        deleteTree(tree->left);
        deleteTree(tree->right);
        dealokasi(tree);
        tree = Nil;
    }
}

int size(BinTree tree)
{
    if (isEmpty(tree) == true)
    {
        return 0;
    }
    else
    {
        return 1 + size(tree->left) + size(tree->right);
    }
}

int height(BinTree tree)
{
    if (isEmpty(tree) == true)
    {
        return -1;
    }
    else
    {
        int hl = height(tree->left);
        int hr = height(tree->right);
        int maxHeight;
        if (hl > hr)
        {
            maxHeight = hl;
        }
        else
        {
            maxHeight = hr;
        }
        return 1 + maxHeight;
    }
}
```

#### main.cpp
```C++
#include <iostream>
#include "bst.h"

using namespace std;

int main()
{
    BinTree tree;
    createTree(tree);

    int pilih, angka;

    do
    {
        cout << "========= MENU BST =========" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Search Data" << endl;
        cout << "4. Tampilkan PreOrder" << endl;
        cout << "5. Tampilkan InOrder" << endl;
        cout << "6. Tampilkan PostOrder" << endl;
        cout << "7. Size Tree (jumlah node)" << endl;
        cout << "8. Height Tree (tinggi level)" << endl;
        cout << "9. Tampilkan mostright" << endl;
        cout << "10. Tampilkan mostleft" << endl;
        cout << "11. Delete Seluruh Tree" << endl;
        cout << "0. Keluar" << endl;
        cout << "pilihan anda : ";
        cin >> pilih;
        cout << endl;

        switch (pilih)
        {
        case 1:
            cout << "Masukkan angka: ";
            cin >> angka;
            insertNode(tree, alokasi(angka));
            cout << endl;
            break;

        case 2:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dihapus: ";
                cin >> angka;
                if (deleteNode(tree, angka))
                {
                    cout << "Data " << angka << " berhasil dihapus!" << endl;
                }
                else
                {
                    cout << "Data " << angka << " tidak ditemukan!" << endl;
                }
            }
            cout << endl;
            break;

        case 3:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dicari: ";
                cin >> angka;
                searchByData(tree, angka);
            }
            cout << endl;
            break;

        case 4:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PreOrder : ";
                preOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 5:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "InOrder : ";
                inOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 6:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PostOrder : ";
                postOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 7:
            cout << "Size Tree = " << size(tree) << endl;
            cout << endl;
            break;

        case 8:
            cout << "Height Tree = " << height(tree) << endl;
            cout << endl;
            break;

        case 9:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostright : " << mostRight(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 10:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostleft : " << mostLeft(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 11:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                deleteTree(tree);
                cout << "Seluruh tree berhasil dihapus!" << endl;
            }
            cout << endl;
            break;

        case 0:
            cout << "Keluar dari program..." << endl;
            break;

        default:
            cout << "Pilihan tidak valid!" << endl;
            break;
        }

    } while (pilih != 0);

    return 0;
}
```
Program ini berfungsi untuk mendemonstrasikan pengelolaan struktur data Binary Search Tree (BST) secara lengkap melalui menu interaktif. Program ini mengimplementasikan operasi penyisipan rekursif (`insertNode`), pencarian data sekaligus menampilkan relasi *parent*, *sibling*, dan *child* (`searchByData`), tiga metode traversal (`preOrder`, `inOrder`, `postOrder`), pencarian nilai terkecil dan terbesar (`mostLeft`, `mostRight`), perhitungan jumlah simpul dan tinggi pohon (`size`, `height`), hingga penghapusan simpul tunggal dengan penanganan 4 kasus (`deleteNode`) serta penghapusan seluruh pohon secara *post-order* (`deleteTree`) agar memori terbebas dengan aman.

## Unguided

### 1. Buatlah ADT Binary Search Tree menggunakan Linked list sebagai berikut di dalam file "bstree.h":
```
Type infotype : integer
Type address : pointer to Node
Type Node : <
    info : infotype
    left, right : address
>
function alokasi ( x : infotype ) -> address
procedure insertNode ( input/output root : address, input x : infotype )
function findNode ( x : infotype, root : address ) -> address
procedure printInorder ( input root : address )
```
Buatlah implementasi ADT Binary Search Tree pada file "bstree.cpp" dan cobalah hasil implementasi ADT pada file "main.cpp".

#### bstree.h
```C++
#ifndef BSTREE_H
#define BSTREE_H

#include <iostream>
using namespace std;

#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

#endif
```

#### bstree.cpp
```C++
#include "bstree.h"

address alokasi(infotype x) {
    address P = new Node;
    P->info = x;
    P->left = Nil;
    P->right = Nil;
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}
```

#### main.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    printInorder(root);
    return 0;
}
```

### Output Unguided 1 :

##### Output 1
![Screenshot Output Unguided 1_1](https://github.com/BrilyantKeyza/109082500106_Brilyant-Keyza-Hidayat_Struktur-Data/blob/main/Pertemuan-11_Modul-10/Output/output-unguided-1.png?raw=true)

Program ini berfungsi untuk mengimplementasikan ADT Binary Search Tree (BST) berbasis pointer (*linked list*) dengan penunjuk `left` dan `right` pada setiap simpulnya. Secara cara kerjanya, fungsi `insertNode` menyisipkan data secara rekursif dengan meletakkan nilai yang lebih kecil ke cabang kiri dan nilai yang lebih besar ke cabang kanan, serta otomatis mengabaikan data duplikat (seperti angka `6` yang dimasukkan dua kali). Selain menyediakan fungsi pencarian rekursif `findNode`, program menampilkan seluruh isi pohon menggunakan traversal `printInorder` (kiri $\rightarrow$ root $\rightarrow$ kanan) sehingga menghasilkan deretan angka terurut dari kecil ke besar (`1 - 2 - 3 - 4 - 5 - 6 - 7 -`).

### 2. Buatlah fungsi untuk menghitung jumlah node, total info, dan kedalaman maksimal dengan fungsi berikut:
- `fungsi hitungJumlahNode(root : address) : integer`
- `fungsi hitungTotalInfo(root : address, start : integer) : integer`
- `fungsi hitungKedalaman(root : address, start : integer) : integer`

#### bstree.h
```C++
#ifndef BSTREE_H
#define BSTREE_H

#include <iostream>
using namespace std;

#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

// Tambahan Fungsi untuk Soal no 2
int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start = 0);
int hitungKedalaman(address root, int start);

#endif
```

#### bstree.cpp
```C++
#include "bstree.h"

address alokasi(infotype x) {
    address P = new Node;
    P->info = x;
    P->left = Nil;
    P->right = Nil;
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

// Tambahan Fungsi untuk Soal no 2
int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    } else {
        return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
    }
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    } else {
        start = start + root->info;
        start = hitungTotalInfo(root->left, start);
        start = hitungTotalInfo(root->right, start);
        return start;
    }
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    } else {
        int kiri = hitungKedalaman(root->left, start + 1);
        int kanan = hitungKedalaman(root->right, start + 1);
        if (kiri > kanan) {
            return kiri;
        } else {
            return kanan;
        }
    }
}
```

#### main.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello world!" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);

    // Tambahan Fungsi untuk Soal no 2
    printInorder(root);
    cout << "\n";
    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah node : " << hitungJumlahNode(root) << endl;
    cout << "total : " << hitungTotalInfo(root, 0) << endl;

    return 0;
}
```

### Output Unguided 2 :

##### Output 1
![Screenshot Output Unguided 2_1](https://github.com/BrilyantKeyza/109082500106_Brilyant-Keyza-Hidayat_Struktur-Data/blob/main/Pertemuan-11_Modul-10/Output/output-unguided-2.png?raw=true)

Program ini merupakan pengembangan dari ADT BST sebelumnya dengan menambahkan tiga fungsi analisis berbasis rekursif. Secara cara kerjanya, `hitungJumlahNode` menjumlahkan setiap simpul yang dikunjungi pada cabang kiri dan kanan hingga menghasilkan total `7` node, `hitungTotalInfo` mengakumulasikan seluruh nilai `info` pada setiap simpul mulai dari nilai `start` hingga menghasilkan total `28`, sedangkan `hitungKedalaman` menelusuri setiap cabang dengan menaikkan level (`start + 1`) lalu membandingkan cabang kiri dan kanan untuk mengembalikan jalur terdalam, yaitu `5`.

### 3. Print tree secara pre-order dan post-order.

#### bstree.h
```C++
#ifndef BSTREE_H
#define BSTREE_H

#include <iostream>
using namespace std;

#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);

int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start = 0);
int hitungKedalaman(address root, int start);

// Tambahan Prosedur untuk Soal no 3
void printPreorder(address root);
void printPostorder(address root);

#endif
```

#### bstree.cpp
```C++
#include "bstree.h"

address alokasi(infotype x) {
    address P = new Node;
    P->info = x;
    P->left = Nil;
    P->right = Nil;
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    } else {
        return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
    }
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    } else {
        start = start + root->info;
        start = hitungTotalInfo(root->left, start);
        start = hitungTotalInfo(root->right, start);
        return start;
    }
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    } else {
        int kiri = hitungKedalaman(root->left, start + 1);
        int kanan = hitungKedalaman(root->right, start + 1);
        if (kiri > kanan) {
            return kiri;
        } else {
            return kanan;
        }
    }
}

// Tambahan Prosedur untuk Soal no 3
void printPreorder(address root) {
    if (root != Nil) {
        cout << root->info << " - ";
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

void printPostorder(address root) {
    if (root != Nil) {
        printPostorder(root->left);
        printPostorder(root->right);
        cout << root->info << " - ";
    }
}
```

#### main.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello world!" << endl;
    address root = Nil;

    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 7);
    insertNode(root, 2);
    insertNode(root, 5);
    insertNode(root, 1);
    insertNode(root, 3);

    cout << "Pre-order  : ";
    printPreorder(root);
    cout << endl;

    cout << "Post-order : ";
    printPostorder(root);
    cout << endl;

    return 0;
}
```

### Output Unguided 3 :

##### Output 1
![Screenshot Output Unguided 3_1](https://github.com/BrilyantKeyza/109082500106_Brilyant-Keyza-Hidayat_Struktur-Data/blob/main/Pertemuan-11_Modul-10/Output/output-unguided-3.png?raw=true)

Program ini melengkapi ADT Binary Search Tree dengan menambahkan dua metode penelusuran rekursif, yaitu `printPreorder` dan `printPostorder`, untuk menelusuri struktur pohon yang dibentuk sesuai ilustrasi modul (dengan `6` sebagai *root*). Secara cara kerjanya, `printPreorder` mencetak nilai simpul saat ini terlebih dahulu sebelum menelusuri cabang kiri dan kanan (`6 - 4 - 2 - 1 - 3 - 5 - 7 -`), sedangkan `printPostorder` menuntaskan penelusuran cabang kiri dan kanan terlebih dahulu baru mencetak simpul induknya di akhir (`1 - 3 - 2 - 5 - 4 - 7 - 6 -`).

## Kesimpulan
Kesimpulannya pada praktikum Modul 10, pemahaman mengenai konsep fungsi rekursif menjadi fondasi utama untuk mengolah struktur data non-linear seperti *Tree*, khususnya *Binary Search Tree* (BST). Berbeda dengan struktur linear sebelumnya, setiap simpul pada BST memiliki dua cabang (`left` dan `right`) dengan aturan pengurutan ketat yang membuat proses penyisipan, pencarian, maupun penentuan nilai ekstrem (*most-left* dan *most-right*) menjadi jauh lebih terstruktur. Melalui pengerjaan *guided* dan *unguided*, penerapan rekursif terbukti sangat menyederhanakan operasi kompleks pada pohon—mulai dari penelusuran *Pre-order*, *In-order*, dan *Post-order*, perhitungan jumlah simpul, total nilai, serta kedalaman pohon, hingga penghapusan simpul dan pembersihan memori pohon secara menyeluruh.

## Referensi
[1] Triase. (2020). Diktat Edisi Revisi : STRUKTUR DATA. Medan: Universitas Islam Negeri Sumatera Utara.
<br>[2] Modul 10: TREE (BAGIAN PERTAMA). Modul Praktikum Struktur Data.
<br>