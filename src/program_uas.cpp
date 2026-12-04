#include "seminar_manager.hpp"

#include <cctype>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

using seminar_uas::DataPeserta;
using seminar_uas::KategoriPeserta;
using seminar_uas::SeminarManager;

class InputBerakhir : public std::runtime_error {
public:
    InputBerakhir() : std::runtime_error("Input berakhir.") {}
};

std::string rapikan(const std::string& teks) {
    const std::size_t awal = teks.find_first_not_of(" \t\r\n");
    if (awal == std::string::npos) {
        return "";
    }
    const std::size_t akhir = teks.find_last_not_of(" \t\r\n");
    return teks.substr(awal, akhir - awal + 1);
}

std::string bacaBaris(const std::string& prompt) {
    std::string teks;
    std::cout << prompt;
    if (!std::getline(std::cin, teks)) {
        throw InputBerakhir();
    }
    return rapikan(teks);
}

std::string bacaWajib(const std::string& prompt) {
    while (true) {
        const std::string teks = bacaBaris(prompt);
        if (!teks.empty()) {
            return teks;
        }
        std::cout << "[!] Data tidak boleh kosong.\n";
    }
}

int bacaPilihan(int minimum, int maksimum, const std::string& prompt) {
    while (true) {
        const std::string teks = bacaBaris(prompt);
        std::istringstream input(teks);
        int nilai;
        char sisa;
        if ((input >> nilai) && !(input >> sisa) &&
            nilai >= minimum && nilai <= maksimum) {
            return nilai;
        }
        std::cout << "[!] Masukkan angka " << minimum << " sampai " << maksimum
                  << ".\n";
    }
}

int bacaBilanganPositif(const std::string& prompt) {
    while (true) {
        const std::string teks = bacaBaris(prompt);
        std::istringstream input(teks);
        int nilai;
        char sisa;
        if ((input >> nilai) && !(input >> sisa) && nilai > 0) {
            return nilai;
        }
        std::cout << "[!] Masukkan bilangan bulat lebih dari nol.\n";
    }
}

bool bacaYaTidak(const std::string& prompt) {
    while (true) {
        const std::string teks = bacaBaris(prompt);
        if (teks.size() == 1) {
            const char jawaban =
                static_cast<char>(std::toupper(static_cast<unsigned char>(teks[0])));
            if (jawaban == 'Y') return true;
            if (jawaban == 'T') return false;
        }
        std::cout << "[!] Masukkan Y atau T.\n";
    }
}

KategoriPeserta bacaKategori() {
    std::cout << "Kategori: 1. Mahasiswa  2. Dosen  3. Umum\n";
    switch (bacaPilihan(1, 3, "Pilih kategori: ")) {
        case 1:
            return KategoriPeserta::Mahasiswa;
        case 2:
            return KategoriPeserta::Dosen;
        default:
            return KategoriPeserta::Umum;
    }
}

void cetakMenu() {
    std::cout << "\n========================================\n"
              << " SISTEM MANAJEMEN PENDAFTARAN SEMINAR\n"
              << "========================================\n"
              << "1. Tambahkan peserta\n"
              << "2. Tampilkan seluruh peserta\n"
              << "3. Cari peserta\n"
              << "4. Ubah pilihan sertifikat/makan\n"
              << "5. Proses pembayaran / hitung ulang\n"
              << "6. Tampilkan rekapitulasi\n"
              << "7. Informasi aplikasi\n"
              << "8. Keluar\n";
}

void cetakDetail(const DataPeserta& peserta) {
    std::cout << "\nKode registrasi : " << peserta.kode()
              << "\nNama            : " << peserta.nama()
              << "\nKategori        : " << seminar_uas::namaKategori(peserta.kategori())
              << "\nEarly bird      : " << (peserta.earlyBird() ? "Ya" : "Tidak")
              << "\nJumlah anggota  : " << peserta.jumlahAnggota()
              << "\nSertifikat      : " << (peserta.pesanSertifikat() ? "Ya" : "Tidak")
              << "\nPaket makan     : " << (peserta.pesanMakan() ? "Ya" : "Tidak")
              << "\nStatus bayar    : " << (peserta.sudahMembayar() ? "Lunas" : "Belum lunas")
              << "\nTotal diskon    : "
              << seminar_uas::formatRupiah(peserta.tagihan().totalDiskon)
              << "\nTotal tagihan   : "
              << seminar_uas::formatRupiah(peserta.tagihan().totalTagihan)
              << '\n';
}

