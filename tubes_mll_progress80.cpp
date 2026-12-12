// ==========================================================
// TUBES STRUKTUR DATA - MLL TIPE B
// Manajemen Klub Ekstrakurikuler
// Parent = Klub | Child = Anggota | Relasi = Keanggotaan
// ==========================================================
#include <iostream>
#include <string>
using namespace std;

// ==========================================================
// BAGIAN BERSAMA (sepakati bareng, jangan diubah sepihak)
// ==========================================================
struct Klub {
    string kode, nama, ketua;
    int jumlahAnggota;
};
struct Anggota {
    string nim, nama, jurusan;
    int angkatan;
};
struct Relasi {
    string jabatan;
    int tahunBergabung;
    string status;        // atribut ke-3: "Aktif" / "Tidak Aktif"
};

typedef struct ElmKlub *adrKlub;
typedef struct ElmAnggota *adrAnggota;
typedef struct ElmRelasi *adrRelasi;

struct ElmKlub    { Klub info;    adrKlub next; };
struct ElmAnggota { Anggota info; adrAnggota next; };
struct ElmRelasi  {
    Relasi info;
    adrKlub klub;         // pointer ke parent
    adrAnggota anggota;   // pointer ke child
    adrRelasi next;
};

struct ListKlub    { adrKlub first; };
struct ListAnggota { adrAnggota first; };
struct ListRelasi  { adrRelasi first; };

void createListRelasi(ListRelasi &L) { L.first = NULL; }

// ==========================================================
// BAGIAN SHOFWA (List Parent: Klub + Relasi)
// ==========================================================
void createListKlub(ListKlub &L) {
    L.first = NULL;
}

adrKlub alokasiKlub(Klub x) {
    adrKlub p = new ElmKlub;
    p->info = x;
    p->next = NULL;
    return p;
}

