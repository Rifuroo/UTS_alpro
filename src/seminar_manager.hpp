#ifndef SEMINAR_MANAGER_HPP
#define SEMINAR_MANAGER_HPP

#include "peserta.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <memory>
#include <ostream>
#include <stdexcept>
#include <string>

namespace seminar_uas {

struct Rekapitulasi {
    std::size_t jumlahPeserta = 0;
    std::size_t jumlahMahasiswa = 0;
    std::size_t jumlahDosen = 0;
    std::size_t jumlahUmum = 0;
    std::size_t jumlahEarlyBird = 0;
    std::size_t jumlahKelompok = 0;
    std::size_t jumlahSertifikat = 0;
    std::size_t jumlahMakan = 0;
    double totalDiskon = 0.0;
    double totalPendapatan = 0.0;
    std::string kategoriTerbanyak = "Belum ada peserta";
};

class SeminarManager {
public:
    static constexpr std::size_t KAPASITAS = 50;

    void tambahData(std::unique_ptr<Peserta> peserta) {
        if (peserta == nullptr) {
            throw std::invalid_argument("Objek peserta tidak boleh kosong.");
        }
        peserta->validasi();

        for (std::size_t i = 0; i < jumlahData_; ++i) {
            if (daftarPeserta_[i]->kode() == peserta->kode()) {
                throw std::invalid_argument("Kode peserta sudah digunakan.");
            }
        }
        if (jumlahData_ == daftarPeserta_.size()) {
            throw std::length_error("Kapasitas data peserta sudah penuh.");
        }

        peserta->hitungTagihan();
        daftarPeserta_[jumlahData_] = std::move(peserta);
        ++jumlahData_;
    }

    void tambahData(const Peserta& peserta) {
        tambahData(peserta.clone());
    }

    std::size_t jumlahData() const { return jumlahData_; }

    const Peserta& dataKe(std::size_t indeks) const {
        if (indeks >= jumlahData_) {
            throw std::out_of_range("Indeks peserta berada di luar data yang tersedia.");
        }
        return *daftarPeserta_[indeks];
    }

    const Peserta* cariData(const std::string& kode) const {
        for (std::size_t i = 0; i < jumlahData_; ++i) {
            if (daftarPeserta_[i]->kode() == kode) {
                return daftarPeserta_[i].get();
            }
        }
        return nullptr;
    }

    void tampilkanSemua(std::ostream& keluaran) const {
        if (jumlahData_ == 0) {
            keluaran << "Belum ada data peserta.\n";
            return;
        }

        keluaran << "\nDAFTAR PESERTA SEMINAR\n";
        for (std::size_t i = 0; i < jumlahData_; ++i) {
            const Peserta& peserta = *daftarPeserta_[i];
            keluaran << i + 1 << ". " << peserta.kode() << " | " << peserta.nama()
                     << " | " << peserta.jenisPeserta() << " | "
                     << formatRupiah(peserta.tagihan().totalTagihan) << " | "
                     << (peserta.sudahMembayar() ? "Lunas" : "Belum lunas") << '\n';
        }
    }

    bool ubahPilihanTambahan(const std::string& kode, bool pesanSertifikat,
                             bool pesanMakan) {
        Peserta* peserta = cariDataMutable(kode);
        if (peserta == nullptr) {
            return false;
        }

        peserta->ubahPilihanTambahan(pesanSertifikat, pesanMakan);
        return true;
    }

    bool prosesPembayaran(const std::string& kode, bool sudahMembayar) {
        Peserta* peserta = cariDataMutable(kode);
        if (peserta == nullptr) {
            return false;
        }

        peserta->setStatusPembayaran(sudahMembayar);
        return true;
    }

    Rekapitulasi hitungRekapitulasi() const {
        Rekapitulasi hasil;
        hasil.jumlahPeserta = jumlahData_;
        if (jumlahData_ == 0) {
            return hasil;
        }

        for (std::size_t i = 0; i < jumlahData_; ++i) {
            const Peserta& peserta = *daftarPeserta_[i];
            switch (peserta.kategori()) {
                case KategoriPeserta::Mahasiswa:
                    ++hasil.jumlahMahasiswa;
                    break;
                case KategoriPeserta::Dosen:
                    ++hasil.jumlahDosen;
                    break;
                case KategoriPeserta::Umum:
                    ++hasil.jumlahUmum;
                    break;
            }
            if (peserta.earlyBird()) ++hasil.jumlahEarlyBird;
            if (peserta.jumlahAnggota() >= Peserta::MIN_ANGGOTA_KELOMPOK) ++hasil.jumlahKelompok;
            if (peserta.pesanSertifikat()) ++hasil.jumlahSertifikat;
            if (peserta.pesanMakan()) ++hasil.jumlahMakan;
            hasil.totalDiskon += peserta.tagihan().totalDiskon;
            hasil.totalPendapatan += peserta.tagihan().totalTagihan;
        }

        hasil.kategoriTerbanyak = evaluasiKategoriTerbanyak(
            hasil.jumlahMahasiswa, hasil.jumlahDosen, hasil.jumlahUmum);
        return hasil;
    }

    void tampilkanRekapitulasi(std::ostream& keluaran) const {
        const Rekapitulasi rekap = hitungRekapitulasi();
        if (rekap.jumlahPeserta == 0) {
            keluaran << "Belum ada peserta; rekapitulasi belum dapat dihitung.\n";
            return;
        }

        keluaran << "\nREKAPITULASI SEMINAR\n"
                 << "Total peserta             : " << rekap.jumlahPeserta << '\n'
                 << "  Mahasiswa               : " << rekap.jumlahMahasiswa << '\n'
                 << "  Dosen                   : " << rekap.jumlahDosen << '\n'
                 << "  Umum                    : " << rekap.jumlahUmum << '\n'
                 << "Peserta early bird        : " << rekap.jumlahEarlyBird << '\n'
                 << "Rombongan (>=5 anggota)   : " << rekap.jumlahKelompok << '\n'
                 << "Pemesan sertifikat        : " << rekap.jumlahSertifikat << '\n'
                 << "Pemesan paket makan       : " << rekap.jumlahMakan << '\n'
                 << "Total diskon              : " << formatRupiah(rekap.totalDiskon) << '\n'
                 << "Total pendapatan          : " << formatRupiah(rekap.totalPendapatan) << '\n'
                 << "Kategori peserta terbanyak: " << rekap.kategoriTerbanyak << '\n';
    }

private:
    static std::string evaluasiKategoriTerbanyak(std::size_t mahasiswa,
                                                std::size_t dosen,
                                                std::size_t umum) {
        const std::size_t terbanyak =
            std::max(mahasiswa, std::max(dosen, umum));
        std::string hasil;
        if (mahasiswa == terbanyak) hasil = "Mahasiswa";
        if (dosen == terbanyak) {
            hasil += hasil.empty() ? "Dosen" : " & Dosen";
        }
        if (umum == terbanyak) {
            hasil += hasil.empty() ? "Umum" : " & Umum";
        }
        return hasil + " (" + std::to_string(terbanyak) + " peserta)";
    }

    Peserta* cariDataMutable(const std::string& kode) {
        for (std::size_t i = 0; i < jumlahData_; ++i) {
            if (daftarPeserta_[i]->kode() == kode) {
                return daftarPeserta_[i].get();
            }
        }
        return nullptr;
    }

    std::array<std::unique_ptr<Peserta>, KAPASITAS> daftarPeserta_{};
    std::size_t jumlahData_ = 0;
};

}  // namespace seminar_uas

#endif
