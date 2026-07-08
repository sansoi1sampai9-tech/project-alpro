#include <iostream>
#include <string>

using namespace std;

const int MAX_PAKET = 100;

class Paket {
private:
    string noResi;
    string namaBarang;
    string tujuan;
    string jenisLayanan;
    long long harga;
    string riwayatTransit[20];
    int jumlahTransit;
    bool paketAktif;

public:
    Paket() {
        paketAktif = false;
        jumlahTransit = 0;
        noResi = "";
        harga = 0;
    }

    void inputData(string resi, string nama, string kota, int tipe, float berat, int jarak) {
        noResi = resi;
        namaBarang = nama;
        tujuan = kota;
        if (tipe == 1) {
            jenisLayanan = "Biasa";
            harga = (berat * 7000) + (jarak * 2000);
        } else {
            jenisLayanan = "Cargo";
            harga = 50000 + (berat * 3000) + (jarak * 2000);
        }
        jumlahTransit = 0;
        riwayatTransit[jumlahTransit++] = "Paket diserahkan ke Drop Point asal";
        paketAktif = true;
        cout << "\n>> Estimasi Biaya: Rp " << harga << endl;
    }

    void updateLokasi(string lokasi) {
        if (lokasi == tujuan) {
            riwayatTransit[jumlahTransit++] = "Paket sampai di DC " + lokasi + " (Kota Tujuan)";
        } else {
            riwayatTransit[jumlahTransit++] = "Transit di Gudang [" + lokasi + "]";
        }
        cout << ">> Lokasi paket berhasil diperbarui!" << endl;
    }

    void konfirmasiTiba() {
        riwayatTransit[jumlahTransit++] = "Paket telah diterima oleh penerima";
        paketAktif = false;
        cout << ">> Paket telah selesai diantar (Diterima)!" << endl;
    }

    string getResi() { return noResi; }
    bool isAktif() { return paketAktif; }
    
    void tampilkanStatus() {
        cout << "\n--- STATUS PAKET " << noResi << " ---" << endl;
        cout << "Barang  : " << namaBarang << " (" << jenisLayanan << ")" << endl;
        cout << "Tujuan  : " << tujuan << endl;
        cout << "Status  : " << (paketAktif ? "DALAM PENGIRIMAN" : "SUDAH DITERIMA") << endl;
        cout << "Riwayat Perjalanan:" << endl;
        for (int i = 0; i < jumlahTransit; i++) {
            cout << " [" << i + 1 << "] " << riwayatTransit[i] << endl;
        }
    }
};

// FUNGSI REKURSIF UNTUK MENAMPILKAN PAKET AKTIF
void tampilkanAktifRekursif(Paket daftar[], int index, int total, int role, string user) {
    if (index == total) return;
    
    bool tampil = false;
    if (role == 2) tampil = true; // Admin lihat semua
    else if (role == 1) tampil = true; // Pengguna (Nanti dicek berdasarkan pencarian/resi inputan)
    else if (role == 3) tampil = true; // Kurir lihat semua

    if (tampil && daftar[index].isAktif()) {
        cout << " - Resi: " << daftar[index].getResi() << " [AKTIF]" << endl;
    }
    tampilkanAktifRekursif(daftar, index + 1, total, role, user);
}

void kembaliKeMenu() {
    cout << "\nTekan Enter untuk melanjutkan...";
    cin.ignore(); cin.get();
}