// (a) Insert parent: masuk sebagai elemen terakhir
void insertKlub(ListKlub &L, adrKlub p) {
    if (L.first == NULL) {
        L.first = p;
    } else {
        adrKlub q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
}

// (g) Find parent berdasarkan kode klub
adrKlub findKlub(ListKlub L, string kode) {
    adrKlub p = L.first;
    while (p != NULL) {
        if (p->info.kode == kode) return p;
        p = p->next;
    }
    return NULL;
}

// (j) Show all parent
void showAllKlub(ListKlub L) {
    if (L.first == NULL) { cout << "List klub kosong.\n"; return; }
    adrKlub p = L.first;
    int no = 1;
    while (p != NULL) {
        cout << no++ << ". Kode: " << p->info.kode
             << " | Nama: " << p->info.nama
             << " | Ketua: " << p->info.ketua
             << " | Jml Anggota: " << p->info.jumlahAnggota << endl;
        p = p->next;
    }
}

// (i) Find element relation: cari relasi antara parent k dan child a
// (mengembalikan NULL jika belum berelasi)
adrRelasi findRelasi(ListRelasi R, adrKlub k, adrAnggota a) {
    adrRelasi r = R.first;
    while (r != NULL) {
        if (r->klub == k && r->anggota == a) return r;
        r = r->next;
    }
    return NULL;
}

// Cek apakah klub & anggota tertentu sudah punya relasi (dipakai insert relasi)
bool sudahBerelasi(ListRelasi R, adrKlub k, adrAnggota a) {
    adrRelasi r = R.first;
    while (r != NULL) {
        if (r->klub == k && r->anggota == a) return true;
        r = r->next;
    }
    return false;
}

// (c) Insert relation: tidak boleh ganda, jumlah anggota klub +1
bool insertRelasi(ListRelasi &R, adrKlub k, adrAnggota a, Relasi info) {
    if (k == NULL || a == NULL) return false;
    if (sudahBerelasi(R, k, a)) return false;

    adrRelasi p = new ElmRelasi;
    p->info = info;
    p->klub = k;
    p->anggota = a;
    p->next = NULL;

    if (R.first == NULL) {
        R.first = p;
    } else {
        adrRelasi q = R.first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
    k->info.jumlahAnggota++;
    return true;
}

// (d) Delete parent beserta semua relasinya
// Relasi yang menunjuk ke parent dihapus dulu
void hapusRelasiKlub(ListRelasi &R, adrKlub k) {
    adrRelasi r = R.first, prev = NULL;
    while (r != NULL) {
        adrRelasi nxt = r->next;
        if (r->klub == k) {
            if (prev == NULL) R.first = nxt;
            else prev->next = nxt;
            delete r;
        } else {
            prev = r;
        }
        r = nxt;
    }
}

bool deleteKlub(ListKlub &LK, ListRelasi &R, string kode) {
    adrKlub p = LK.first, prev = NULL;
    while (p != NULL && p->info.kode != kode) {
        prev = p;
        p = p->next;
    }
    if (p == NULL) return false;

    hapusRelasiKlub(R, p);
    if (prev == NULL) LK.first = p->next;
    else prev->next = p->next;
    delete p;
    return true;
}

// (f) Delete relasi antara parent k dan child a, jumlah anggota klub -1
bool deleteRelasi(ListRelasi &R, adrKlub k, adrAnggota a) {
    adrRelasi r = R.first, prev = NULL;
    while (r != NULL && !(r->klub == k && r->anggota == a)) {
        prev = r;
        r = r->next;
    }
    if (r == NULL) return false;

    if (prev == NULL) R.first = r->next;
    else prev->next = r->next;
    k->info.jumlahAnggota--;
    delete r;
    return true;
}

// ==========================================================
// BAGIAN SASI (List Child: Anggota)
// ==========================================================
void createListAnggota(ListAnggota &L) {
    L.first = NULL;
}

adrAnggota alokasiAnggota(Anggota x) {
    adrAnggota p = new ElmAnggota;
    p->info = x;
    p->next = NULL;
    return p;
}

// (b) Insert child: masuk sebagai elemen terakhir
void insertAnggota(ListAnggota &L, adrAnggota p) {
    if (L.first == NULL) {
        L.first = p;
    } else {
        adrAnggota q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
}

// (h) Find child berdasarkan NIM
adrAnggota findAnggota(ListAnggota L, string nim) {
    adrAnggota p = L.first;
    while (p != NULL) {
        if (p->info.nim == nim) return p;
        p = p->next;
    }
    return NULL;
}

// (k) Show all child
void showAllAnggota(ListAnggota L) {
    if (L.first == NULL) { cout << "List anggota kosong.\n"; return; }
    adrAnggota p = L.first;
    int no = 1;
    while (p != NULL) {
        cout << no++ << ". NIM: " << p->info.nim
             << " | Nama: " << p->info.nama
             << " | Jurusan: " << p->info.jurusan
             << " | Angkatan: " << p->info.angkatan << endl;
        p = p->next;
    }
}

// (l) Show data child dari parent tertentu
// Telusuri list relasi, tampilkan anggota yang relasinya menunjuk ke klub k
void showAnggotaDariKlub(ListRelasi R, adrKlub k) {
    adrRelasi r = R.first;
    int no = 0;
    while (r != NULL) {
        if (r->klub == k) {
            no++;
            cout << no << ". NIM: " << r->anggota->info.nim
                 << " | Nama: " << r->anggota->info.nama
                 << " | Jurusan: " << r->anggota->info.jurusan
                 << " | Jabatan: " << r->info.jabatan
                 << " | Tahun: " << r->info.tahunBergabung
                 << " | Status: " << r->info.status << endl;
        }
        r = r->next;
    }
    if (no == 0) cout << "Klub ini belum punya anggota.\n";
}

// (m) Show data parent dari child tertentu
// Telusuri list relasi, tampilkan klub yang relasinya menunjuk ke anggota a
void showKlubDariAnggota(ListRelasi R, adrAnggota a) {
    adrRelasi r = R.first;
    int no = 0;
    while (r != NULL) {
        if (r->anggota == a) {
            no++;
            cout << no << ". Kode: " << r->klub->info.kode
                 << " | Nama: " << r->klub->info.nama
                 << " | Ketua: " << r->klub->info.ketua
                 << " | Jabatan: " << r->info.jabatan
                 << " | Tahun: " << r->info.tahunBergabung
                 << " | Status: " << r->info.status << endl;
        }
        r = r->next;
    }
    if (no == 0) cout << "Anggota ini belum bergabung di klub manapun.\n";
}

// (n) Show setiap data parent beserta data child yang berelasi dengannya
void showAllKlubBesertaAnggota(ListKlub LK, ListRelasi R) {
    if (LK.first == NULL) { cout << "List klub kosong.\n"; return; }
    adrKlub p = LK.first;
    while (p != NULL) {
        cout << "\n[" << p->info.kode << "] " << p->info.nama
             << " | Ketua: " << p->info.ketua
             << " | Jml Anggota: " << p->info.jumlahAnggota << endl;
        showAnggotaDariKlub(R, p);
        p = p->next;
    }
}

// (o) Show setiap data child beserta data parent yang masing-masing child miliki
void showAllAnggotaBesertaKlub(ListAnggota LA, ListRelasi R) {
    if (LA.first == NULL) { cout << "List anggota kosong.\n"; return; }
    adrAnggota p = LA.first;
    while (p != NULL) {
        cout << "\n[" << p->info.nim << "] " << p->info.nama
             << " | " << p->info.jurusan
             << " | Angkatan " << p->info.angkatan << endl;
        showKlubDariAnggota(R, p);
        p = p->next;
    }
}

// (e) Delete child beserta semua relasinya
// Relasi yang menunjuk ke child dihapus dulu, jumlah anggota klub -1
void hapusRelasiAnggota(ListRelasi &R, adrAnggota a) {
    adrRelasi r = R.first, prev = NULL;
    while (r != NULL) {
        adrRelasi nxt = r->next;
        if (r->anggota == a) {
            if (prev == NULL) R.first = nxt;
            else prev->next = nxt;
            r->klub->info.jumlahAnggota--;
            delete r;
        } else {
            prev = r;
        }
        r = nxt;
    }
}

bool deleteAnggota(ListAnggota &LA, ListRelasi &R, string nim) {
    adrAnggota p = LA.first, prev = NULL;
    while (p != NULL && p->info.nim != nim) {
        prev = p;
        p = p->next;
    }
    if (p == NULL) return false;

    hapusRelasiAnggota(R, p);
    if (prev == NULL) LA.first = p->next;
    else prev->next = p->next;
    delete p;
    return true;
}

// ==========================================================
// MAIN & MENU (dikerjakan bareng)
// ==========================================================
int main() {
    ListKlub LK; ListAnggota LA; ListRelasi LR;
    createListKlub(LK);
    createListAnggota(LA);
    createListRelasi(LR);

    int pilih;
    do {
        cout << "\n===== MENU =====\n"
             << " 1. Insert anggota\n"
             << " 2. Find anggota\n"
             << " 3. Show all anggota\n"
             << " 4. Insert klub\n"
             << " 5. Find klub\n"
             << " 6. Show all klub\n"
             << " 7. Insert relasi (anggota masuk klub)\n"
             << " 8. Show klub dari anggota tertentu\n"
             << " 9. Find relasi (anggota & klub tertentu)\n"
             << "10. Delete anggota\n"
             << "11. Delete klub\n"
             << "12. Delete relasi\n"
             << "13. Show anggota dari klub tertentu\n"
             << "14. Show semua anggota beserta klubnya\n"
             << "15. Show semua klub beserta anggotanya\n"
             << " 0. Keluar\n"
             << "Pilih: ";
        cin >> pilih;
        cin.ignore();

        if (pilih == 1) {
            Anggota x;
            cout << "NIM: ";      getline(cin, x.nim);
            if (findAnggota(LA, x.nim) != NULL) {
                cout << "NIM sudah terdaftar!\n";
                continue;
            }
            cout << "Nama: ";     getline(cin, x.nama);
            cout << "Jurusan: ";  getline(cin, x.jurusan);
            cout << "Angkatan: "; cin >> x.angkatan; cin.ignore();
            insertAnggota(LA, alokasiAnggota(x));
            cout << "Anggota berhasil ditambahkan.\n";
        } else if (pilih == 2) {
            string nim;
            cout << "NIM yang dicari: "; getline(cin, nim);
            adrAnggota p = findAnggota(LA, nim);
            if (p == NULL) cout << "Anggota tidak ditemukan.\n";
            else cout << "Ditemukan: " << p->info.nama << " | "
                      << p->info.jurusan << " | " << p->info.angkatan << endl;
        } else if (pilih == 3) {
            showAllAnggota(LA);
        } else if (pilih == 4) {
            Klub k;
            cout << "Kode klub: "; getline(cin, k.kode);
            if (findKlub(LK, k.kode) != NULL) {
                cout << "Kode klub sudah terdaftar!\n";
                continue;
            }
            cout << "Nama klub: "; getline(cin, k.nama);
            cout << "Ketua: ";     getline(cin, k.ketua);
            k.jumlahAnggota = 0;
            insertKlub(LK, alokasiKlub(k));
            cout << "Klub berhasil ditambahkan.\n";
        } else if (pilih == 5) {
            string kode;
            cout << "Kode klub yang dicari: "; getline(cin, kode);
            adrKlub p = findKlub(LK, kode);
            if (p == NULL) cout << "Klub tidak ditemukan.\n";
            else cout << "Ditemukan: " << p->info.nama << " | Ketua: "
                      << p->info.ketua << " | Jml Anggota: "
                      << p->info.jumlahAnggota << endl;
        } else if (pilih == 6) {
            showAllKlub(LK);
        } else if (pilih == 7) {
            string kode, nim;
            Relasi r;
            cout << "Kode klub: ";   getline(cin, kode);
            cout << "NIM anggota: "; getline(cin, nim);
            adrKlub k = findKlub(LK, kode);
            adrAnggota a = findAnggota(LA, nim);
            if (k == NULL || a == NULL) {
                cout << "Klub atau anggota tidak ditemukan.\n";
                continue;
            }
            cout << "Jabatan: ";         getline(cin, r.jabatan);
            cout << "Tahun bergabung: "; cin >> r.tahunBergabung; cin.ignore();
            cout << "Status (Aktif/Tidak Aktif): "; getline(cin, r.status);
            if (insertRelasi(LR, k, a, r))
                cout << "Relasi berhasil dibuat.\n";
            else
                cout << "Gagal: relasi sudah ada.\n";
        } else if (pilih == 8) {
            string nim;
            cout << "NIM anggota: "; getline(cin, nim);
            adrAnggota a = findAnggota(LA, nim);
            if (a == NULL) cout << "Anggota tidak ditemukan.\n";
            else showKlubDariAnggota(LR, a);
        } else if (pilih == 9) {
            string kode, nim;
            cout << "Kode klub: ";   getline(cin, kode);
            cout << "NIM anggota: "; getline(cin, nim);
            adrKlub k = findKlub(LK, kode);
            adrAnggota a = findAnggota(LA, nim);
            if (k == NULL || a == NULL) {
                cout << "Klub atau anggota tidak ditemukan.\n";
                continue;
            }
            adrRelasi r = findRelasi(LR, k, a);
            if (r == NULL) cout << "Anggota ini TIDAK memiliki relasi dengan klub tersebut.\n";
            else cout << "Relasi ditemukan: " << a->info.nama << " di " << k->info.nama
                      << " | Jabatan: " << r->info.jabatan
                      << " | Tahun: " << r->info.tahunBergabung
                      << " | Status: " << r->info.status << endl;
        } else if (pilih == 10) {
            string nim;
            cout << "NIM anggota yang dihapus: "; getline(cin, nim);
            if (deleteAnggota(LA, LR, nim))
                cout << "Anggota (beserta relasinya) berhasil dihapus.\n";
            else
                cout << "Anggota tidak ditemukan.\n";
        } else if (pilih == 11) {
            string kode;
            cout << "Kode klub yang dihapus: "; getline(cin, kode);
            if (deleteKlub(LK, LR, kode))
                cout << "Klub (beserta relasinya) berhasil dihapus.\n";
            else
                cout << "Klub tidak ditemukan.\n";
        } else if (pilih == 12) {
            string kode, nim;
            cout << "Kode klub: ";   getline(cin, kode);
            cout << "NIM anggota: "; getline(cin, nim);
            adrKlub k = findKlub(LK, kode);
            adrAnggota a = findAnggota(LA, nim);
            if (k == NULL || a == NULL) {
                cout << "Klub atau anggota tidak ditemukan.\n";
                continue;
            }
            if (deleteRelasi(LR, k, a)) cout << "Relasi berhasil dihapus.\n";
            else cout << "Relasi tidak ditemukan.\n";
        } else if (pilih == 13) {
            string kode;
            cout << "Kode klub: "; getline(cin, kode);
            adrKlub k = findKlub(LK, kode);
            if (k == NULL) cout << "Klub tidak ditemukan.\n";
            else showAnggotaDariKlub(LR, k);
        } else if (pilih == 14) {
            showAllAnggotaBesertaKlub(LA, LR);
        } else if (pilih == 15) {
            showAllKlubBesertaAnggota(LK, LR);
        }
    } while (pilih != 0);

    cout << "Program selesai.\n";
    return 0;
}
