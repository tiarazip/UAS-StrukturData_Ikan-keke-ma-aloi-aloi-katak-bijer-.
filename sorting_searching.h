#ifndef SORTING_SEARCHING_H
#define SORTING_SEARCHING_H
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

#endif