# <h1 align="center">Laporan Praktikum Modul 10 - TREE (BAGIAN PERTAMA)- ... </h1>
<p align="center">[Diva Zahrah Nabila] - [109082500112]</p>

## Unguided 

# Dasar Teori Queue
## 1. Konsep Rekursif
## Rekursif adalah metode pemrograman di mana sebuah subprogram (fungsi atau prosedur) memanggil dirinya sendiri secara berulang hingga mencapai kondisi berhenti tertentu. Penggunaan rekursif meningkatkan keterbacaan (readability), modularitas (modularity), dan penggunaan ulang kode (reusability) pada permasalahan yang memiliki pola berulang seperti perhitungan faktorial, perpangkatan, maupun penelusuran struktur pohon. Agar tidak terjadi pemanggilan tanpa henti (infinite recursion), setiap fungsi rekursif wajib memenuhi dua kriteria utama, yaitu memiliki kondisi khusus (base case) sebagai titik berhenti dan pemanggilan diri sendiri (recursive case) yang bergerak mendekati kondisi berhenti tersebut, meskipun dari sisi komputasi membutuhkan alokasi memori tambahan untuk menyimpan activation record.

## 2. Struktur Data Tree dan TerminologinyaTree (pohon) adalah struktur data non-linier yang merepresentasikan hubungan hierarkis antar elemen dalam bentuk graph terhubung yang tidak memiliki sirkuit. Suatu tree dapat berupa pohon kosong (empty tree) atau memiliki tepat satu simpul puncak tanpa pendahulu yang disebut root (akar), sedangkan simpul-simpul lainnya masing-masing memiliki tepat satu simpul pendahulu (parent). 
## Terminologi dasar dalam tree meliputi:   
## --Parent dan Child: Simpul pendahulu disebut parent (orang tua), sedangkan simpul di bawahnya disebut child (anak).
## --Sibling (Saudara Kandung): Simpul-simpul berbeda yang berasal dari satu parent yang sama.
## --Degree (Derajat): Jumlah child yang dimiliki oleh suatu simpul, sedangkan derajat maksimum dari seluruh simpul menjadi derajat dari tree tersebut.
## --Leaf (Daun) dan Internal Node: Simpul yang memiliki derajat nol (tidak punya anak) disebut leaf, sedangkan simpul yang memiliki minimal satu anak disebut internal node.
## --Path (Lintasan) dan Height/Depth (Tinggi/Kedalaman): Path adalah urutan simpul yang dilalui dari satu simpul ke simpul tujuan, sedangkan height atau depth menyatakan jumlah maksimum tingkat/simpul pada cabang terdalam di dalam tree.

## 3. Binary Tree dan Binary Search Tree (BST)
## Binary Tree adalah jenis tree yang setiap simpulnya hanya diperbolehkan memiliki maksimal dua anak, yaitu anak kiri (left child) dan anak kanan (right child). Salah satu bentuk khusus dari Binary Tree yang paling sering digunakan untuk pencarian data adalah Binary Search Tree (BST). BST memiliki aturan pengurutan nilai yang ketat: seluruh nilai pada left subtree harus lebih kecil daripada nilai parent-nya, dan seluruh nilai pada right subtree harus lebih besar daripada nilai parent-nya

## 4. 4. Operasi Dasar dan Traversal pada BST
## Operasi utama yang dilakukan pada Binary Search Tree meliputi:   
## --Insert: Menyisipkan simpul baru mulai dari root; jika nilainya lebih kecil maka diarahkan ke cabang kiri, dan jika lebih besar maka diarahkan ke cabang kanan hingga menemukan posisi kosong.
## --Search: Mencari data dengan membandingkan nilai target terhadap simpul saat ini secara berulang ke kiri atau ke kanan hingga data ditemukan atau penunjuk mencapai NULL.
## --Delete: Menghapus simpul berdasarkan tiga kondisi, yaitu langsung menghapus jika simpul berupa leaf, menggantikan posisi dengan anaknya jika memiliki 1 child, atau menggantikannya dengan nilai terbesar dari left subtree (most-right kiri) maupun nilai terkecil dari right subtree (most-left kanan) jika memiliki 2 child.
## --Most-Left dan Most-Right: Most-left menelusuri cabang kiri terus-menerus untuk mendapatkan nilai terkecil, sedangkan most-right menelusuri cabang kanan terus-menerus untuk mendapatkan nilai terbesar pada BST.
## --Traversal (Penelusuran): Metode mengunjungi seluruh simpul pada binary tree secara rekursif yang terbagi menjadi tiga urutan, yaitu Pre-Order (Root – Left – Right), In-Order (Left – Root – Right, yang pada BST menghasilkan data terurut menaik), dan Post-Order (Left – Right – Root).


