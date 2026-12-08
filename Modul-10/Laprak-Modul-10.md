# <h1 align="center">Laporan Praktikum Modul 10 - Tree (Bagian Pertama) </h1>
<p align="center">Sarah Maulidya Natasyah - 109082530023</p>

## Dasar Teori
### A. Rekursif <br/>
Rekursif adalah cara menyelesaikan masalah dengan fungsi yang memanggil dirinya sendiri untuk bagian masalah yang lebih kecil [1][2]. Fungsi rekursif harus punya kondisi khusus yang menghentikan pemanggilan, dan pemanggilan diri sendiri yang dijalankan selama kondisi khusus belum terpenuhi [1]. Penulisannya biasanya lebih singkat, tetapi memerlukan memori dan waktu lebih banyak untuk menyimpan activation record [1].

### B. Pengertian Tree <br/>
Tree adalah struktur data non-linear yang digambarkan sebagai graph terhubung tanpa sirkuit [1]. Tree hanya punya satu node tanpa pendahulu yang disebut akar (root), dan semua node lainnya hanya punya satu pendahulu [1]. Beberapa istilah pada tree [1]:

- Parent dan child: node yang berada langsung di atas dan di bawah suatu node.
- Sibling: node yang punya parent yang sama.
- Degree: jumlah anak pada sebuah node.
- Leaf: node yang tidak punya anak.
- Height: jumlah node pada cabang terpanjang di tree.

### C. Binary Tree<br/>
Binary tree adalah tree yang setiap node-nya punya paling banyak dua anak [1]. Jenis-jenisnya:
- Complete binary tree: setiap level terisi penuh, kecuali mungkin level terakhir yang diisi dari kiri [2]. Jika indeks dimulai dari 1, untuk node di indeks K, anak kirinya di 2K, anak kanannya di 2K + 1, dan parent-nya di ⌊K/2⌋ [2].
- Extended binary tree: setiap node punya tepat 0 atau 2 anak [1].
- Binary Search Tree (BST): semua nilai di subtree kiri lebih kecil dari node, dan semua nilai di subtree kanan lebih besar [1][2].
- AVL tree: BST dengan selisih tinggi subtree kiri dan kanan paling besar 1 [1].
- Heap: complete binary tree yang pada min heap parent-nya lebih kecil dari anaknya, dan pada max heap lebih besar [1].

### D. Operasi dalam Binary Search Tree <br/>
- Insert: jika nilai lebih kecil dari node saat ini, dimasukkan ke left subtree, jika lebih besar ke right subtree [1].
- Search: dimulai dari root, nilai yang dicari dibandingkan dengan node saat ini lalu pindah ke anak kiri atau kanan, sampai ketemu atau pointer bernilai Nil [1].
- Delete: node daun langsung dihapus. Node dengan satu anak digantikan oleh anaknya. Node dengan dua anak diganti dengan nilai terbesar di left subtree atau nilai terkecil di right subtree [1].
- Most-left dan most-right: node paling kiri adalah nilai terkecil, dan node paling kanan adalah nilai terbesar pada BST [1].
### E. Traversal pada Binary Tree <br/>
Traversal adalah proses mengunjungi seluruh node pada tree. Dengan root R, subtree kiri T1, dan subtree kanan T2, urutannya [1]:
- Pre-order: R, T1, T2.
- In-order: T1, R, T2.
- Post-order: T1, T2, R.

Pada BST, traversal in-order menghasilkan data yang terurut naik [2].

## Guided
### 1. Rekursif
#### a. File rekursif.h 
```C++
#ifndef REKURSIF_H
#define REKURSIF_H

int pangkat_2(int x);

#endif
```
#### b. File rekursif.cpp
```C++
#include "rekursif.h"

int pangkat_2(int x) {
    if (x == 0) {
        return 1;
    } else {
        return 2 * pangkat_2(x -1);
    }
}
```
#### c. File main.cpp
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
Program ini menggunakan fungsi rekursif untuk menghitung perpangkatan 2 berdasarkan nilai x yang dimasukkan pengguna. Fungsi `pangkat_2` memiliki kondisi dasar ketika x bernilai 0, yaitu menghasilkan 1. Jika x lebih dari 0, fungsi akan memanggil dirinya sendiri dengan nilai x dikurangi 1 hingga mencapai kondisi dasar. Hasil akhirnya ditampilkan sebagai nilai 2 pangkat x, sedangkan input negatif akan ditolak.

