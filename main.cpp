#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <cctype>
using namespace std;

struct PaketWisata {
    int id;
    string nama;
    string kategori;
    int harga;
};

// Hash Table Paket Wisata
class HashTablePaket {
private:
    static const int UKURAN = 31;
    vector<PaketWisata> tabel[UKURAN];

    int fungsiHash(int id) {
        return id % UKURAN;
    }

public:
    void insert(PaketWisata paket) {
        int indeks = fungsiHash(paket.id);
        tabel[indeks].push_back(paket);
    }

    bool search(int id, PaketWisata &hasil) {
        int indeks = fungsiHash(id);

        for (int i = 0; i < tabel[indeks].size(); i++) {
            if (tabel[indeks][i].id == id) {
                hasil = tabel[indeks][i];
                return true;
            }
        }

        return false;
    }
};

struct Booking {
    int idBooking;
    vector<PaketWisata> daftarPaket;
    long long totalHarga;
};

class HashTableBooking {
private:
    static const int UKURAN = 31;
    vector<Booking> tabel[UKURAN];

    int fungsiHash(int id) {
        return id % UKURAN;
    }

public:
    void insert(Booking booking) {
        int indeks = fungsiHash(booking.idBooking);
        tabel[indeks].push_back(booking);
    }

    bool search(int id, Booking &hasil) {
        int indeks = fungsiHash(id);

        for (int i = 0; i < tabel[indeks].size(); i++) {
            if (tabel[indeks][i].idBooking == id) {
                hasil = tabel[indeks][i];
                return true;
            }
        }

        return false;
    }
};

string ubahKeHurufKecil(string teks) {
    for (int i = 0; i < teks.length(); i++) {
        teks[i] = tolower(teks[i]);
    }
    return teks;
}

void tampilkanPaket(vector<PaketWisata> daftar) {
    if (daftar.empty()) {
        cout << "\nData paket wisata tidak ditemukan.\n";
        return;
    }

    cout << "\n+-----+----------------------------------------+------------+--------------+\n";
    cout << "| ID  | Nama Paket Wisata                      | Kategori   | Harga (Rp)   |\n";
    cout << "+-----+----------------------------------------+------------+--------------+\n";
    for (int i = 0; i < daftar.size(); i++) {
        cout << "| " << left << setw(3) << daftar[i].id << " | "
             << setw(38) << daftar[i].nama << " | "
             << setw(10) << daftar[i].kategori << " | "
             << right << setw(12) << daftar[i].harga << " |\n";
    }
    cout << "+-----+----------------------------------------+------------+--------------+\n";
}

// Bubble Sort berdasarkan harga
void sortHarga(vector<PaketWisata> &daftar, bool termurahKeTermahal) {
    int n = daftar.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (termurahKeTermahal) {
                if (daftar[j].harga > daftar[j + 1].harga) {
                    swap(daftar[j], daftar[j + 1]);
                }
            } else {
                if (daftar[j].harga < daftar[j + 1].harga) {
                    swap(daftar[j], daftar[j + 1]);
                }
            }
        }
    }
}

// Bubble Sort berdasarkan kategori dulu, baru harga
void sortKategoriDanHarga(vector<PaketWisata> &daftar, bool termurahKeTermahal) {
    int n = daftar.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (daftar[j].kategori > daftar[j + 1].kategori) {
                swap(daftar[j], daftar[j + 1]);
            } else if (daftar[j].kategori == daftar[j + 1].kategori) {
                if (termurahKeTermahal && daftar[j].harga > daftar[j + 1].harga) {
                    swap(daftar[j], daftar[j + 1]);
                } else if (!termurahKeTermahal && daftar[j].harga < daftar[j + 1].harga) {
                    swap(daftar[j], daftar[j + 1]);
                }
            }
        }
    }
}

