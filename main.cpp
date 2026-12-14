#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
#include <sstream>
#include <climits>

using namespace std;

// =====================================================
// STRUKTUR DATA
// 26.22.2587 & 26.22.2595
// =====================================================

struct Alat {
    string kode;
    string nama;
    string kategori;
    int stok;
};

struct Node {
    Alat data;
    Node* next;
};

struct Peminjaman {
    string namaPeminjam;
    string kodeAlat;
    int jumlah;
    Peminjaman* next;
};

struct Transaksi {
    string jenis;
    string namaPeminjam;
    string kodeAlat;
    string namaAlat;
    int jumlah;
    Transaksi* next;
};

// Catatan jumlah pinjaman yang masih aktif
struct PinjamanAktif {
    string namaPeminjam;
    string kodeAlat;
    int jumlah;
    PinjamanAktif* next;
};

// =====================================================
// FUNGSI TAMPILAN
// 26.22.2587 & 26.22.2595
// =====================================================

void garis(char karakter = '=', int panjang = 76) {
    for (int i = 0; i < panjang; i++) {
        cout << karakter;
    }
    cout << endl;
}

void judul(string teks) {
    cout << endl;
    garis('=');
    cout << "                    " << teks << endl;
    garis('=');
}

void pesanBerhasil(string teks) {
    cout << "\n[BERHASIL] " << teks << endl;
}

void pesanGagal(string teks) {
    cout << "\n[GAGAL] " << teks << endl;
}

void cetakKolom(string teks, int lebar) {
    if ((int)teks.length() > lebar) {
        teks = teks.substr(0, lebar - 3) + "...";
    }

    cout << left << setw(lebar) << teks;
}

// =====================================================
// INPUT ANGKA - VALIDASI LEBIH KETAT
// 26.22.2587 & 26.22.2595
// =====================================================

int inputAngka(string pesan) {
    string baris;
    long long angka;
    char karakterTambahan;

    while (true) {
        cout << pesan;
        getline(cin, baris);

        stringstream ss(baris);

        // Harus berhasil membaca angka
        if (ss >> angka) {

            // Tidak boleh ada karakter tambahan
            if (!(ss >> karakterTambahan)) {

                // Memastikan angka berada dalam rentang int
                if (angka >= INT_MIN && angka <= INT_MAX) {
                    return (int)angka;
                }
            }
        }

        cout << "[PERINGATAN] Masukkan angka bulat yang valid!\n";
    }
}

// =====================================================
// LINKED LIST - DATA ALAT
// 26.22.2587 & 26.22.2595
// =====================================================

Node* cariNodeByKode(Node* head, string kode) {
    Node* bantu = head;

    while (bantu != NULL) {
        if (bantu->data.kode == kode) {
            return bantu;
        }

        bantu = bantu->next;
    }

    return NULL;
}

void tambahData(Node*& head, string kode, string nama,
                string kategori, int stok) {

    Node* baru = new Node;

    baru->data.kode = kode;
    baru->data.nama = nama;
    baru->data.kategori = kategori;
    baru->data.stok = stok;
    baru->next = NULL;

    if (head == NULL) {
        head = baru;
    } else {
        Node* bantu = head;

        while (bantu->next != NULL) {
            bantu = bantu->next;
        }

        bantu->next = baru;
    }
}

void tambahAlat(Node*& head) {
    string kode, nama, kategori;
    int stok;

    judul("TAMBAH DATA ALAT");

    cout << "Kode alat     : ";
    getline(cin, kode);

    if (kode.empty()) {
        pesanGagal("Kode alat tidak boleh kosong.");
        return;
    }

    if (cariNodeByKode(head, kode) != NULL) {
        pesanGagal("Kode alat sudah digunakan.");
        return;
    }

    cout << "Nama alat     : ";
    getline(cin, nama);

    cout << "Kategori      : ";
    getline(cin, kategori);

    if (nama.empty() || kategori.empty()) {
        pesanGagal("Nama dan kategori tidak boleh kosong.");
        return;
    }

    stok = inputAngka("Stok alat     : ");

    if (stok < 0) {
        pesanGagal("Stok tidak boleh negatif.");
        return;
    }

    tambahData(head, kode, nama, kategori, stok);

    pesanBerhasil("Data alat berhasil ditambahkan.");
}