### 2. Tree
#### a. File bst.h 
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
#### b. File bst.cpp 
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
    if (tree == Nil)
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
{ // tengah - kiri - kanan atau root - child kiri - child kanan
    if (tree == Nil)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{ // kiri - tengah - kanan atau child kiri - root - child kanan
    if (tree == Nil)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{ // kiri - kanan - tengah atau child kiri - child kanan - root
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
        return false; // data tidak ditemukan di subtree ini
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
            // jika node yang mau dihapus ditemukan
            // Case 1 : node yang mau dihapus adalah leaf
            if (tree->left == Nil && tree->right == Nil)
            {
                node tmp = tree;
                tree = Nil;
                dealokasi(tmp);
            }
            // Case 2 : node yang mau dihapus hanya punya right child
            else if (tree->left == Nil)
            {
                node tmp = tree;
                tree = tree->right;
                dealokasi(tmp);
            }
            // Case 3 : node yang mau dihapus hanya punya left child
            else if (tree->right == Nil)
            {
                node tmp = tree;
                tree = tree->left;
                dealokasi(tmp);
            }
            // Case 4 : jika node yang mau dihapus punya dua child, maka ambil mostleft dari subtree kanan untuk menggantikan node yang mau dihapus
            else
            {
                // mostleft dari subtree kanan = node successor (node penerus)
                node successor = mostLeft(tree->right);
                // salin data successor ke node saat ini
                tree->angka = successor->angka;
                // hapus successor pada subtree kanan
                return deleteNode(tree->right, successor->angka);
            }
            return true; // berhasil dihapus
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
    if (tree == Nil)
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
{ // mengembalikan jumlah semua node
    if (isEmpty(tree) == true)
    {
        return 0;
    }
    else
    {
        return 1 + size(tree->left) + size(tree->right);
    }
    cout << endl;
}

int height(BinTree tree)
{ // mengembalikan jumlah level tree
    if (isEmpty(tree) == true)
    {
        return -1; // tree kosong jika height = -1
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
    cout << endl;
}
```
#### c. File main.cpp 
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
Program ini menggunakan Binary Search Tree untuk mengelola data angka. `insertNode()` menaruh nilai lebih kecil di kiri dan lebih besar di kanan. `searchByData()` mencari data sekaligus menampilkan parent, sibling, dan child-nya. `preOrder()`, `inOrder()`, dan `postOrder()` menampilkan isi tree dengan urutan kunjungan berbeda. `deleteNode()` menangani empat kasus, yaitu leaf langsung dihapus, node yang hanya punya anak kanan digantikan anak kanannya, node yang hanya punya anak kiri digantikan anak kirinya, dan node dengan dua anak nilainya diganti dengan nilai successor lalu successor itu dihapus. `size()` menghitung jumlah node, `height()` menghitung tinggi dalam jumlah edge, `mostLeft()` dan `mostRight()` mencari nilai terkecil dan terbesar, dan `deleteTree()` menghapus seluruh node.

## Unguided 

### 1. Buatlah ADT Binary Search Tree menggunakan Linked list sebagai berikut di dalam file “bstree.h”:
```C++
Type infotype: integer
Type address : pointer to Node
Type Node: <
    info : infotype
    left, right : address
>
    function alokasi( x : infotype ) → address
procedure insertNode( input/output root : address,
    input x : infotype )
function findNode( x : infotype, root : address )→address
procedure InOrder( input root : address )
```
Buatlah implementasi ADT Binary Search Tree pada file “bstree.cpp” dan cobalah hasil implementasi ADT pada file “main.cpp”
```C++
#include <iostream>
#include "bstree.h"

using namespace std;
int main() {
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root,1);
    insertNode(root,2);
    insertNode(root,6);
    insertNode(root,4);
    insertNode(root,5);
    insertNode(root,3);
    insertNode(root,6);
    insertNode(root,7);
    InOrder(root);
    return 0;
}
```
Contoh output:
```C++
Hello world!
1 - 2 - 3 - 4 - 5 - 6 - 7 -
Process returned 0 (0x0) execution time : 0.017 s
Press any key to continue.
```
#### a. File bstree.h
```C++
#ifndef BSTREE_H_INCLUDED
#define BSTREE_H_INCLUDED
#define Nil NULL

#include <iostream>
using namespace std;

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
void InOrder(address root);

#endif
```
#### b. File bstree.cpp
```C++
#include "bstree.h"

address alokasi(infotype x) {
    address p = new Node;
    p->info = x;
    p->left = Nil;
    p->right = Nil;
    return p;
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
    }
    if (x < root->info) {
        return findNode(x, root->left);
    }
    return findNode(x, root->right);
}

void InOrder(address root) {
    if (root != Nil) {
        InOrder(root->left);
        cout << root->info << " - ";
        InOrder(root->right);
    }
}
```
#### c. File main.cpp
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
    InOrder(root);
    return 0;
}
```
### Output Unguided 1 :

##### Output 1
![Screenshot Output Unguided 1](https://github.com/sarahmaulidya/109082530023_Sarah-Maulidya-Natasyah_Struktur-Data/blob/main/Modul-10/Screenshot_Output/Output-Unguided-1.png?raw=true)

Program ini membuat ADT Binary Search Tree dengan linked list. `alokasi` membuat node baru dengan `left` dan `right` bernilai `Nil`. `insertNode` berjalan rekursif yaitu jika root masih `Nil`, node baru ditaruh di situ, jika nilainya lebih kecil lanjut ke `left`, dan jika lebih besar lanjut ke `right`. Nilai yang sama diabaikan. `findNode` mencari dengan aturan yang sama dan mengembalikan alamat node, atau `Nil` jika tidak ada. `InOrder` mencetak `left`, node, lalu `right` sehingga hasilnya terurut naik. Dari data 1, 2, 6, 4, 5, 3, 6, 7, angka 6 yang kedua tidak masuk, jadi tree berisi 7 node dan outputnya 1 - 2 - 3 - 4 - 5 - 6 - 7.

### 2. Buatlah fungsi untuk menghitung jumlah node dengan fungsi berikut.
➢ fungsi hitungJumlahNode( root:address ) : integer
/* fungsi mengembalikan integer banyak node yang ada di dalam BST*/
➢ fungsi hitungTotalInfo( root:address, start:integer ) : integer
/* fungsi mengembalikan jumlah (total) info dari node-node yang ada di dalam BST*/
➢ fungsi hitungKedalaman( root:address, start:integer ) : integer
/* fungsi rekursif mengembalikan integer kedalaman maksimal dari binary tree */
```C++
int main() {
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root,1);
    insertNode(root,2);
    insertNode(root,6);
    insertNode(root,4);
    insertNode(root,5);
    insertNode(root,3);
    insertNode(root,6);
    insertNode(root,7);
    InOrder(root);
    cout<<"\n";
    cout<<"kedalaman : "<<hitungKedalaman(root,0)<<endl;
    cout<<"jumlah Node : "<<hitungNode(root)<<endl;
    cout<<"total : "<<hitungTotal(root)<<endl;
    return 0;
}
```
Contoh output:
```C++
Hello world!
1 - 2 - 3 - 4 - 5 - 6 - 7 -
kedalaman : 5
jumlah node : 7
total : 28
```
#### a. File bstree.h
```C++
#ifndef BSTREE_H_INCLUDED
#define BSTREE_H_INCLUDED
#define Nil NULL

#include <iostream>
using namespace std;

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
void InOrder(address root);
int hitungNode(address root);
int hitungTotal(address root, int start);
int hitungKedalaman(address root, int start);

#endif
```
#### b. File bstree.cpp
```C++
#include "bstree.h"

address alokasi(infotype x) {
    address p = new Node;
    p->info = x;
    p->left = Nil;
    p->right = Nil;
    return p;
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
    }
    if (x < root->info) {
        return findNode(x, root->left);
    }
    return findNode(x, root->right);
}

void InOrder(address root) {
    if (root != Nil) {
        InOrder(root->left);
        cout << root->info << " - ";
        InOrder(root->right);
    }
}

int hitungNode(address root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + hitungNode(root->left) + hitungNode(root->right);
}

int hitungTotal(address root, int start) {
    if (root == Nil) {
        return start;
    }
    start = start + root->info;
    start = hitungTotal(root->left, start);
    return hitungTotal(root->right, start);
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int kiri = hitungKedalaman(root->left, start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);
    if (kiri > kanan) {
        return kiri;
    }
    return kanan;
}
```
#### c. File main.cpp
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
    InOrder(root);
    cout << "\n";
    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah node : " << hitungNode(root) << endl;
    cout << "total : " << hitungTotal(root, 0) << endl;
    return 0;
}
```
### Output Unguided 2 :

##### Output 1
![Screenshot Output Unguided 2](https://github.com/sarahmaulidya/109082530023_Sarah-Maulidya-Natasyah_Struktur-Data/blob/main/Modul-10/Screenshot_Output/Output-Unguided-2.png?raw=true)

Program ini menambahkan tiga fungsi rekursif pada ADT dari soal 1. `hitungNode` mengembalikan 0 jika root `Nil`, selain itu 1 ditambah jumlah node di `left` dan `right`. `hitungTotal` menambahkan info node ke `start`, lalu meneruskannya ke `left` dan `right`. `hitungKedalaman` menambah `start` setiap turun level lalu mengambil nilai terbesar dari kiri dan kanan, sehingga yang dihitung adalah jumlah node pada jalur terpanjang. Hasilnya kedalaman 5 (jalur 1, 2, 6, 4, 3), jumlah node 7, dan total 28 karena angka 6 yang kedua tidak masuk tree. Kedalaman ini beda dengan `height` pada guided yang menghitung edge, yang hasilnya 4 untuk tree yang sama.

### 3. Print tree secara pre-order dan post-order.
![Screenshot Ilustrasi Tree](https://github.com/sarahmaulidya/109082530023_Sarah-Maulidya-Natasyah_Struktur-Data/blob/main/Modul-10/Unguided/Ilustrasi-Tree-Nomor-3.png?raw=true)
#### a. File bstree.h
```C++
#ifndef BSTREE_H_INCLUDED
#define BSTREE_H_INCLUDED
#define Nil NULL

#include <iostream>
using namespace std;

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
void InOrder(address root);
int hitungNode(address root);
int hitungTotal(address root, int start);
int hitungKedalaman(address root, int start);
void printPreorder(address root);
void printPostorder(address root);

#endif
```
#### b. File bstree.cpp
```C++
#include "bstree.h"

address alokasi(infotype x) {
    address p = new Node;
    p->info = x;
    p->left = Nil;
    p->right = Nil;
    return p;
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
    }
    if (x < root->info) {
        return findNode(x, root->left);
    }
    return findNode(x, root->right);
}

void InOrder(address root) {
    if (root != Nil) {
        InOrder(root->left);
        cout << root->info << " - ";
        InOrder(root->right);
    }
}

int hitungNode(address root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + hitungNode(root->left) + hitungNode(root->right);
}

int hitungTotal(address root, int start) {
    if (root == Nil) {
        return start;
    }
    start = start + root->info;
    start = hitungTotal(root->left, start);
    return hitungTotal(root->right, start);
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int kiri = hitungKedalaman(root->left, start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);
    if (kiri > kanan) {
        return kiri;
    }
    return kanan;
}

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
#### c. File main.cpp
```C++
#include <iostream>
#include "bstree.h"
using namespace std;

int main() {
    cout << "Hello World" << endl;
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
![Screenshot Output Unguided 3](https://github.com/sarahmaulidya/109082530023_Sarah-Maulidya-Natasyah_Struktur-Data/blob/main/Modul-10/Screenshot_Output/Output-Unguided-3.png?raw=true)

Program ini menambahkan `printPreorder` dan `printPostorder` yang sama-sama rekursif dan hanya beda urutan mencetak. Pre-order mencetak node, lalu `left`, lalu `right`. Post-order mencetak `left`, lalu `right`, baru node. Tree dari data 6, 4, 7, 2, 5, 1, 3 sama dengan Gambar 10-18. Pre-order menghasilkan 6 - 4 - 2 - 1 - 3 - 5 - 7, dan post-order menghasilkan 1 - 3 - 2 - 5 - 4 - 7 - 6 karena root dicetak paling akhir.

## Kesimpulan
Dari praktikum ini dapat disimpulkan bahwa Binary Search Tree menyimpan data dengan aturan nilai lebih kecil di left dan nilai lebih besar di right, sehingga hasil traversal in-order selalu terurut naik. Operasi pada tree seperti insert, pencarian, hitung jumlah node, total info, kedalaman, dan traversal dapat dibuat secara rekursif karena setiap subtree juga merupakan tree. Tiga jenis traversal (pre-order, in-order, post-order) hanya berbeda pada urutan mencetak node terhadap kedua anaknya.

## Referensi
[1] Informatics Lab, "Modul 10: Tree (Bagian Pertama)," in Modul Praktikum Struktur Data. Bandung, Indonesia: Fakultas Informatika, Telkom University, n.d., pp. 77-89.
<br>[2] M. T. Goodrich, R. Tamassia, and D. M. Mount, Data Structures and Algorithms in C++, 2nd ed. Hoboken, NJ, USA: Wiley, 2011.