#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// 1. TIPE BENTUKAN (INFO ELEMENT)
struct Gudang {
    string id;
    string nama;
    string kota;
    int kapasitas;
};

struct Produk {
    string id;
    string nama;
    string kategori;
    int harga;
};

struct InfoRelasi {
    int stok;
    string rak;
};


// 2. STRUKTUR ELEMENT & LIST
struct ElmGudang;
struct ElmProduk;
struct ElmRelasi;
typedef ElmGudang*  adrGudang;
typedef ElmProduk*  adrProduk;
typedef ElmRelasi* adrRelasi;

struct ElmGudang  { Gudang info;  adrGudang next; };
struct ElmProduk  { Produk info;  adrProduk next; };
struct ElmRelasi {
    InfoRelasi info;
    adrGudang parent;
    adrProduk child;
    adrRelasi next;
};

struct ListGudang  { adrGudang first; };
struct ListProduk  { adrProduk first; };
struct ListRelasi { adrRelasi first; };


// 3. CREATE LIST & ALOKASI
void createListGudang(ListGudang &L)   { L.first = NULL; }
void createListProduk(ListProduk &L)   { L.first = NULL; }
void createListRelasi(ListRelasi &L) { L.first = NULL; }

adrGudang newElmGudang(Gudang x) {
    adrGudang p = new ElmGudang; p->info = x; p->next = NULL; return p;
}
adrProduk newElmProduk(Produk x) {
    adrProduk p = new ElmProduk; p->info = x; p->next = NULL; return p;
}
adrRelasi newElmRelasi(InfoRelasi x, adrGudang par, adrProduk chi) {
    adrRelasi p = new ElmRelasi;
    p->info = x; p->parent = par; p->child = chi; p->next = NULL;
    return p;
}


// 4. FUNGSI BANTU INPUT & TAMPIL
string bacaString(const string &prompt) {
    cout << prompt; string s; getline(cin, s); return s;
}
int bacaInt(const string &prompt) {
    while (true) {
        string s = bacaString(prompt);
        try { return stoi(s); }
        catch (...) { cout << "  Input harus berupa angka bulat!\n"; }
    }
}
double bacaDouble(const string &prompt) {
    while (true) {
        string s = bacaString(prompt);
        try { return stod(s); }
        catch (...) { cout << "  Input harus berupa angka!\n"; }
    }
}
void tampilGudang(adrGudang p) {
    cout << "[" << p->info.id << "] " << p->info.nama
         << " | Kota: " << p->info.kota
         << " | Kapasitas: " << p->info.kapasitas << endl;
}
void tampilProduk(adrProduk p) {
    cout << "[" << p->info.id << "] " << p->info.nama
         << " | Kategori: " << p->info.kategori
         << " | Harga: Rp" << p->info.harga << endl;
}
void tampilInfoRelasi(adrRelasi r) {
    cout << "stok " << r->info.stok << " unit";
    if (r->info.rak != "") cout << " (rak " << r->info.rak << ")";
}


// 5. FIND

// Find element parent
adrGudang findParent(ListGudang L, string id) {
    adrGudang p = L.first;
    while (p != NULL && p->info.id != id) p = p->next;
    return p;
}
// Find element child
adrProduk findChild(ListProduk L, string id) {
    adrProduk p = L.first;
    while (p != NULL && p->info.id != id) p = p->next;
    return p;
}
// Find apakah parent dan child tertentu memiliki relasi
adrRelasi findRelasi(ListRelasi L, adrGudang par, adrProduk chi) {
    adrRelasi r = L.first;
    while (r != NULL && !(r->parent == par && r->child == chi)) r = r->next;
    return r;
}

// 6. INSERT