// =====================================================
// ARRAY - REKAP STOK BERDASARKAN KATEGORI
// 26.22.2587 & 26.22.2595
// =====================================================

void rekapStokKategori(Node* head) {
    string kategori[100];
    int jumlahJenis[100];
    int totalStok[100];

    int jumlahKategori = 0;

    Node* bantu = head;

    while (bantu != NULL) {
        int posisi = -1;

        for (int i = 0; i < jumlahKategori; i++) {
            if (kategori[i] == bantu->data.kategori) {
                posisi = i;
                break;
            }
        }

        if (posisi == -1 && jumlahKategori < 100) {
            kategori[jumlahKategori] = bantu->data.kategori;
            jumlahJenis[jumlahKategori] = 1;
            totalStok[jumlahKategori] = bantu->data.stok;

            jumlahKategori++;
        } else if (posisi != -1) {
            jumlahJenis[posisi]++;
            totalStok[posisi] += bantu->data.stok;
        }

        bantu = bantu->next;
    }

    cout << "\n";
    judul("26.22.2587 REKAP STOK BERDASARKAN KATEGORI 26.22.2595");

    if (jumlahKategori == 0) {
        cout << "Belum ada data kategori.\n";
        return;
    }

    garis('-', 62);

    cout << "| ";
    cetakKolom("KATEGORI", 22);
    cout << "| ";
    cetakKolom("JUMLAH JENIS", 16);
    cout << "| ";
    cetakKolom("TOTAL STOK", 14);
    cout << "|" << endl;

    garis('-', 62);

    for (int i = 0; i < jumlahKategori; i++) {
        cout << "| ";
        cetakKolom(kategori[i], 22);
        cout << "| ";
        cout << left << setw(16) << jumlahJenis[i];
        cout << "| ";
        cout << left << setw(14) << totalStok[i];
        cout << "|" << endl;
    }

    garis('-', 62);
}

// =====================================================
// TAMPILKAN DATA ALAT
// 26.22.2587 & 26.22.2595
// =====================================================

void tampilkanAlat(Node* head) {
    judul("26.22.2587 DAFTAR ALAT LABORATORIUM 26.22.2595");

    if (head == NULL) {
        cout << "Belum ada data alat.\n";
        return;
    }

    garis('-', 76);

    cout << "| ";
    cetakKolom("KODE", 12);
    cout << "| ";
    cetakKolom("NAMA ALAT", 24);
    cout << "| ";
    cetakKolom("KATEGORI", 18);
    cout << "| ";
    cetakKolom("STOK", 8);
    cout << "|" << endl;

    garis('-', 76);

    Node* bantu = head;

    while (bantu != NULL) {
        cout << "| ";
        cetakKolom(bantu->data.kode, 12);
        cout << "| ";
        cetakKolom(bantu->data.nama, 24);
        cout << "| ";
        cetakKolom(bantu->data.kategori, 18);
        cout << "| ";
        cout << left << setw(8) << bantu->data.stok;
        cout << "|" << endl;

        bantu = bantu->next;
    }

    garis('-', 76);

    rekapStokKategori(head);
}

// =====================================================
// EDIT DATA ALAT
// 26.22.2587 & 26.22.2595
// =====================================================

void editAlat(Node* head) {
    string kode, namaBaru, kategoriBaru;
    int stokBaru;

    judul("EDIT DATA ALAT");

    cout << "Masukkan kode alat: ";
    getline(cin, kode);

    Node* bantu = cariNodeByKode(head, kode);

    if (bantu == NULL) {
        pesanGagal("Data alat tidak ditemukan.");
        return;
    }

    cout << "\nData saat ini:\n";
    cout << "Nama     : " << bantu->data.nama << endl;
    cout << "Kategori : " << bantu->data.kategori << endl;
    cout << "Stok     : " << bantu->data.stok << endl;

    cout << "\nMasukkan data baru:\n";

    cout << "Nama baru     : ";
    getline(cin, namaBaru);

    cout << "Kategori baru : ";
    getline(cin, kategoriBaru);

    if (namaBaru.empty() || kategoriBaru.empty()) {
        pesanGagal("Nama dan kategori tidak boleh kosong.");
        return;
    }

    stokBaru = inputAngka("Stok baru     : ");

    if (stokBaru < 0) {
        pesanGagal("Stok tidak boleh negatif.");
        return;
    }

    bantu->data.nama = namaBaru;
    bantu->data.kategori = kategoriBaru;
    bantu->data.stok = stokBaru;

    pesanBerhasil("Data alat berhasil diperbarui.");
}

