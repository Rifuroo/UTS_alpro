#ifndef SEMINAR_MANAGER_HPP
#define SEMINAR_MANAGER_HPP

#include <array>
#include <cctype>
#include <cstddef>
#include <stdexcept>
#include <string>

namespace seminar_uas {

enum class KategoriPeserta {
    Mahasiswa,
    Dosen,
    Umum
};

struct RincianTagihan {
    double tarifDasar = 0.0;
    double diskonEarlyBird = 0.0;
    double diskonKelompok = 0.0;
    double biayaTambahan = 0.0;
    double totalDiskon = 0.0;
    double totalTagihan = 0.0;
};

class DataPeserta {
public:
    DataPeserta() = default;

    DataPeserta(const std::string& kode, const std::string& nama,
                KategoriPeserta kategori, bool earlyBird, int jumlahAnggota,
                bool pesanSertifikat, bool pesanMakan)
        : kode_(kode),
          nama_(nama),
          kategori_(kategori),
          earlyBird_(earlyBird),
          jumlahAnggota_(jumlahAnggota),
          pesanSertifikat_(pesanSertifikat),
          pesanMakan_(pesanMakan) {}

    const std::string& kode() const { return kode_; }
    const std::string& nama() const { return nama_; }
    KategoriPeserta kategori() const { return kategori_; }
    bool earlyBird() const { return earlyBird_; }
    int jumlahAnggota() const { return jumlahAnggota_; }
    bool pesanSertifikat() const { return pesanSertifikat_; }
    bool pesanMakan() const { return pesanMakan_; }
    bool sudahMembayar() const { return sudahMembayar_; }
    const RincianTagihan& tagihan() const { return tagihan_; }

    void ubahPilihanTambahan(bool pesanSertifikat, bool pesanMakan) {
        pesanSertifikat_ = pesanSertifikat;
        pesanMakan_ = pesanMakan;
    }

    void setStatusPembayaran(bool sudahMembayar) {
        sudahMembayar_ = sudahMembayar;
    }

    void setTagihan(const RincianTagihan& tagihan) {
        tagihan_ = tagihan;
    }

private:
    std::string kode_;
    std::string nama_;
    KategoriPeserta kategori_ = KategoriPeserta::Mahasiswa;
    bool earlyBird_ = false;
    int jumlahAnggota_ = 1;
    bool pesanSertifikat_ = false;
    bool pesanMakan_ = false;
    bool sudahMembayar_ = false;
    RincianTagihan tagihan_;
};

class SeminarManager {
public:
    static constexpr std::size_t KAPASITAS = 50;

    void tambahData(const DataPeserta& peserta) {
        validasi(peserta);
        for (std::size_t i = 0; i < jumlahData_; ++i) {
            if (daftarPeserta_[i].kode() == peserta.kode()) {
                throw std::invalid_argument("Kode peserta sudah digunakan.");
            }
        }
        if (jumlahData_ == daftarPeserta_.size()) {
            throw std::length_error("Kapasitas data peserta sudah penuh.");
        }

        daftarPeserta_[jumlahData_] = peserta;
        ++jumlahData_;
    }

    std::size_t jumlahData() const { return jumlahData_; }

    const DataPeserta& dataKe(std::size_t indeks) const {
        if (indeks >= jumlahData_) {
            throw std::out_of_range("Indeks peserta berada di luar data yang tersedia.");
        }
        return daftarPeserta_[indeks];
    }

private:
    static bool kosongAtauSpasi(const std::string& teks) {
        for (unsigned char karakter : teks) {
            if (!std::isspace(karakter)) {
                return false;
            }
        }
        return true;
    }

    static bool kategoriValid(KategoriPeserta kategori) {
        return kategori == KategoriPeserta::Mahasiswa ||
               kategori == KategoriPeserta::Dosen ||
               kategori == KategoriPeserta::Umum;
    }

    static void validasi(const DataPeserta& peserta) {
        if (kosongAtauSpasi(peserta.kode())) {
            throw std::invalid_argument("Kode registrasi tidak boleh kosong.");
        }
        if (kosongAtauSpasi(peserta.nama())) {
            throw std::invalid_argument("Nama peserta tidak boleh kosong.");
        }
        if (peserta.jumlahAnggota() <= 0) {
            throw std::invalid_argument("Jumlah anggota harus lebih dari nol.");
        }
        if (!kategoriValid(peserta.kategori())) {
            throw std::invalid_argument("Kategori peserta tidak valid.");
        }
    }

    std::array<DataPeserta, KAPASITAS> daftarPeserta_{};
    std::size_t jumlahData_ = 0;
};

}  // namespace seminar_uas

#endif
