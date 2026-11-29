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

    int pilihan;
    do {
        cout << "\n=== NUSANTARA TOUR & TRAVEL ===\n";
        cout << "1. Tampilkan Semua Paket Wisata\n";
        cout << "2. Urutkan Berdasarkan Harga\n";
        cout << "3. Urutkan Berdasarkan Kategori & Harga\n";
        cout << "4. Cari Berdasarkan Nama Destinasi\n";
        cout << "5. Cari Berdasarkan Rentang Harga\n";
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
        else if (pilihan == 0) {
            cout << "Program selesai.\n";
        } 
        else {
            cout << "Pilihan tidak valid.\n";
        }

    } while (pilihan != 0);

    return 0;
}