// =====================================================
// PEMERIKSAAN DATA SEBELUM DIHAPUS
// 26.22.2587 & 26.22.2595
// =====================================================

bool adaDiAntrean(Peminjaman* front, string kode) {
    Peminjaman* bantu = front;

    while (bantu != NULL) {
        if (bantu->kodeAlat == kode) {
            return true;
        }

        bantu = bantu->next;
    }

    return false;
}

bool adaPinjamanAktif(PinjamanAktif* head, string kode) {
    PinjamanAktif* bantu = head;

    while (bantu != NULL) {
        if (bantu->kodeAlat == kode && bantu->jumlah > 0) {
            return true;
        }

        bantu = bantu->next;
    }

    return false;
}

bool adaDiRiwayat(Transaksi* top, string kode) {
    Transaksi* bantu = top;

    while (bantu != NULL) {
        if (bantu->kodeAlat == kode) {
            return true;
        }

        bantu = bantu->next;
    }

    return false;
}

// =====================================================
// HAPUS DATA ALAT
// 26.22.2587 & 26.22.2595
// =====================================================

void hapusAlat(Node*& head, Peminjaman* front,
               PinjamanAktif* pinjamanAktif, Transaksi* top) {

    string kode;

    judul("HAPUS DATA ALAT");

    cout << "Masukkan kode alat: ";
    getline(cin, kode);

    Node* bantu = head;
    Node* sebelum = NULL;

    while (bantu != NULL && bantu->data.kode != kode) {
        sebelum = bantu;
        bantu = bantu->next;
    }

    if (bantu == NULL) {
        pesanGagal("Data alat tidak ditemukan.");
        return;
    }

    if (adaDiAntrean(front, kode)) {
        pesanGagal("Alat tidak dapat dihapus karena masih ada dalam antrean.");
        return;
    }

    if (adaPinjamanAktif(pinjamanAktif, kode)) {
        pesanGagal("Alat tidak dapat dihapus karena masih dipinjam.");
        return;
    }

    if (adaDiRiwayat(top, kode)) {
        pesanGagal("Alat tidak dapat dihapus karena masih tercatat dalam riwayat transaksi.");
        cout << "Selesaikan atau batalkan riwayat terkait terlebih dahulu.\n";
        return;
    }

    if (sebelum == NULL) {
        head = bantu->next;
    } else {
        sebelum->next = bantu->next;
    }

    delete bantu;

    pesanBerhasil("Data alat berhasil dihapus.");
}

// =====================================================
// SEARCHING - SEQUENTIAL SEARCH
// 26.22.2587 & 26.22.2595
// =====================================================

void cariAlat(Node* head) {
    string kataKunci;
    bool ditemukan = false;

    judul("PENCARIAN DATA ALAT");

    cout << "Masukkan kode atau nama alat: ";
    getline(cin, kataKunci);

    Node* bantu = head;

    while (bantu != NULL) {
        if (bantu->data.kode == kataKunci ||
            bantu->data.nama == kataKunci) {

            garis('-', 45);
            cout << "DATA ALAT DITEMUKAN\n";
            garis('-', 45);

            cout << "Kode     : " << bantu->data.kode << endl;
            cout << "Nama     : " << bantu->data.nama << endl;
            cout << "Kategori : " << bantu->data.kategori << endl;
            cout << "Stok     : " << bantu->data.stok << endl;

            garis('-', 45);

            ditemukan = true;
            break;
        }

        bantu = bantu->next;
    }

    if (!ditemukan) {
        pesanGagal("Data alat tidak ditemukan.");
    }
}

// =====================================================
// SORTING - BUBBLE SORT
// 26.22.2587 & 26.22.2595
// =====================================================

void urutkanAlat(Node* head) {
    if (head == NULL || head->next == NULL) {
        pesanGagal("Data alat belum cukup untuk diurutkan.");
        return;
    }

    bool berubah;

    do {
        berubah = false;
        Node* bantu = head;

        while (bantu->next != NULL) {
            if (bantu->data.stok > bantu->next->data.stok) {
                Alat sementara = bantu->data;
                bantu->data = bantu->next->data;
                bantu->next->data = sementara;

                berubah = true;
            }

            bantu = bantu->next;
        }

    } while (berubah);

    pesanBerhasil("Data berhasil diurutkan berdasarkan stok terkecil.");
}