// Linear Search berdasarkan nama destinasi
vector<PaketWisata> cariNamaDestinasi(vector<PaketWisata> daftar, string keyword) {
    vector<PaketWisata> hasil;
    string keyKecil = ubahKeHurufKecil(keyword);

    for (int i = 0; i < daftar.size(); i++) {
        string namaKecil = ubahKeHurufKecil(daftar[i].nama);
        if (namaKecil.find(keyKecil) != string::npos) {
            hasil.push_back(daftar[i]);
        }
    }
    return hasil;
}

// Binary Search berdasarkan rentang harga
vector<PaketWisata> cariRentangHarga(vector<PaketWisata> daftar, int hargaMin, int hargaMax) {
    sortHarga(daftar, true);

    vector<PaketWisata> hasil;
    int kiri = 0;
    int kanan = daftar.size() - 1;
    int indeksAwal = daftar.size();

    while (kiri <= kanan) {
        int tengah = (kiri + kanan) / 2;
        if (daftar[tengah].harga >= hargaMin) {
            indeksAwal = tengah;
            kanan = tengah - 1;
        } else {
            kiri = tengah + 1;
        }
    }

    for (int i = indeksAwal; i < daftar.size(); i++) {
        if (daftar[i].harga <= hargaMax) {
            hasil.push_back(daftar[i]);
        } else {
            break;
        }
    }

    return hasil;
}

// Cari Paket berdasarkan ID
void cariPaketID(HashTablePaket &hashPaket) {
    int id;
    PaketWisata hasil;

    cout << "\n=== CARI PAKET BERDASARKAN ID ===\n";
    cout << "Masukkan ID Paket: ";
    cin >> id;

    if (hashPaket.search(id, hasil)) {
        cout << "\nPaket berhasil ditemukan!\n";

        cout << "----------------------------------------\n";
        cout << "ID       : " << hasil.id << endl;
        cout << "Nama     : " << hasil.nama << endl;
        cout << "Kategori : " << hasil.kategori << endl;
        cout << "Harga    : Rp " << hasil.harga << endl;
        cout << "----------------------------------------\n";
    } else {
        cout << "\nPaket dengan ID " << id
             << " tidak ditemukan.\n";
    }
}

// Menampilkan Keranjang
void tampilkanKeranjang(vector<PaketWisata> keranjang) {
    if (keranjang.empty()) {
        cout << "\nKeranjang booking masih kosong.\n";
        return;
    }

    long long total = 0;

    cout << "\n========== KERANJANG BOOKING ==========\n";

    for (int i = 0; i < keranjang.size(); i++) {
        cout << "\n" << i + 1 << ". "
             << keranjang[i].nama << endl;

        cout << "   ID       : " << keranjang[i].id << endl;
        cout << "   Kategori : " << keranjang[i].kategori << endl;
        cout << "   Harga    : Rp " << keranjang[i].harga << endl;

        total += keranjang[i].harga;
    }

    cout << "\n---------------------------------------\n";
    cout << "Total Harga: Rp " << total << endl;
    cout << "=======================================\n";
}

// Menambahkan paket ke keranjang
void tambahKeranjang(
    HashTablePaket &hashPaket,
    vector<PaketWisata> &keranjang
) {
    int id;
    PaketWisata hasil;

    cout << "\n=== TAMBAH PAKET KE KERANJANG ===\n";
    cout << "Masukkan ID Paket: ";
    cin >> id;

    if (hashPaket.search(id, hasil)) {
        for (int i = 0; i < keranjang.size(); i++) {
            if (keranjang[i].id == id) {
                cout << "\nPaket sudah ada di keranjang!\n";
                return;
            }
        }

        keranjang.push_back(hasil);

        cout << "\nPaket berhasil ditambahkan!\n";
        cout << "Nama  : " << hasil.nama << endl;
        cout << "Harga : Rp " << hasil.harga << endl;

    } else {
        cout << "\nID Paket tidak ditemukan!\n";
    }
}