// Insert parent (di akhir list)
bool insertParent(ListGudang &L, Gudang x) {
    if (findParent(L, x.id) != NULL) return false;
    adrGudang p = newElmGudang(x);
    if (L.first == NULL) L.first = p;
    else {
        adrGudang q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
    return true;
}
// Insert child (di akhir list)
bool insertChild(ListProduk &L, Produk x) {
    if (findChild(L, x.id) != NULL) return false;
    adrProduk p = newElmProduk(x);
    if (L.first == NULL) L.first = p;
    else {
        adrProduk q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
    return true;
}
// Insert relasi (di akhir list relasi)
bool insertRelasi(ListRelasi &LR, adrGudang par, adrProduk chi, InfoRelasi x) {
    if (par == NULL || chi == NULL) return false;
    if (findRelasi(LR, par, chi) != NULL) return false;
    adrRelasi r = newElmRelasi(x, par, chi);
    if (LR.first == NULL) LR.first = r;
    else {
        adrRelasi q = LR.first;
        while (q->next != NULL) q = q->next;
        q->next = r;
    }
    return true;
}


// 7. DELETE

void unlinkRelasi(ListRelasi &LR, adrRelasi target) {
    if (LR.first == target) LR.first = target->next;
    else {
        adrRelasi q = LR.first;
        while (q->next != target) q = q->next;
        q->next = target->next;
    }
    delete target;
}
// Delete relasi antara parent dan child tertentu
bool deleteRelasi(ListRelasi &LR, adrGudang par, adrProduk chi) {
    adrRelasi r = findRelasi(LR, par, chi);
    if (r == NULL) return false;
    unlinkRelasi(LR, r);
    return true;
}
// Delete parent (semua relasinya ikut dihapus agar tidak ada pointer rusak)
bool deleteParent(ListGudang &L, ListRelasi &LR, string id) {
    adrGudang p = findParent(L, id);
    if (p == NULL) return false;
    adrRelasi r = LR.first;
    while (r != NULL) {
        adrRelasi nxt = r->next;
        if (r->parent == p) unlinkRelasi(LR, r);
        r = nxt;
    }
    if (L.first == p) L.first = p->next;
    else {
        adrGudang q = L.first;
        while (q->next != p) q = q->next;
        q->next = p->next;
    }
    delete p;
    return true;
}
// Delete child (semua relasinya ikut dihapus)
bool deleteChild(ListProduk &L, ListRelasi &LR, string id) {
    adrProduk c = findChild(L, id);
    if (c == NULL) return false;
    adrRelasi r = LR.first;
    while (r != NULL) {
        adrRelasi nxt = r->next;
        if (r->child == c) unlinkRelasi(LR, r);
        r = nxt;
    }
    if (L.first == c) L.first = c->next;
    else {
        adrProduk q = L.first;
        while (q->next != c) q = q->next;
        q->next = c->next;
    }
    delete c;
    return true;
}


// 8. SHOW

// Show all parent
void showAllParent(ListGudang L) {
    if (L.first == NULL) { cout << "  (List gudang kosong)\n"; return; }
    for (adrGudang p = L.first; p != NULL; p = p->next) tampilGudang(p);
}
// Show all child
void showAllChild(ListProduk L) {
    if (L.first == NULL) { cout << "  (List produk kosong)\n"; return; }
    for (adrProduk p = L.first; p != NULL; p = p->next) tampilProduk(p);
}
// Show child dari parent tertentu
void showChildDariParent(ListRelasi LR, adrGudang par) {
    bool ada = false;
    for (adrRelasi r = LR.first; r != NULL; r = r->next) {
        if (r->parent == par) {
            ada = true;
            cout << "  - " << r->child->info.nama << " : ";
            tampilInfoRelasi(r); cout << endl;
        }
    }
    if (!ada) cout << "  (Gudang ini belum menyimpan produk)\n";
}
// Show parent dari child tertentu
void showParentDariChild(ListRelasi LR, adrProduk chi) {
    bool ada = false;
    for (adrRelasi r = LR.first; r != NULL; r = r->next) {
        if (r->child == chi) {
            ada = true;
            cout << "  - " << r->parent->info.nama << " (" << r->parent->info.kota << ")\n";
        }
    }
    if (!ada) cout << "  (Produk ini tidak tersimpan di gudang manapun)\n";
}
// Show setiap parent beserta child yang berelasi + info relasi
void showAllParentDenganChild(ListGudang L, ListRelasi LR) {
    if (L.first == NULL) { cout << "  (List gudang kosong)\n"; return; }
    for (adrGudang p = L.first; p != NULL; p = p->next) {
        tampilGudang(p);
        showChildDariParent(LR, p);
        cout << endl;
    }
}
// Show setiap child beserta parent yang berelasi + info relasi
void showAllChildDenganParent(ListProduk L, ListRelasi LR) {
    if (L.first == NULL) { cout << "  (List produk kosong)\n"; return; }
    for (adrProduk c = L.first; c != NULL; c = c->next) {
        tampilProduk(c);
        bool ada = false;
        for (adrRelasi r = LR.first; r != NULL; r = r->next) {
            if (r->child == c) {
                ada = true;
                cout << "  - disimpan di " << r->parent->info.nama << " : ";
                tampilInfoRelasi(r); cout << endl;
            }
        }
        if (!ada) cout << "  (Tidak tersimpan di gudang manapun)\n";
        cout << endl;
    }
}

// 9. COUNT
// Jumlah child milik parent tertentu
int countChildDariParent(ListRelasi LR, adrGudang par) {
    int n = 0;
    for (adrRelasi r = LR.first; r != NULL; r = r->next) if (r->parent == par) n++;
    return n;
}

// 11. DATA CONTOH
void isiDataContoh(ListGudang &LP, ListProduk &LC, ListRelasi &LR) {
    insertParent(LP, {"G01", "Gudang Pengiriman Jakarta", "Jakarta", 5000});
    insertParent(LP, {"G02", "Gudang Pengiriman Bandung", "Bandung", 2000});
    insertParent(LP, {"G03", "Gudang Pengiriman Surabaya", "Surabaya", 3000});
    insertParent(LP, {"G04", "Gudang Pengiriman Cadangan", "Bekasi", 1000});

    insertChild(LC, {"P01", "Headphone Bluetooth", "Elektronik", 350000});
    insertChild(LC, {"P02", "Kaos Polos Katun", "Fashion", 65000});
    insertChild(LC, {"P03", "Serum Wajah 30ml", "Kecantikan", 120000});
    insertChild(LC, {"P04", "Power Bank 10000mAh", "Elektronik", 180000});
    insertChild(LC, {"P05", "Sepatu Lari", "Fashion", 450000});
    insertChild(LC, {"P06", "Botol Minum Stainless", "Rumah Tangga", 85000});

    adrGudang g1 = findParent(LP, "G01"), g2 = findParent(LP, "G02"), g3 = findParent(LP, "G03");
    insertRelasi(LR, g1, findChild(LC, "P01"), {120, "A-01"});
    insertRelasi(LR, g1, findChild(LC, "P02"), {300, "A-02"});
    insertRelasi(LR, g1, findChild(LC, "P03"), {200, "B-01"});
    insertRelasi(LR, g2, findChild(LC, "P02"), {80, "C-01"});
    insertRelasi(LR, g2, findChild(LC, "P04"), {95, "C-02"});
    insertRelasi(LR, g2, findChild(LC, "P05"), {40, "C-03"});
    insertRelasi(LR, g3, findChild(LC, "P03"), {150, "D-01"});
    insertRelasi(LR, g3, findChild(LC, "P01"), {60, "D-02"});

}


// 12. MAIN
void tampilMenu() {
    cout << "\n================ E-FULFILLMENT : STOK PRODUK ================\n"
         << " 1. Insert gudang (parent)            11. Show produk dari gudang tertentu\n"
         << " 2. Insert produk (child)             12. Show gudang dari produk tertentu\n"
         << " 3. Insert relasi (gudang-produk)     13. Show semua gudang + produknya\n"
         << " 4. Delete gudang                     14. Show semua produk + gudangnya\n"
         << " 5. Delete produk                     15. Count produk dari gudang tertentu\n"
         << " 6. Delete relasi                     19. Cek relasi gudang-produk tertentu\n"
         << " 7. Find gudang\n"
         << " 8. Find produk\n"
         << " 9. Show semua gudang\n"
         << "10. Show semua produk\n"
         << " 99. Isi data contoh                   0. Keluar\n"
         << "===============================================================\n";
}

int main() {
    ListGudang LP; ListProduk LC; ListRelasi LR;
    createListGudang(LP); createListProduk(LC); createListRelasi(LR);

    int pil;
    do {
        tampilMenu();
        pil = bacaInt("Pilihan: ");
        cout << endl;
        switch (pil) {
        case 1: {
            Gudang x;
            x.id = bacaString("ID gudang      : ");
            x.nama = bacaString("Nama gudang    : ");
            x.kota = bacaString("Kota        : ");
            x.kapasitas = bacaInt("Kapasitas     : ");
            cout << (insertParent(LP, x) ? "Gudang berhasil ditambahkan.\n" : "Gagal: ID gudang sudah ada.\n");
            break;
        }
        case 2: {
            Produk x;
            x.id = bacaString("ID produk      : ");
            x.nama = bacaString("Nama produk    : ");
            x.kategori = bacaString("Kategori        : ");
            x.harga = bacaInt("Harga (Rp)    : ");
            cout << (insertChild(LC, x) ? "Produk berhasil ditambahkan.\n" : "Gagal: ID produk sudah ada.\n");
            break;
        }
        case 3: {
            adrGudang p = findParent(LP, bacaString("ID gudang : "));
            adrProduk c = findChild(LC, bacaString("ID produk : "));
            if (p == NULL || c == NULL) { cout << "Gagal: gudang atau produk tidak ditemukan.\n"; break; }
            InfoRelasi x;
            x.stok = bacaInt("Jumlah stok            : ");
            x.rak = bacaString("Lokasi rak (boleh kosong): ");
            cout << (insertRelasi(LR, p, c, x) ? "Relasi berhasil ditambahkan.\n" : "Gagal: relasi sudah ada.\n");
            break;
        }
        case 4:
            cout << (deleteParent(LP, LR, bacaString("ID gudang yang dihapus : "))
                     ? "Gudang (beserta relasinya) berhasil dihapus.\n" : "Gudang tidak ditemukan.\n");
            break;
        case 5:
            cout << (deleteChild(LC, LR, bacaString("ID produk yang dihapus : "))
                     ? "Produk (beserta relasinya) berhasil dihapus.\n" : "Produk tidak ditemukan.\n");
            break;
        case 6: {
            adrGudang p = findParent(LP, bacaString("ID gudang : "));
            adrProduk c = findChild(LC, bacaString("ID produk : "));
            if (p == NULL || c == NULL) { cout << "Gudang atau produk tidak ditemukan.\n"; break; }
            cout << (deleteRelasi(LR, p, c) ? "Relasi berhasil dihapus.\n" : "Relasi tidak ditemukan.\n");
            break;
        }
        case 7: {
            adrGudang p = findParent(LP, bacaString("ID gudang dicari : "));
            if (p) tampilGudang(p); else cout << "Gudang tidak ditemukan.\n";
            break;
        }
        case 8: {
            adrProduk c = findChild(LC, bacaString("ID produk dicari : "));
            if (c) tampilProduk(c); else cout << "Produk tidak ditemukan.\n";
            break;
        }
        case 9:  showAllParent(LP); break;
        case 10: showAllChild(LC); break;
        case 11: {
            adrGudang p = findParent(LP, bacaString("ID gudang : "));
            if (p) { tampilGudang(p); showChildDariParent(LR, p); }
            else cout << "Gudang tidak ditemukan.\n";
            break;
        }
        case 12: {
            adrProduk c = findChild(LC, bacaString("ID produk : "));
            if (c) { tampilProduk(c); showParentDariChild(LR, c); }
            else cout << "Produk tidak ditemukan.\n";
            break;
        }
        case 13: showAllParentDenganChild(LP, LR); break;
        case 14: showAllChildDenganParent(LC, LR); break;
        case 15: {
            adrGudang p = findParent(LP, bacaString("ID gudang : "));
            if (p) cout << "Jumlah jenis produk pada gudang " << p->info.nama << " : " << countChildDariParent(LR, p) << endl;
            else cout << "Gudang tidak ditemukan.\n";
            break;
        }
        case 19: {
            adrGudang p = findParent(LP, bacaString("ID gudang : "));
            adrProduk c = findChild(LC, bacaString("ID produk : "));
            if (p == NULL || c == NULL) { cout << "Gudang atau produk tidak ditemukan.\n"; break; }
            adrRelasi r = findRelasi(LR, p, c);
            if (r) { cout << "Ada relasi: "; tampilInfoRelasi(r); cout << endl; }
            else cout << "Tidak ada relasi antara keduanya.\n";
            break;
        }
        case 99: isiDataContoh(LP, LC, LR); cout << "Data contoh dimasukkan.\n"; break;
        case 0:  cout << "Terima kasih.\n"; break;
        default: cout << "Pilihan tidak valid.\n";
        }
    } while (pil != 0);
    return 0;
}