// =====================================================
// PINJAMAN AKTIF
// 26.22.2587 & 26.22.2595
// =====================================================

PinjamanAktif* cariPinjamanAktif(PinjamanAktif* head,
                                 string nama, string kode) {
    PinjamanAktif* bantu = head;

    while (bantu != NULL) {
        if (bantu->namaPeminjam == nama &&
            bantu->kodeAlat == kode) {
            return bantu;
        }

        bantu = bantu->next;
    }

    return NULL;
}

void tambahPinjamanAktif(PinjamanAktif*& head,
                         string nama, string kode, int jumlah) {

    PinjamanAktif* ditemukan =
        cariPinjamanAktif(head, nama, kode);

    if (ditemukan != NULL) {
        ditemukan->jumlah += jumlah;
        return;
    }

    PinjamanAktif* baru = new PinjamanAktif;

    baru->namaPeminjam = nama;
    baru->kodeAlat = kode;
    baru->jumlah = jumlah;
    baru->next = head;

    head = baru;
}

bool kurangiPinjamanAktif(PinjamanAktif*& head,
                          string nama, string kode, int jumlah) {

    PinjamanAktif* bantu = head;
    PinjamanAktif* sebelum = NULL;

    while (bantu != NULL) {
        if (bantu->namaPeminjam == nama &&
            bantu->kodeAlat == kode) {

            if (bantu->jumlah < jumlah) {
                return false;
            }

            bantu->jumlah -= jumlah;

            if (bantu->jumlah == 0) {
                if (sebelum == NULL) {
                    head = bantu->next;
                } else {
                    sebelum->next = bantu->next;
                }

                delete bantu;
            }

            return true;
        }

        sebelum = bantu;
        bantu = bantu->next;
    }

    return false;
}

// =====================================================
// STACK - RIWAYAT TRANSAKSI
// 26.22.2587 & 26.22.2595
// =====================================================

void tambahRiwayat(Transaksi*& top, string jenis,
                   string nama, string kode,
                   string namaAlat, int jumlah) {

    Transaksi* baru = new Transaksi;

    baru->jenis = jenis;
    baru->namaPeminjam = nama;
    baru->kodeAlat = kode;
    baru->namaAlat = namaAlat;
    baru->jumlah = jumlah;

    baru->next = top;
    top = baru;
}

void tampilkanRiwayat(Transaksi* top) {
    judul("RIWAYAT TRANSAKSI");

    if (top == NULL) {
        cout << "Belum ada riwayat transaksi.\n";
        return;
    }

    garis('-', 86);

    cout << "| ";
    cetakKolom("JENIS", 14);
    cout << "| ";
    cetakKolom("PEMINJAM", 20);
    cout << "| ";
    cetakKolom("KODE ALAT", 12);
    cout << "| ";
    cetakKolom("NAMA ALAT", 18);
    cout << "| ";
    cetakKolom("JUMLAH", 8);
    cout << "|" << endl;

    garis('-', 86);

    Transaksi* bantu = top;

    while (bantu != NULL) {
        cout << "| ";
        cetakKolom(bantu->jenis, 14);
        cout << "| ";
        cetakKolom(bantu->namaPeminjam, 20);
        cout << "| ";
        cetakKolom(bantu->kodeAlat, 12);
        cout << "| ";
        cetakKolom(bantu->namaAlat, 18);
        cout << "| ";
        cout << left << setw(8) << bantu->jumlah;
        cout << "|" << endl;

        bantu = bantu->next;
    }

    garis('-', 86);
}

// =====================================================
// QUEUE - ANTREAN PEMINJAMAN
// 26.22.2587 & 26.22.2595
// =====================================================