// Hapus paket dari Keranjang
void hapusKeranjang(vector<PaketWisata> &keranjang) {
    if (keranjang.empty()) {
        cout << "\nKeranjang masih kosong!\n";
        return;
    }

    int id;
    cout << "\n=== HAPUS PAKET DARI KERANJANG ===\n";
    cout << "Masukkan ID Paket yang ingin dihapus: ";
    cin >> id;

    for (int i = 0; i < keranjang.size(); i++) {
        if (keranjang[i].id == id) {

            cout << "\nPaket " << keranjang[i].nama
                 << " berhasil dihapus!\n";

            keranjang.erase(keranjang.begin() + i);
            return;
        }
    }

    cout << "\nPaket tidak ditemukan dalam keranjang!\n";
}

// Checkout Pesanan di Keranjang
void checkout(
    vector<PaketWisata> &keranjang,
    HashTableBooking &riwayat,
    int &nomorBooking
) {
    if (keranjang.empty()) {
        cout << "\nKeranjang kosong. Tidak dapat checkout!\n";
        return;
    }

    Booking booking;

    booking.idBooking = nomorBooking;
    booking.daftarPaket = keranjang;
    booking.totalHarga = 0;

    for (int i = 0; i < keranjang.size(); i++) {
        booking.totalHarga += keranjang[i].harga;
    }

    riwayat.insert(booking);

    cout << "\n========== BOOKING BERHASIL ==========\n";
    cout << "ID Booking : " << booking.idBooking << endl;

    cout << "\nDaftar Paket:\n";

    for (int i = 0; i < booking.daftarPaket.size(); i++) {
        cout << i + 1 << ". "
             << booking.daftarPaket[i].nama
             << " - Rp "
             << booking.daftarPaket[i].harga
             << endl;
    }

    cout << "\nTotal Pembayaran : Rp "
         << booking.totalHarga << endl;

    cout << "======================================\n";

    nomorBooking++;

    keranjang.clear();

    cout << "Keranjang berhasil dikosongkan.\n";
}

// Riwayat Booking
void cariRiwayat(HashTableBooking &riwayat) {
    int id;
    Booking hasil;

    cout << "\n=== RIWAYAT PEMESANAN ===\n";
    cout << "Masukkan ID Booking: ";
    cin >> id;

    if (riwayat.search(id, hasil)) {

        cout << "\nBooking berhasil ditemukan!\n";
        cout << "--------------------------------------\n";

        cout << "ID Booking : " << hasil.idBooking << endl;

        cout << "\nDaftar Paket yang Dipesan:\n";

        for (int i = 0; i < hasil.daftarPaket.size(); i++) {
            cout << i + 1 << ". "
                 << hasil.daftarPaket[i].nama << endl;

            cout << "   ID Paket : "
                 << hasil.daftarPaket[i].id << endl;

            cout << "   Harga    : Rp "
                 << hasil.daftarPaket[i].harga << endl;
        }

        cout << "\nTotal Pembayaran : Rp "
             << hasil.totalHarga << endl;

        cout << "--------------------------------------\n";

    } else {
        cout << "\nRiwayat booking dengan ID "
             << id << " tidak ditemukan.\n";
    }
}

// ============================================================
// FITUR 5: Simulasi Rekomendasi Urutan Kunjungan Wisata
// Traversal Graf (BFS & DFS) mulai dari Bandara/Terminal Pusat (Titik 0)
// ============================================================
struct Sisi {
    int tujuan;
    int jarak;   // dalam km
};

// [FITUR 7 - MST] struct untuk menyimpan sisi lengkap (asal, tujuan, jarak)
struct SisiLengkap {
    int a;
    int b;
    int jarak;
};