# GUIDED 1
### bst.h: 

```cpp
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

### bst.cpp:
```cpp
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

### main.cpp:
```cpp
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
### Penjelasan Program: Program ini mengimplementasikan struktur data Binary Search Tree (BST) berbasis pointer dinamis yang terbagi secara modular ke dalam berkas bst.h, bst.cpp, dan main.cpp. Berkas bst.h berfungsi sebagai cetak biru ADT yang mendefinisikan struktur simpul BST dengan atribut data angka serta penunjuk cabang left dan right beserta seluruh prototipe fungsinya, sedangkan bst.cpp memuat implementasi algoritma pengelolaan pohon secara rekursif maupun iteratif—mencakup inisialisasi dan alokasi memori, penyisipan data terurut (insertNode), pencarian simpul beserta relasi parent, sibling, dan child-nya (searchByData), penghapusan simpul dengan penanganan empat kasus kondisi (deleteNode), penelusuran Pre-Order, In-Order, dan Post-Order, hingga perhitungan jumlah simpul (size), tinggi pohon (height), nilai ekstrem (mostLeft dan mostRight), serta pembersihan memori keseluruhan pohon (deleteTree). Seluruh fungsi tersebut kemudian dihubungkan ke dalam main.cpp melalui antarmuka menu interaktif berbasis perulangan do-while dan percabangan switch-case, sehingga pengguna dapat menguji dan mengamati seluruh operasi manipulasi maupun penelusuran BST secara langsung hingga memilih keluar dari program.





# UNGUIDED
### 1. bstree.h
```cpp
#ifndef BSTREE_H
#define BSTREE_H

#include <iostream>
using namespace std;

#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node
{
    infotype info;
    address left;
    address right;
};

// Prototipe Latihan 1
address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);
void InOrder(address root);

// Prototipe Latihan 2
int hitungJumlahNode(address root);
int hitungNode(address root);
int hitungTotalInfo(address root, int start);
int hitungTotal(address root);
int hitungKedalaman(address root, int start);

// Prototipe Latihan 3
void printPreorder(address root);
void preOrder(address root);
void printPostorder(address root);
void postOrder(address root);

#endif
```


### Penjelasan: bstree.h berperan sebagai cetak biru ADT Binary Search Tree yang mendefinisikan konstanta Nil, tipe data elemen infotype bertipe integer, tipe penunjuk address, serta struktur Node yang memiliki atribut nilai info dan dua pointer cabang left serta right. Berkas ini juga mendeklarasikan seluruh prototipe primitif untuk memenuhi kebutuhan Latihan 1 hingga Latihan 3, mencakup alokasi memori dinamis (alokasi), penyisipan serta pencarian simpul (insertNode, findNode), penelusuran pohon (printInorder, printPreorder, printPostorder), hingga fungsi perhitungan statistik pohon (hitungJumlahNode, hitungTotalInfo, dan hitungKedalaman) beserta alias pemanggilannya agar kompatibel dengan seluruh fungsi utama pada modul.



### 2. bstree.cpp

```cpp
#include "bstree.h"

// ================= LATIHAN 1 =================
address alokasi(infotype x)
{
    address P = new Node;
    P->info = x;
    P->left = Nil;
    P->right = Nil;
    return P;
}