void tambahAntrean(Peminjaman*& front, Peminjaman*& rear,
                   Node* head) {

    string nama, kode;
    int jumlah;

    judul("TAMBAH ANTREAN PEMINJAMAN");

    cout << "Nama peminjam : ";
    getline(cin, nama);

    if (nama.empty()) {
        pesanGagal("Nama peminjam tidak boleh kosong.");
        return;
    }

    cout << "Kode alat     : ";
    getline(cin, kode);

    Node* alat = cariNodeByKode(head, kode);

    if (alat == NULL) {
        pesanGagal("Kode alat tidak ditemukan.");
        return;
    }

    jumlah = inputAngka("Jumlah pinjam : ");

    if (jumlah <= 0) {
        pesanGagal("Jumlah pinjam harus lebih dari 0.");
        return;
    }

    Peminjaman* baru = new Peminjaman;

    baru->namaPeminjam = nama;
    baru->kodeAlat = kode;
    baru->jumlah = jumlah;
    baru->next = NULL;

    if (front == NULL) {
        front = baru;
        rear = baru;
    } else {
        rear->next = baru;
        rear = baru;
    }

    pesanBerhasil("Permintaan berhasil masuk ke antrean.");
}

void tampilkanAntrean(Peminjaman* front) {
    judul("ANTREAN PEMINJAMAN");

    if (front == NULL) {
        cout << "Antrean peminjaman kosong.\n";
        return;
    }

    garis('-', 52);

    cout << "| ";
    cetakKolom("NAMA PEMINJAM", 20);
    cout << "| ";
    cetakKolom("KODE ALAT", 12);
    cout << "| ";
    cetakKolom("JUMLAH", 8);
    cout << "|" << endl;

    garis('-', 52);

    Peminjaman* bantu = front;

    while (bantu != NULL) {
        cout << "| ";
        cetakKolom(bantu->namaPeminjam, 20);
        cout << "| ";
        cetakKolom(bantu->kodeAlat, 12);
        cout << "| ";
        cout << left << setw(8) << bantu->jumlah;
        cout << "|" << endl;

        bantu = bantu->next;
    }

    garis('-', 52);
}

void prosesAntrean(Peminjaman*& front, Peminjaman*& rear,
                   Node* head, Transaksi*& top,
                   PinjamanAktif*& pinjamanAktif) {

    if (front == NULL) {
        pesanGagal("Antrean peminjaman kosong.");
        return;
    }

    Peminjaman* proses = front;

    Node* alat = cariNodeByKode(head, proses->kodeAlat);

    judul("PROSES PEMINJAMAN");

    cout << "Nama peminjam : " << proses->namaPeminjam << endl;
    cout << "Kode alat     : " << proses->kodeAlat << endl;
    cout << "Jumlah        : " << proses->jumlah << endl;

    if (alat == NULL) {
        pesanGagal("Data alat tidak ditemukan.");
    } else if (alat->data.stok < proses->jumlah) {
        pesanGagal("Stok alat tidak mencukupi.");
    } else {
        alat->data.stok -= proses->jumlah;

        tambahPinjamanAktif(
            pinjamanAktif,
            proses->namaPeminjam,
            alat->data.kode,
            proses->jumlah
        );

        tambahRiwayat(top, "PEMINJAMAN",
                      proses->namaPeminjam,
                      alat->data.kode,
                      alat->data.nama,
                      proses->jumlah);

        pesanBerhasil("Peminjaman berhasil diproses.");
        cout << "Sisa stok: " << alat->data.stok << endl;
    }

    front = front->next;

    if (front == NULL) {
        rear = NULL;
    }

    delete proses;
}

// =====================================================
// PENGEMBALIAN ALAT
// 26.22.2587 & 26.22.2595
// =====================================================

