#ifndef SEMINAR_MANAGER_HPP
#define SEMINAR_MANAGER_HPP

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

}  // namespace seminar_uas

#endif
