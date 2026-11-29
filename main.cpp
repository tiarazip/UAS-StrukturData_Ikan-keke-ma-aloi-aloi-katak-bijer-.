#include <iostream>
#include "sorting_searching.h"
using namespace std;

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
        cout << "\n=== NUSANTARA TOUR & TRAVEL (SORTING & SEARCHING) ===\n";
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