class GrafWisata {
private:
    static const int JUMLAH_TITIK = 10;
    vector<Sisi> adj[JUMLAH_TITIK];   // adjacency list

public:
    GrafWisata() {
        // Graf tak berarah sesuai gambar pada soal (Titik 0 - 9)
        tambahSisi(0, 1, 5);
        tambahSisi(0, 2, 3);
        tambahSisi(0, 4, 7);
        tambahSisi(1, 3, 4);
        tambahSisi(1, 5, 6);
        tambahSisi(2, 4, 2);
        tambahSisi(2, 6, 9);
        tambahSisi(3, 5, 3);
        tambahSisi(3, 7, 8);
        tambahSisi(4, 6, 5);
        tambahSisi(4, 8, 6);
        tambahSisi(5, 7, 4);
        tambahSisi(5, 9, 7);
        tambahSisi(6, 8, 3);
        tambahSisi(7, 9, 2);
        tambahSisi(8, 9, 5);
    }

    void tambahSisi(int a, int b, int jarak) {
        adj[a].push_back({b, jarak});
        adj[b].push_back({a, jarak});
    }

    void tampilkanGraf() {
        cout << "\n--- Daftar Koneksi Antar Titik Wisata (jarak dalam km) ---\n";
        for (int i = 0; i < JUMLAH_TITIK; i++) {
            cout << "Titik " << i << " : ";
            for (int j = 0; j < adj[i].size(); j++) {
                cout << adj[i][j].tujuan << "(" << adj[i][j].jarak << " km)";
                if (j < adj[i].size() - 1) cout << ", ";
            }
            cout << endl;
        }
    }

    // BFS: tetangga diurutkan dari lokasi TERDEKAT (jarak kecil) per tahap
    void bfs(int awal) {
        bool dikunjungi[JUMLAH_TITIK] = {false};
        int level[JUMLAH_TITIK];
        int asal[JUMLAH_TITIK];
        vector<int> antrian;      // queue manual (array + indeks depan)
        int depan = 0;
        vector<int> urutan;

        for (int i = 0; i < JUMLAH_TITIK; i++) {
            level[i] = -1;
            asal[i] = -1;
        }

        dikunjungi[awal] = true;
        level[awal] = 0;
        antrian.push_back(awal);

        cout << "\n=== BFS (Berdasarkan Lokasi Terdekat per Tahap) ===\n";

        while (depan < antrian.size()) {
            int sekarang = antrian[depan];
            depan++;
            urutan.push_back(sekarang);

            // salin lalu urutkan tetangga dari jarak terdekat
            vector<Sisi> tetangga = adj[sekarang];
            for (int i = 0; i < (int)tetangga.size() - 1; i++) {
                for (int j = 0; j < (int)tetangga.size() - i - 1; j++) {
                    if (tetangga[j].jarak > tetangga[j + 1].jarak ||
                        (tetangga[j].jarak == tetangga[j + 1].jarak &&
                         tetangga[j].tujuan > tetangga[j + 1].tujuan)) {
                        swap(tetangga[j], tetangga[j + 1]);
                    }
                }
            }

            for (int i = 0; i < tetangga.size(); i++) {
                int next = tetangga[i].tujuan;
                if (!dikunjungi[next]) {
                    dikunjungi[next] = true;
                    level[next] = level[sekarang] + 1;
                    asal[next] = sekarang;
                    antrian.push_back(next);
                }
            }
        }

        // Tampilkan per tahap (level)
        int maxLevel = 0;
        for (int i = 0; i < JUMLAH_TITIK; i++) {
            if (level[i] > maxLevel) maxLevel = level[i];
        }

        for (int l = 0; l <= maxLevel; l++) {
            cout << "Tahap " << l << " : ";
            bool pertama = true;
            for (int i = 0; i < urutan.size(); i++) {
                if (level[urutan[i]] == l) {
                    if (!pertama) cout << ", ";
                    cout << urutan[i];
                    if (asal[urutan[i]] != -1) cout << " (dari " << asal[urutan[i]] << ")";
                    pertama = false;
                }
            }
            cout << endl;
        }

        cout << "\nUrutan kunjungan BFS : ";
        for (int i = 0; i < urutan.size(); i++) {
            cout << urutan[i];
            if (i < urutan.size() - 1) cout << " -> ";
        }
        cout << endl;
    }

