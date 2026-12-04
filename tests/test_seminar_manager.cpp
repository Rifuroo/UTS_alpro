#include "../src/seminar_manager.hpp"

#include <cassert>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace seminar_uas;

namespace {

std::unique_ptr<Peserta> peserta(const std::string& kode, const std::string& nama,
                                 KategoriPeserta kategori, bool earlyBird,
                                 int jumlahAnggota, bool sertifikat,
                                 bool makan) {
    return buatPeserta(kode, nama, kategori, earlyBird, jumlahAnggota,
                       sertifikat, makan);
}

template <typename Exception, typename Action>
void harusMenolak(Action action) {
    bool ditolak = false;
    try {
        action();
    } catch (const Exception&) {
        ditolak = true;
    }
    assert(ditolak);
}

}  // namespace

int main() {
    SeminarManager manager;
    assert(manager.jumlahData() == 0);
    assert(manager.cariData("M-001") == nullptr);
    assert(manager.hitungRekapitulasi().kategoriTerbanyak == "Belum ada peserta");
    std::ostringstream daftarKosong;
    manager.tampilkanSemua(daftarKosong);
    assert(daftarKosong.str().find("Belum ada data") != std::string::npos);
    std::ostringstream rekapKosong;
    manager.tampilkanRekapitulasi(rekapKosong);
    assert(rekapKosong.str().find("Belum ada peserta") != std::string::npos);

    manager.tambahData(peserta("M-001", "Sinta", KategoriPeserta::Mahasiswa,
                               true, 6, true, true));
    manager.tambahData(peserta("D-001", "Budi", KategoriPeserta::Dosen,
                               false, 4, false, false));
    manager.tambahData(peserta("U-001", "Ayu", KategoriPeserta::Umum,
                               true, 5, false, true));

    assert(manager.jumlahData() == 3);
    assert(manager.cariData("M-001") != nullptr);
    assert(manager.dataKe(0).tagihan().totalTagihan == 109000.0);
    assert(manager.dataKe(1).tagihan().totalTagihan == 125000.0);
    assert(manager.dataKe(2).tagihan().totalTagihan == 161000.0);
    assert(manager.cariData("NOT-FOUND") == nullptr);

    assert(manager.ubahPilihanTambahan("D-001", true, true));
    assert(manager.dataKe(1).tagihan().totalTagihan == 180000.0);
    assert(!manager.ubahPilihanTambahan("NOT-FOUND", true, true));
    assert(manager.prosesPembayaran("D-001", true));
    assert(manager.dataKe(1).sudahMembayar());
    assert(!manager.prosesPembayaran("NOT-FOUND", true));

    const Rekapitulasi rekap = manager.hitungRekapitulasi();
    assert(rekap.jumlahPeserta == 3);
    assert(rekap.jumlahMahasiswa == 1);
    assert(rekap.jumlahDosen == 1);
    assert(rekap.jumlahUmum == 1);
    assert(rekap.jumlahEarlyBird == 2);
    assert(rekap.jumlahKelompok == 2);
    assert(rekap.jumlahSertifikat == 2);
    assert(rekap.jumlahMakan == 3);
    assert(rekap.totalDiskon == 70000.0);
    assert(rekap.totalPendapatan == 450000.0);
    assert(rekap.kategoriTerbanyak == "Mahasiswa & Dosen & Umum (1 peserta)");

    std::ostringstream daftar;
    manager.tampilkanSemua(daftar);
    assert(daftar.str().find("Sinta") != std::string::npos);
    std::ostringstream laporan;
    manager.tampilkanRekapitulasi(laporan);
    assert(laporan.str().find("Rp450.000") != std::string::npos);

    harusMenolak<std::invalid_argument>([&] {
        manager.tambahData(peserta("M-001", "Duplikat", KategoriPeserta::Umum,
                                   false, 1, false, false));
    });
    harusMenolak<std::invalid_argument>([&] {
        manager.tambahData(peserta("X-001", "   ", KategoriPeserta::Umum,
                                   false, 1, false, false));
    });
    harusMenolak<std::invalid_argument>([&] {
        manager.tambahData(peserta("X-002", "Nama", KategoriPeserta::Umum,
                                   false, 0, false, false));
    });
    harusMenolak<std::invalid_argument>([&] {
        manager.tambahData(peserta("X-004", "Nama", KategoriPeserta::Umum,
                                   false, -1, false, false));
    });
    harusMenolak<std::invalid_argument>([&] {
        manager.tambahData(peserta("X-003", "Nama",
                                   static_cast<KategoriPeserta>(99), false, 1,
                                   false, false));
    });

    SeminarManager penuh;
    for (std::size_t i = 0; i < SeminarManager::KAPASITAS; ++i) {
        penuh.tambahData(peserta("K-" + std::to_string(i), "Peserta",
                                 KategoriPeserta::Mahasiswa, false, 1, false,
                                 false));
    }
    assert(penuh.jumlahData() == SeminarManager::KAPASITAS);
    harusMenolak<std::length_error>([&] {
        penuh.tambahData(peserta("K-OVER", "Peserta", KategoriPeserta::Mahasiswa,
                                 false, 1, false, false));
    });

    std::cout << "Semua pengujian SeminarManager lulus.\n";
    return 0;
}