void pengembalianAlat(Node* head, Transaksi*& top,
                      PinjamanAktif*& pinjamanAktif) {

    string nama, kode;
    int jumlah;

    judul("PENGEMBALIAN ALAT");

    cout << "Nama peminjam : ";
    getline(cin, nama);

    if (nama.empty()) {
        pesanGagal("Nama peminjam tidak boleh kosong.");
        return;
    }

    cout << "Kode alat     : ";
    getline(cin, kode);

    Node* alat = cariNodeByKode(head, kode);

    if (alat == NULL) {
        pesanGagal("Data alat tidak ditemukan.");
        return;
    }

    // Memeriksa apakah peminjam benar-benar memiliki pinjaman
    PinjamanAktif* pinjaman =
        cariPinjamanAktif(pinjamanAktif, nama, kode);

    if (pinjaman == NULL || pinjaman->jumlah <= 0) {
        pesanGagal("Peminjam tidak memiliki pinjaman aktif untuk alat ini.");
        return;
    }

    cout << "\nNama alat              : " << alat->data.nama << endl;
    cout << "Stok saat ini          : " << alat->data.stok << endl;
    cout << "Jumlah masih dipinjam  : " << pinjaman->jumlah << endl;

    jumlah = inputAngka("Jumlah kembali         : ");

    if (jumlah <= 0) {
        pesanGagal("Jumlah pengembalian harus lebih dari 0.");
        return;
    }

    if (jumlah > pinjaman->jumlah) {
        pesanGagal("Jumlah pengembalian melebihi jumlah yang masih dipinjam.");
        return;
    }

    int stokSebelum = alat->data.stok;

    // Mengurangi catatan pinjaman aktif
    if (!kurangiPinjamanAktif(
            pinjamanAktif, nama, kode, jumlah)) {
        pesanGagal("Catatan pinjaman aktif tidak dapat diperbarui.");
        return;
    }

    alat->data.stok += jumlah;

    tambahRiwayat(top, "PENGEMBALIAN",
                  nama, alat->data.kode,
                  alat->data.nama, jumlah);

    pesanBerhasil("Pengembalian alat berhasil dicatat.");

    cout << "\nStok sebelum pengembalian : "
         << stokSebelum << endl;

    cout << "Jumlah dikembalikan      : "
         << jumlah << endl;

    cout << "Stok setelah pengembalian: "
         << alat->data.stok << endl;

    tampilkanAlat(head);
}

// =====================================================
// UNDO TRANSAKSI
// 26.22.2587 & 26.22.2595
// =====================================================

void undoTransaksi(Node* head, Transaksi*& top,
                   PinjamanAktif*& pinjamanAktif) {

    if (top == NULL) {
        pesanGagal("Belum ada transaksi yang dapat dibatalkan.");
        return;
    }

    Node* alat = cariNodeByKode(head, top->kodeAlat);

    if (alat == NULL) {
        pesanGagal("Data alat sudah tidak tersedia. Undo dibatalkan.");
        return;
    }

    judul("UNDO TRANSAKSI TERAKHIR");

    if (top->jenis == "PEMINJAMAN") {

        // Pastikan catatan pinjaman aktif dapat dikurangi
        PinjamanAktif* pinjaman =
            cariPinjamanAktif(pinjamanAktif,
                              top->namaPeminjam,
                              top->kodeAlat);

        if (pinjaman == NULL || pinjaman->jumlah < top->jumlah) {
            pesanGagal("Catatan pinjaman aktif tidak sesuai. Undo dibatalkan.");
            return;
        }

        kurangiPinjamanAktif(
            pinjamanAktif,
            top->namaPeminjam,
            top->kodeAlat,
            top->jumlah
        );

        alat->data.stok += top->jumlah;

        cout << "Peminjaman terakhir berhasil dibatalkan.\n";

    } else if (top->jenis == "PENGEMBALIAN") {

        // Stok tidak boleh kurang jika pengembalian dibatalkan
        if (alat->data.stok < top->jumlah) {
            pesanGagal("Stok tidak mencukupi untuk membatalkan pengembalian.");
            return;
        }

        // Pengembalian dibatalkan, jumlah pinjaman aktif dikembalikan
        tambahPinjamanAktif(
            pinjamanAktif,
            top->namaPeminjam,
            top->kodeAlat,
            top->jumlah
        );

        alat->data.stok -= top->jumlah;

        cout << "Pengembalian terakhir berhasil dibatalkan.\n";

    } else {
        pesanGagal("Jenis transaksi tidak dikenali.");
        return;
    }

    cout << "\nDetail transaksi:\n";
    cout << "Jenis transaksi : " << top->jenis << endl;
    cout << "Nama peminjam   : " << top->namaPeminjam << endl;
    cout << "Nama alat       : " << top->namaAlat << endl;
    cout << "Jumlah          : " << top->jumlah << endl;
    cout << "Stok terbaru    : " << alat->data.stok << endl;

    Transaksi* hapus = top;
    top = top->next;

    delete hapus;

    pesanBerhasil("Undo transaksi selesai.");

    tampilkanAlat(head);
}

// =====================================================
// MEMBERSIHKAN MEMORY
// =====================================================

void hapusSemuaAlat(Node*& head) {
    while (head != NULL) {
        Node* hapus = head;
        head = head->next;
        delete hapus;
    }
}

