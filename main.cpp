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
        else if (pilihan == 0) {
            cout << "Program selesai.\n";
        } 
        else {
            cout << "Pilihan tidak valid.\n";
        }

    } while (pilihan != 0);

    return 0;
}