    // DFS rekursif: eksplorasi rute sedalam mungkin, tetangga diurutkan nomor titik terkecil
    void dfsRekursif(int sekarang, bool dikunjungi[], vector<int> &urutan, int kedalaman) {
        dikunjungi[sekarang] = true;
        urutan.push_back(sekarang);

        cout << "  ";
        for (int i = 0; i < kedalaman; i++) cout << "  ";
        cout << "Titik " << sekarang << " (kedalaman " << kedalaman << ")\n";

        vector<Sisi> tetangga = adj[sekarang];
        for (int i = 0; i < (int)tetangga.size() - 1; i++) {
            for (int j = 0; j < (int)tetangga.size() - i - 1; j++) {
                if (tetangga[j].tujuan > tetangga[j + 1].tujuan) {
                    swap(tetangga[j], tetangga[j + 1]);
                }
            }
        }

        for (int i = 0; i < tetangga.size(); i++) {
            if (!dikunjungi[tetangga[i].tujuan]) {
                dfsRekursif(tetangga[i].tujuan, dikunjungi, urutan, kedalaman + 1);
            }
        }
    }

    void dfs(int awal) {
        bool dikunjungi[JUMLAH_TITIK] = {false};
        vector<int> urutan;

        cout << "\n=== DFS (Eksplorasi Rute Mendalam) ===\n";
        cout << "Jejak penelusuran (indentasi = kedalaman):\n";
        dfsRekursif(awal, dikunjungi, urutan, 0);

        cout << "\nUrutan kunjungan DFS : ";
        for (int i = 0; i < urutan.size(); i++) {
            cout << urutan[i];
            if (i < urutan.size() - 1) cout << " -> ";
        }
        cout << endl;
    }

    // FITUR 6: Rute terpendek pakai Dijkstra, selalu mulai dari titik 0
    void dijkstra(int tujuan) {
        int jarak[JUMLAH_TITIK];    // jarak terpendek dari titik 0 ke tiap titik
        bool sudah[JUMLAH_TITIK];   // titik yang sudah selesai diproses
        int asal[JUMLAH_TITIK];     // nyimpen lewat mana, biar rutenya bisa dicetak
        int tarif = 3500;           // tarif per km (Nusantara Tour & Travel)

        for (int i = 0; i < JUMLAH_TITIK; i++) {
            jarak[i] = 9999;        // angka besar, artinya belum ketemu jalannya
            sudah[i] = false;
            asal[i] = -1;
        }
        jarak[0] = 0;

        for (int k = 0; k < JUMLAH_TITIK; k++) {
            // cari titik belum diproses yang jaraknya paling kecil
            int u = -1;
            for (int i = 0; i < JUMLAH_TITIK; i++) {
                if (sudah[i] == false) {
                    if (u == -1 || jarak[i] < jarak[u]) {
                        u = i;
                    }
                }
            }

            if (u == -1 || jarak[u] == 9999) break;
            sudah[u] = true;

            // cek tetangga u, kalau lewat u lebih dekat maka diupdate
            for (int j = 0; j < adj[u].size(); j++) {
                int v = adj[u][j].tujuan;
                int w = adj[u][j].jarak;
                if (jarak[u] + w < jarak[v]) {
                    jarak[v] = jarak[u] + w;
                    asal[v] = u;
                }
            }
        }

        cout << "\n=== RUTE TERPENDEK (DIJKSTRA) ===\n";
        cout << "Dari titik 0 ke titik " << tujuan << endl;

        if (jarak[tujuan] == 9999) {
            cout << "Titik " << tujuan << " tidak bisa dijangkau.\n";
            return;
        }

        // rute dicatat dari tujuan mundur ke titik 0, jadi dicetaknya dari belakang
        int rute[JUMLAH_TITIK];
        int jumlah = 0;
        int x = tujuan;
        while (x != -1) {
            rute[jumlah] = x;
            jumlah++;
            x = asal[x];
        }

        cout << "\nRute terpendek : ";
        for (int i = jumlah - 1; i >= 0; i--) {
            cout << rute[i];
            if (i > 0) cout << " -> ";
        }
        cout << endl;

        cout << "Total jarak    : " << jarak[tujuan] << " km" << endl;
        cout << "Tarif per km   : Rp " << tarif << endl;
        cout << "Total ongkos   : Rp " << jarak[tujuan] * tarif << endl;
    }