void hapusSemuaAntrean(Peminjaman*& front, Peminjaman*& rear) {
    while (front != NULL) {
        Peminjaman* hapus = front;
        front = front->next;
        delete hapus;
    }

    rear = NULL;
}

void hapusSemuaRiwayat(Transaksi*& top) {
    while (top != NULL) {
        Transaksi* hapus = top;
        top = top->next;
        delete hapus;
    }
}

void hapusSemuaPinjamanAktif(PinjamanAktif*& head) {
    while (head != NULL) {
        PinjamanAktif* hapus = head;
        head = head->next;
        delete hapus;
    }
}

// =====================================================
// MENU UTAMA
// 26.22.2587 & 26.22.2595
// =====================================================

void tampilkanMenu() {
    cout << endl;
    garis('=', 76);

    cout << "             SISTEM PEMINJAMAN ALAT LABORATORIUM\n";

    garis('=', 76);

    cout << "\n  [1]  TAMBAH DATA ALAT\n";
    cout << "  [2]  TAMPILKAN DATA ALAT\n";
    cout << "  [3]  EDIT DATA ALAT\n";
    cout << "  [4]  HAPUS DATA ALAT\n";
    cout << "  [5]  CARI DATA ALAT\n";
    cout << "  [6]  URUTKAN DATA ALAT\n";

    garis('-', 76);

    cout << "  [7]  TAMBAH ANTREAN PEMINJAMAN\n";
    cout << "  [8]  TAMPILKAN ANTREAN PEMINJAMAN\n";
    cout << "  [9]  PROSES ANTREAN PEMINJAMAN\n";
    cout << "  [10] PENGEMBALIAN ALAT\n";

    garis('-', 76);

    cout << "  [11] RIWAYAT TRANSAKSI\n";
    cout << "  [12] UNDO TRANSAKSI TERAKHIR\n";

    garis('-', 76);

    cout << "  [0]  KELUAR PROGRAM\n";

    garis('=', 76);
}

// =====================================================
// MAIN PROGRAM
// 26.22.2587 & 26.22.2595
// =====================================================

int main() {
    Node* head = NULL;

    Peminjaman* front = NULL;
    Peminjaman* rear = NULL;

    Transaksi* top = NULL;

    PinjamanAktif* pinjamanAktif = NULL;

    // DATA DUMMY AWAL
    tambahData(head, "ALT001", "Mikroskop", "Optik", 10);
    tambahData(head, "ALT002", "Laptop", "Elektronik", 15);
    tambahData(head, "ALT003", "Proyektor", "Elektronik", 5);
    tambahData(head, "ALT004", "Multimeter", "Elektrik", 8);
    tambahData(head, "ALT005", "Kamera Digital", "Multimedia", 12);

    int pilihan;

    do {
        tampilkanMenu();

        pilihan = inputAngka("\nPilih menu [0-12]: ");

        switch (pilihan) {
            case 1:
                tambahAlat(head);
                break;

            case 2:
                tampilkanAlat(head);
                break;

            case 3:
                editAlat(head);
                break;

            case 4:
                hapusAlat(head, front, pinjamanAktif, top);
                break;

            case 5:
                cariAlat(head);
                break;

            case 6:
                urutkanAlat(head);
                tampilkanAlat(head);
                break;

            case 7:
                tambahAntrean(front, rear, head);
                break;

            case 8:
                tampilkanAntrean(front);
                break;

            case 9:
                prosesAntrean(front, rear, head, top,
                              pinjamanAktif);
                break;

            case 10:
                pengembalianAlat(head, top, pinjamanAktif);
                break;

            case 11:
                tampilkanRiwayat(top);
                break;

            case 12:
                undoTransaksi(head, top, pinjamanAktif);
                break;

            case 0:
                cout << "\n";
                garis('=', 76);
                cout << "       TERIMA KASIH TELAH MENGGUNAKAN PROGRAM\n";
                garis('=', 76);
                break;

            default:
                pesanGagal("Pilihan menu tidak tersedia. Silakan pilih kembali.");
        }

    } while (pilihan != 0);

    // MEMBERSIHKAN MEMORY
    hapusSemuaAlat(head);
    hapusSemuaAntrean(front, rear);
    hapusSemuaRiwayat(top);
    hapusSemuaPinjamanAktif(pinjamanAktif);

    return 0;
}