int main() {
    Paket daftarPaket[MAX_PAKET];
    int totalPaket = 0;
    string user, pass, cariResi;

    while (true) {
        int role = 0;
        bool login = false;

        while (!login) {
            cout << "\n=== LOGIN SISTEM (admin/123, kurir/456, pengguna/789) ===" << endl;
            cout << "Username (1 untuk keluar): "; cin >> user;
            if (user == "1") return 0;
            cout << "Password: "; cin >> pass;

            if (user == "admin" && pass == "123") { role = 2; login = true; }
            else if (user == "kurir" && pass == "456") { role = 3; login = true; }
            else if (user == "pengguna" && pass == "789") { role = 1; login = true; }
            else {
                cout << ">> Login Gagal! Username atau Password salah." << endl;
            }
        }

        int pilihan;
        do {
            cout << "\n--- MENU (" << user << ") ---" << endl;
            if (role == 1) cout << "1. Input Paket\n2. Lacak Paket\n3. Lihat Semua Paket Aktif\n4. Logout" << endl;
            else if (role == 2) cout << "1. Update Lokasi\n2. Lihat Semua Aktif\n3. Logout" << endl;
            else if (role == 3) cout << "1. Konfirmasi Tiba\n2. Lihat Semua Aktif\n3. Logout" << endl;
            
            cout << "Pilih: "; cin >> pilihan;

            // ================= MENU PENGGUNA =================
            if (role == 1) {
                if (pilihan == 1) {
                    if (totalPaket < MAX_PAKET) {
                        string r, n, k; int t, j; float b;
                        cout << "Resi: "; cin >> r; 
                        cout << "Barang: "; cin.ignore(); getline(cin, n);
                        cout << "Tujuan: "; getline(cin, k); 
                        cout << "Berat (kg)  : "; cin >> b;
                        cout << "Jarak (km): "; cin >>j;
                        cout << "Tipe Layanan (1. Biasa / 2. Cargo): "; cin >> t;
                        daftarPaket[totalPaket++].inputData(r, n, k, t, b, j);
                    } else {
                        cout << ">> Penyimpanan paket penuh!" << endl;
                    }
                    kembaliKeMenu();
                } 
                else if (pilihan == 2) {
                    cout << "Masukkan Nomor Resi: "; cin >> cariResi;
                    bool ketemu = false;
                    for (int i = 0; i < totalPaket; i++) {
                        if (daftarPaket[i].getResi() == cariResi) {
                            daftarPaket[i].tampilkanStatus();
                            ketemu = true;
                            break;
                        }
                    }
                    if (!ketemu) cout << ">> Resi tidak ditemukan!" << endl;
                    kembaliKeMenu();
                } 
                else if (pilihan == 3) {
                    cout << "\n--- DAFTAR PAKET AKTIF ---" << endl;
                    tampilkanAktifRekursif(daftarPaket, 0, totalPaket, role, user);
                    kembaliKeMenu();
                }
            } 
            // ================= MENU ADMIN =================
            else if (role == 2) {
                if (pilihan == 1) {
                    cout << "Masukkan Nomor Resi: "; cin >> cariResi;
                    bool ketemu = false;
                    for (int i = 0; i < totalPaket; i++) {
                        if (daftarPaket[i].getResi() == cariResi && daftarPaket[i].isAktif()) {
                            string lok;
                            cout << "Masukkan Lokasi Transit Baru: "; cin.ignore(); getline(cin, lok);
                            daftarPaket[i].updateLokasi(lok);
                            ketemu = true;
                            break;
                        }
                    }
                    if (!ketemu) cout << ">> Resi tidak ditemukan atau paket sudah tidak aktif!" << endl;
                    kembaliKeMenu();
                } 
                else if (pilihan == 2) {
                    cout << "\n--- DAFTAR PAKET AKTIF (ADMIN) ---" << endl;
                    tampilkanAktifRekursif(daftarPaket, 0, totalPaket, role, user);
                    kembaliKeMenu();
                }
            } 
            // ================= MENU KURIR =================
            else if (role == 3) {
                if (pilihan == 1) {
                    cout << "Masukkan Nomor Resi: "; cin >> cariResi;
                    bool ketemu = false;
                    for (int i = 0; i < totalPaket; i++) {
                        if (daftarPaket[i].getResi() == cariResi && daftarPaket[i].isAktif()) {
                            daftarPaket[i].konfirmasiTiba();
                            ketemu = true;
                            break;
                        }
                    }
                    if (!ketemu) cout << ">> Resi tidak ditemukan atau paket sudah tidak aktif!" << endl;
                    kembaliKeMenu();
                } 
                else if (pilihan == 2) {
                    cout << "\n--- DAFTAR PAKET AKTIF (KURIR) ---" << endl;
                    tampilkanAktifRekursif(daftarPaket, 0, totalPaket, role, user);
                    kembaliKeMenu();
                }
            }

        } while (pilihan != 3 && (role == 2 || role == 3) || (role == 1 && pilihan != 4));
        	
        cout << "\n>> Logout berhasil. Kembali ke halaman Login..." << endl;
    }

    return 0;
}