    // ============================================================
    // FITUR 7: Minimum Spanning Tree (Kruskal) - Jalur Shuttle Bus
    // ============================================================

    // Union-Find: cari "ketua" dari kelompok titik x
    int cariInduk(int induk[], int x) {
        while (induk[x] != x) {
            induk[x] = induk[induk[x]];   // path compression
            x = induk[x];
        }
        return x;
    }

    void kruskal() {
        // 1. kumpulkan semua sisi (a < b supaya tidak dobel, graf tak berarah)
        vector<SisiLengkap> semuaSisi;
        for (int i = 0; i < JUMLAH_TITIK; i++) {
            for (int j = 0; j < adj[i].size(); j++) {
                if (i < adj[i][j].tujuan) {
                    semuaSisi.push_back({i, adj[i][j].tujuan, adj[i][j].jarak});
                }
            }
        }

        // 2. urutkan dari jarak terkecil (bubble sort, tie-break nomor titik)
        int n = semuaSisi.size();
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - i - 1; j++) {
                if (semuaSisi[j].jarak > semuaSisi[j + 1].jarak ||
                    (semuaSisi[j].jarak == semuaSisi[j + 1].jarak &&
                     (semuaSisi[j].a > semuaSisi[j + 1].a ||
                      (semuaSisi[j].a == semuaSisi[j + 1].a &&
                       semuaSisi[j].b > semuaSisi[j + 1].b)))) {
                    swap(semuaSisi[j], semuaSisi[j + 1]);
                }
            }
        }

        // 3. Union-Find: awalnya tiap titik jadi kelompok sendiri
        int induk[JUMLAH_TITIK];
        for (int i = 0; i < JUMLAH_TITIK; i++) induk[i] = i;

        cout << "\n=== JALUR SHUTTLE BUS MINIMUM (KRUSKAL) ===\n";
        cout << "Proses pemilihan sisi (urut dari terpendek):\n";

        vector<SisiLengkap> hasil;
        int totalJarak = 0;

        for (int i = 0; i < n; i++) {
            int ra = cariInduk(induk, semuaSisi[i].a);
            int rb = cariInduk(induk, semuaSisi[i].b);

            cout << "  (" << semuaSisi[i].a << " - " << semuaSisi[i].b
                 << ", " << semuaSisi[i].jarak << " km) : ";

            if (ra != rb) {
                induk[ra] = rb;   // gabungkan dua kelompok
                hasil.push_back(semuaSisi[i]);
                totalJarak += semuaSisi[i].jarak;
                cout << "DIPILIH\n";
            } else {
                cout << "ditolak (membentuk siklus)\n";
            }

            if (hasil.size() == JUMLAH_TITIK - 1) break;   // MST sudah lengkap
        }

        cout << "\nJalur shuttle bus yang dipilih:\n";
        for (int i = 0; i < hasil.size(); i++) {
            cout << i + 1 << ". Titik " << hasil[i].a << " <-> Titik "
                 << hasil[i].b << " : " << hasil[i].jarak << " km\n";
        }
        cout << "\nTotal jarak tempuh minimum : " << totalJarak << " km\n";
    }
};

