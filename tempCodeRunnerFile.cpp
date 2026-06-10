#include <iostream>
#include <vector>
#include <list>
#include <string>

using namespace std;

// =======================
// Struktur Data Lokasi
// =======================
struct Lokasi {
    int kode_unik;
    string nama;
    string alamat;
    int jumlah_vaksin;
};

// =======================
// Merge Sort Berdasarkan Jumlah Vaksin
// =======================
void merge(vector<Lokasi>& data, int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;
    vector<Lokasi> L(n1), R(n2);

    for (int i = 0; i < n1; i++) L[i] = data[l + i];
    for (int j = 0; j < n2; j++) R[j] = data[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i].jumlah_vaksin <= R[j].jumlah_vaksin)
            data[k++] = L[i++];
        else
            data[k++] = R[j++];
    }

    while (i < n1) data[k++] = L[i++];
    while (j < n2) data[k++] = R[j++];
}

void mergeSort(vector<Lokasi>& data, int l, int r) {
    if (l < r) {
        int m = (l + r) / 2;
        mergeSort(data, l, m);
        mergeSort(data, m + 1, r);
        merge(data, l, m, r);
    }
}

// =======================
// Binary Search Berdasarkan Kode Unik
// =======================
int binarySearch(const vector<Lokasi>& data, int kode) {
    int left = 0, right = data.size() - 1;
    while (left <= right) {
        int mid = (left + right) / 2;
        if (data[mid].kode_unik == kode)
            return mid;
        else if (data[mid].kode_unik < kode)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return -1;
}

// =======================
// Hash Table dengan Chaining
// =======================
const int HASH_SIZE = 1000;

class HashTable {
    list<Lokasi> table[HASH_SIZE];

    int hashFunction(int kode) {
        return kode % HASH_SIZE;
    }

public:
    void insert(Lokasi lokasi) {
        int index = hashFunction(lokasi.kode_unik);
        table[index].push_back(lokasi);
    }

    Lokasi* search(int kode) {
        int index = hashFunction(kode);
        for (auto& loc : table[index]) {
            if (loc.kode_unik == kode)
                return &loc;
        }
        return nullptr;
    }
};

// =======================
// Tree Hirarki Wilayah (N-ary Tree)
// =======================
struct TreeNode {
    string nama_wilayah;
    vector<TreeNode*> anak;

    TreeNode(string nama) : nama_wilayah(nama) {}

    void tambahAnak(TreeNode* node) {
        anak.push_back(node);
    }
};

void tampilkanTree(TreeNode* node, int depth = 0) {
    if (!node) return;
    cout << string(depth * 2, '-') << " " << node->nama_wilayah << endl;
    for (auto anak : node->anak) {
        tampilkanTree(anak, depth + 1);
    }
}

// =======================
// Tampilkan Daftar Lokasi
// =======================
void tampilkanLokasi(const vector<Lokasi>& data) {
    for (const auto& loc : data) {
        cout << loc.kode_unik << " | " << loc.nama << " | "
             << loc.alamat << " | Vaksin: " << loc.jumlah_vaksin << endl;
    }
}

// =======================
// Main Program
// =======================
int main() {
    vector<Lokasi> lokasiList = {
        {10234, "Puskesmas A", "Jl. A No.1", 150},
        {10345, "Klinik B", "Jl. B No.2", 80},
        {10999, "RS C", "Jl. C No.3", 250},
        {10111, "Puskesmas D", "Jl. D No.4", 90}
    };

    // 1. Sorting Berdasarkan Jumlah Vaksin
    cout << "\n== Lokasi Sebelum Sorting ==" << endl;
    tampilkanLokasi(lokasiList);

    mergeSort(lokasiList, 0, lokasiList.size() - 1);

    cout << "\n== Lokasi Setelah Sorting (Jumlah Vaksin ASC) ==" << endl;
    tampilkanLokasi(lokasiList);

    // 2. Searching dengan Binary Search
    int kodeDicari = 10345;
    int index = binarySearch(lokasiList, kodeDicari);
    if (index != -1) {
        cout << "\n[Binary Search] Ditemukan: "
             << lokasiList[index].nama << " | Vaksin: "
             << lokasiList[index].jumlah_vaksin << endl;
    } else {
        cout << "\n[Binary Search] Lokasi dengan kode " << kodeDicari << " tidak ditemukan." << endl;
    }

    // 3. Hash Table Insertion dan Search
    HashTable ht;
    for (const auto& loc : lokasiList)
        ht.insert(loc);

    Lokasi* hasil = ht.search(10111);
    if (hasil)
        cout << "\n[Hashing] Ditemukan: " << hasil->nama << " | Vaksin: " << hasil->jumlah_vaksin << endl;
    else
        cout << "\n[Hashing] Data tidak ditemukan." << endl;

    // 4. Tree Struktur Wilayah
    cout << "\n== Struktur Wilayah Distribusi ==" << endl;
    TreeNode* kota = new TreeNode("Kota Jakarta");
    TreeNode* kecamatan = new TreeNode("Kecamatan Gambir");
    TreeNode* kelurahan = new TreeNode("Kelurahan Petojo");
    TreeNode* lokasiDistribusi = new TreeNode("Puskesmas A");

    kelurahan->tambahAnak(lokasiDistribusi);
    kecamatan->tambahAnak(kelurahan);
    kota->tambahAnak(kecamatan);

    tampilkanTree(kota);

    // Bersihkan memori (opsional, karena program berakhir)
    delete lokasiDistribusi;
    delete kelurahan;
    delete kecamatan;
    delete kota;

    return 0;
}