void tambahPeserta(SeminarManager& manager) {
    const std::string kode = bacaWajib("Kode registrasi: ");
    const std::string nama = bacaWajib("Nama peserta   : ");
    const KategoriPeserta kategori = bacaKategori();
    const bool earlyBird = bacaYaTidak("Early bird? (Y/T): ");
    const int jumlahAnggota =
        bacaBilanganPositif("Jumlah anggota kelompok (>0): ");
    const bool pesanSertifikat = bacaYaTidak("Sertifikat cetak? (Y/T): ");
    const bool pesanMakan = bacaYaTidak("Paket makan? (Y/T): ");
    const DataPeserta peserta(kode, nama, kategori, earlyBird, jumlahAnggota,
                              pesanSertifikat, pesanMakan);

    try {
        manager.tambahData(peserta);
        std::cout << "[OK] Peserta berhasil ditambahkan.\n";
        cetakDetail(*manager.cariData(kode));
    } catch (const std::invalid_argument& kesalahan) {
        std::cout << "[!] Data ditolak: " << kesalahan.what() << '\n';
    } catch (const std::length_error& kesalahan) {
        std::cout << "[!] Data tidak dapat ditambahkan: " << kesalahan.what() << '\n';
    }
}

void cariPeserta(const SeminarManager& manager) {
    const std::string kode = bacaWajib("Masukkan kode registrasi: ");
    const DataPeserta* peserta = manager.cariData(kode);
    if (peserta == nullptr) {
        std::cout << "[i] Peserta dengan kode tersebut tidak ditemukan.\n";
        return;
    }
    cetakDetail(*peserta);
}

void ubahPilihanTambahan(SeminarManager& manager) {
    const std::string kode = bacaWajib("Masukkan kode registrasi: ");
    if (manager.cariData(kode) == nullptr) {
        std::cout << "[i] Peserta dengan kode tersebut tidak ditemukan.\n";
        return;
    }

    const bool sertifikat = bacaYaTidak("Pesan sertifikat cetak? (Y/T): ");
    const bool makan = bacaYaTidak("Pesan paket makan? (Y/T): ");
    manager.ubahPilihanTambahan(kode, sertifikat, makan);
    std::cout << "[OK] Pilihan berhasil diubah dan tagihan dihitung ulang.\n";
    cetakDetail(*manager.cariData(kode));
}

void prosesPembayaran(SeminarManager& manager) {
    const std::string kode = bacaWajib("Masukkan kode registrasi: ");
    if (manager.cariData(kode) == nullptr) {
        std::cout << "[i] Peserta dengan kode tersebut tidak ditemukan.\n";
        return;
    }

    const bool sudahMembayar = bacaYaTidak("Tandai sudah membayar? (Y/T): ");
    manager.prosesPembayaran(kode, sudahMembayar);
    std::cout << "[OK] Tagihan dihitung ulang dan status pembayaran diperbarui.\n";
    cetakDetail(*manager.cariData(kode));
}

void cetakInformasi() {
    std::cout << "\nAplikasi UAS Studi Kasus 07\n"
              << "Sistem Manajemen Pendaftaran Seminar Versi 2.0\n"
              << "Kapasitas data: " << SeminarManager::KAPASITAS << " peserta\n"
              << "Penyimpanan data berlaku selama aplikasi berjalan.\n";
}

}  // namespace

int main() {
    SeminarManager manager;

    try {
        while (true) {
            cetakMenu();
            const int pilihan = bacaPilihan(1, 8, "Pilih menu: ");
            switch (pilihan) {
                case 1:
                    tambahPeserta(manager);
                    break;
                case 2:
                    manager.tampilkanSemua(std::cout);
                    break;
                case 3:
                    cariPeserta(manager);
                    break;
                case 4:
                    ubahPilihanTambahan(manager);
                    break;
                case 5:
                    prosesPembayaran(manager);
                    break;
                case 6:
                    manager.tampilkanRekapitulasi(std::cout);
                    break;
                case 7:
                    cetakInformasi();
                    break;
                case 8:
                    std::cout << "Program selesai. Terima kasih.\n";
                    return 0;
            }
        }
    } catch (const InputBerakhir& kesalahan) {
        std::cout << '\n' << kesalahan.what() << " Program dihentikan.\n";
        return 0;
    }
}