// Menu simulasi penelusuran titik wisata
void simulasiTraversal(GrafWisata &graf) {
    int pilih;
    cout << "\n=== SIMULASI REKOMENDASI URUTAN KUNJUNGAN WISATA ===\n";
    cout << "Titik awal: Bandara / Terminal Pusat (Titik 0)\n";
    graf.tampilkanGraf();

    cout << "\n1. BFS (lokasi terdekat per tahap)\n";
    cout << "2. DFS (eksplorasi rute mendalam)\n";
    cout << "3. Tampilkan Keduanya\n";
    cout << "Pilih metode: ";
    cin >> pilih;

    if (pilih == 1) {
        graf.bfs(0);
    } else if (pilih == 2) {
        graf.dfs(0);
    } else if (pilih == 3) {
        graf.bfs(0);
        graf.dfs(0);
    } else {
        cout << "Pilihan tidak valid.\n";
    }
}

// Menu rute terpendek (Dijkstra)
void simulasiRuteTerpendek(GrafWisata &graf) {
    int tujuan;
    cout << "\n=== RUTE TERPENDEK & ONGKOS PERJALANAN ===\n";
    cout << "Titik awal: Bandara / Terminal Pusat (Titik 0)\n";
    graf.tampilkanGraf();

    cout << "\nMau ke titik berapa (0-9)? ";
    cin >> tujuan;

    if (cin.fail() || tujuan < 0 || tujuan > 9) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Titik tidak ada, pilih 0 sampai 9 ya.\n";
    } else {
        graf.dijkstra(tujuan);
    }
}

// Menu jalur shuttle bus (MST)
void simulasiMST(GrafWisata &graf) {
    cout << "\n=== PERENCANAAN JALUR SHUTTLE BUS WISATA ===\n";
    graf.tampilkanGraf();
    graf.kruskal();
}