void insertNode(address &root, infotype x)
{
    if (root == Nil)
    {
        root = alokasi(x);
    }
    else if (x < root->info)
    {
        insertNode(root->left, x);
    }
    else if (x > root->info)
    {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root)
{
    if (root == Nil || root->info == x)
    {
        return root;
    }
    else if (x < root->info)
    {
        return findNode(x, root->left);
    }
    else
    {
        return findNode(x, root->right);
    }
}

void printInorder(address root)
{
    if (root != Nil)
    {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

void InOrder(address root)
{
    printInorder(root);
}

// ================= LATIHAN 2 =================
int hitungJumlahNode(address root)
{
    if (root == Nil)
    {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungNode(address root)
{
    return hitungJumlahNode(root);
}

int hitungTotalInfo(address root, int start)
{
    if (root == Nil)
    {
        return start;
    }
    int totalKiri = hitungTotalInfo(root->left, 0);
    int totalKanan = hitungTotalInfo(root->right, 0);
    return start + root->info + totalKiri + totalKanan;
}

int hitungTotal(address root)
{
    return hitungTotalInfo(root, 0);
}

int hitungKedalaman(address root, int start)
{
    if (root == Nil)
    {
        return start;
    }
    int kedalamanKiri = hitungKedalaman(root->left, start + 1);
    int kedalamanKanan = hitungKedalaman(root->right, start + 1);
    if (kedalamanKiri > kedalamanKanan)
    {
        return kedalamanKiri;
    }
    else
    {
        return kedalamanKanan;
    }
}

// ================= LATIHAN 3 =================
void printPreorder(address root)
{
    if (root != Nil)
    {
        cout << root->info << " - ";
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

void preOrder(address root)
{
    printPreorder(root);
}

void printPostorder(address root)
{
    if (root != Nil)
    {
        printPostorder(root->left);
        printPostorder(root->right);
        cout << root->info << " - ";
    }
}

void postOrder(address root)
{
    printPostorder(root);
}   
```


### Penjelasan: bstree.cpp mengimplementasikan seluruh operasi Binary Search Tree menggunakan pendekatan rekursif agar penelusuran setiap cabang berlangsung ringkas dan terstruktur. Pada bagian Latihan 1, fungsi insertNode menempatkan nilai baru ke cabang kiri jika lebih kecil dari root dan ke cabang kanan jika lebih besar (sekaligus mengabaikan nilai duplikat), findNode mencari alamat simpul secara biner, dan printInorder mencetak isi pohon secara menaik (Left – Root – Right). Pada bagian Latihan 2, fungsi hitungJumlahNode menjumlahkan seluruh simpul aktif, hitungTotalInfo mengakumulasikan seluruh nilai info di dalam pohon, dan hitungKedalaman membandingkan kedalaman sub-pohon kiri dan kanan untuk mengembalikan level terdalam. Sementara itu, bagian Latihan 3 melengkapi metode penelusuran pohon dengan printPreorder (Root – Left – Right) dan printPostorder (Left – Right – Root).



### 3. main1.cpp

```cpp
#include <iostream>
#include "bstree.h"

using namespace std;

int main()
{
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

    InOrder(root);
    cout << endl;

    return 0;
}
```


### Penjelasan: main1.cpp pada Latihan 1 menguji pembentukan dasar Binary Search Tree dimulai dari inisialisasi root bernilai Nil. Program kemudian menyisipkan delapan angka (1, 2, 6, 4, 5, 3, 6, 7) secara berurutan menggunakan prosedur insertNode, di mana angka 6 yang dimasukkan dua kali otomatis hanya disimpan satu kali sesuai aturan keunikan kunci pada BST. Setelah seluruh simpul terbentuk, program memanggil traversal InOrder(root) yang menelusuri cabang kiri, akar, lalu cabang kanan sehingga menghasilkan deretan angka terurut menaik 1 - 2 - 3 - 4 - 5 - 6 - 7 - di layar terminal.



### 4. main2.cpp

```cpp
#include <iostream>
#include "bstree.h"

using namespace std;

int main()
{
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

    InOrder(root);
    cout << "\n";
    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah Node: " << hitungNode(root) << endl;
    cout << "total: " << hitungTotal(root) << endl;

    return 0;
}
```


### Penjelasan: main2.cpp pada Latihan 2 memperluas pengujian pohon dari Latihan 1 dengan menambahkan pemanggilan tiga fungsi rekursif untuk menganalisis struktur dan akumulasi data di dalam Binary Search Tree. Setelah menampilkan urutan traversal InOrder (1 - 2 - 3 - 4 - 5 - 6 - 7 -), program mengeksekusi hitungKedalaman(root, 0) yang menghasilkan kedalaman maksimum 5 (jalur terpanjang dari simpul 1 hingga 3 atau 5), hitungNode(root) yang menghitung total simpul sebanyak 7, serta hitungTotal(root) yang menjumlahkan seluruh nilai simpul dari 1 sampai 7 sehingga menghasilkan total 28



### 5. main3.cpp

```cpp
#include <iostream>
#include "bstree.h"

using namespace std;

int main()
{
    cout << "Hello world!" << endl;
    address root = Nil;


    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 7);
    insertNode(root, 2);
    insertNode(root, 5);
    insertNode(root, 1);
    insertNode(root, 3);

    cout << "Pre-Order  : ";
    printPreorder(root);
    cout << endl;

    cout << "In-Order   : ";
    printInorder(root);
    cout << endl;

    cout << "Post-Order : ";
    printPostorder(root);
    cout << endl;

    return 0;
}
```


### Penjelasan: main3.cpp pada Latihan 3 mengimplementasikan dan menguji penelusuran Binary Search Tree menggunakan metode Pre-Order dan Post-Order berdasarkan ilustrasi struktur pohon pada Gambar 10-18 di modul. Dengan menyisipkan angka 6 sebagai root diikuti oleh 4, 7, 2, 5, 1, 3, program membangun pohon biner seimbang lalu menelusurinya dalam dua urutan berbeda: printPreorder mengunjungi simpul induk terlebih dahulu sebelum cabang kiri dan kanan sehingga menghasilkan 6 - 4 - 2 - 1 - 3 - 5 - 7 -, sedangkan printPostorder mengunjungi seluruh cabang anak kiri dan kanan terlebih dahulu sebelum mencetak simpul induk sehingga menghasilkan 1 - 3 - 2 - 5 - 4 - 7 - 6 -.



### Output :
### Output :
![Screenshot Output Latihan 1](./output/LATIHAN1.png)
![Screenshot Output Latihan 2](./output/LATIHAN2.png)
![Screenshot Output Latihan 3](./output/LATIHAN3.png)

## PENJELASAN PROGRAM
[Ketiga program latihan di atas dibangun di atas satu fondasi Abstract Data Type (ADT) Binary Search Tree yang sama pada berkas bstree.h dan bstree.cpp, namun memiliki fokus pengujian bertahap pada masing-masing main.cpp. Program Latihan 1 berfokus pada pembentukan struktur dasar pohon biner terurut menggunakan alokasi pointer dinamis dan membuktikan bahwa traversal In-Order selalu menghasilkan urutan data yang terurut menaik dari nilai terkecil hingga terbesar. Program Latihan 2 melanjutkan pemanfaatan sifat rekursif pohon untuk menghitung atribut struktural dan matematis, yakni menentukan kedalaman maksimum cabang, menghitung banyaknya simpul yang tersimpan, serta menjumlahkan keseluruhan nilai di dalam pohon. Program Latihan 3 melengkapi pemahaman penelusuran pohon dengan membandingkan hasil kunjungan simpul melalui metode Pre-Order (berbasis akar terlebih dahulu) dan Post-Order (berbasis cabang anak terlebih dahulu) pada struktur pohon biner yang telah ditentukan.]

# Kesimpulan
[Praktikum Modul 10 ini menunjukkan bahwa Tree, khususnya Binary Search Tree (BST), merupakan struktur data non-linier yang sangat efektif untuk mengorganisasi data secara hierarkis dengan aturan nilai cabang kiri selalu lebih kecil dan cabang kanan selalu lebih besar daripada simpul induknya. Pemanfaatan konsep rekursif terbukti menyederhanakan penulisan kode pada hampir seluruh operasi BST—mulai dari penyisipan simpul, pencarian data, perhitungan jumlah simpul, kedalaman pohon, hingga penelusuran Pre-Order, In-Order, dan Post-Order—karena setiap sub-pohon memiliki struktur yang identik dengan pohon utamanya.]


### Referensi
### Modul Praktikum Struktur Data — Modul 10: Tree