int main() {
    vector<PaketWisata> daftarPaket = {
        {201, "Trekking Air Terjun Sipiso-piso", "Alam", 150000},
        {202, "Camping Bukit Holbung", "Alam", 200000},
        {203, "Snorkeling Pulau Weh", "Alam", 350000},
        {204, "Sunrise Gunung Sibayak", "Alam", 175000},
        {205, "Wisata Danau Toba & Samosir", "Alam", 250000},
        {206, "Tur Kuliner Malam Merdeka Walk", "Kuliner", 120000},
        {207, "Wisata Kopi Tradisional Sidikalang", "Kuliner", 95000},
        {208, "Food Tour Durian & Seafood", "Kuliner", 180000},
        {209, "Kelas Masak Masakan Tradisional", "Kuliner", 220000},
        {210, "Jajanan Pasar Lama Heritage", "Kuliner", 85000},
        {211, "Tur Istana Maimun & Masjid Raya", "Sejarah", 75000},
        {212, "Kunjungan Museum Negeri", "Sejarah", 50000},
        {213, "Wisata Rumah Tjong A Fie", "Sejarah", 65000},
        {214, "Napak Tilas Desa Adat Huta Siallagan", "Sejarah", 110000},
        {215, "Eksplorasi Benteng & Gedung Tua", "Sejarah", 90000},
        {216, "Tiket Terusan Mikie Funland", "Hiburan", 135000},
        {217, "Wahana Air Waterpark", "Hiburan", 100000},
        {218, "Konser Musik & Festival Budaya", "Hiburan", 275000},
        {219, "Taman Hiburan Malam & Bianglala", "Hiburan", 80000},
        {220, "Wahana Outbound & Flying Fox", "Hiburan", 160000}
    };
// Membuat Hash Table Paket Wisata
HashTablePaket hashPaket;
for (int i = 0; i < daftarPaket.size(); i++) {
    hashPaket.insert(daftarPaket[i]);
    }

//Inisialisasi Keranjang dan Riwayat
vector<PaketWisata> keranjang;
HashTableBooking riwayat;
int nomorBooking = 1001;

// Inisialisasi Graf Titik Wisata
GrafWisata grafWisata;

// Menu Utama
    int pilihan;
    do {
        cout << "\n=== NUSANTARA TOUR & TRAVEL ===\n";
        cout << "1. Tampilkan Semua Paket Wisata\n";
        cout << "2. Urutkan Berdasarkan Harga\n";
        cout << "3. Urutkan Berdasarkan Kategori & Harga\n";
        cout << "4. Cari Berdasarkan Nama Destinasi\n";
        cout << "5. Cari Berdasarkan Rentang Harga\n";
        cout << "6. Cari Paket Berdasarkan ID\n";
        cout << "7. Tambah Paket ke Keranjang\n";
        cout << "8. Hapus Paket dari Keranjang\n";
        cout << "9. Lihat Keranjang Booking\n";
        cout << "10. Checkout / Konfirmasi Booking\n";
        cout << "11. Cari Riwayat Booking\n";
        cout << "12. Simulasi Urutan Kunjungan Wisata (BFS & DFS)\n";
        cout << "13. Rute Terpendek & Ongkos Perjalanan (Dijkstra)\n";
        cout << "14. Jalur Shuttle Bus Minimum (MST)\n";
        cout << "0. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;

        if (pilihan == 1) {
            tampilkanPaket(daftarPaket);
        } 
        else if (pilihan == 2) {
            int urutan;
            cout << "1. Termurah ke Termahal\n";
            cout << "2. Termahal ke Termurah\n";
            cout << "Pilih urutan: ";
            cin >> urutan;

            vector<PaketWisata> temp = daftarPaket;
            sortHarga(temp, urutan == 1);
            tampilkanPaket(temp);
        } 
        else if (pilihan == 3) {
            int urutan;
            cout << "1. Termurah ke Termahal\n";
            cout << "2. Termahal ke Termurah\n";
            cout << "Pilih urutan harga tiap kategori: ";
            cin >> urutan;

            vector<PaketWisata> temp = daftarPaket;
            sortKategoriDanHarga(temp, urutan == 1);
            tampilkanPaket(temp);
        } 
        else if (pilihan == 4) {
            string keyword;
            cout << "Masukkan nama destinasi yang dicari: ";
            cin.ignore();
            getline(cin, keyword);

            vector<PaketWisata> hasil = cariNamaDestinasi(daftarPaket, keyword);
            tampilkanPaket(hasil);
        } 
        else if (pilihan == 5) {
            int minHarga, maxHarga;
            cout << "Masukkan harga minimum: ";
            cin >> minHarga;
            cout << "Masukkan harga maksimum: ";
            cin >> maxHarga;

            vector<PaketWisata> hasil = cariRentangHarga(daftarPaket, minHarga, maxHarga);
            tampilkanPaket(hasil);
        }
        else if (pilihan == 6) {
            cariPaketID(hashPaket);
        }

        else if (pilihan == 7) {
            tambahKeranjang(hashPaket, keranjang);
        }

        else if (pilihan == 8) {
            hapusKeranjang(keranjang);
        }

        else if (pilihan == 9) {
            tampilkanKeranjang(keranjang);
        }

        else if (pilihan == 10) {
            checkout(keranjang, riwayat, nomorBooking);
        }

        else if (pilihan == 11) {
            cariRiwayat(riwayat);
        }
        else if (pilihan == 12) {
            simulasiTraversal(grafWisata);
        }
        else if (pilihan == 13) {
            simulasiRuteTerpendek(grafWisata);
        }
        else if (pilihan == 14) {
            simulasiMST(grafWisata);
        }
        else if (pilihan == 0) {
            cout << "Program selesai.\n";
        } 
        else {
            cout << "Pilihan tidak valid.\n";
        }

    } while (pilihan != 0);

    return 0;
}