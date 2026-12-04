#ifndef SEMINAR_MANAGER_HPP
#define SEMINAR_MANAGER_HPP

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <ostream>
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

inline std::string namaKategori(KategoriPeserta kategori) {
    switch (kategori) {
        case KategoriPeserta::Mahasiswa:
            return "Mahasiswa";
        case KategoriPeserta::Dosen:
            return "Dosen";
        case KategoriPeserta::Umum:
            return "Umum";
    }
    throw std::invalid_argument("Kategori peserta tidak valid.");
}

inline std::string formatRupiah(double nilai) {
    std::string hasil = std::to_string(static_cast<long long>(std::llround(nilai)));
    for (int posisi = static_cast<int>(hasil.size()) - 3; posisi > 0; posisi -= 3) {
        hasil.insert(static_cast<std::size_t>(posisi), ".");
    }
    return "Rp" + hasil;
}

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

        DataPeserta dataTersimpan = peserta;
        dataTersimpan.setTagihan(hitungTagihan(dataTersimpan));
        daftarPeserta_[jumlahData_] = dataTersimpan;
        ++jumlahData_;
    }

    std::size_t jumlahData() const { return jumlahData_; }

    const DataPeserta& dataKe(std::size_t indeks) const {
        if (indeks >= jumlahData_) {
            throw std::out_of_range("Indeks peserta berada di luar data yang tersedia.");
        }
        return daftarPeserta_[indeks];
    }

    const DataPeserta* cariData(const std::string& kode) const {
        for (std::size_t i = 0; i < jumlahData_; ++i) {
            if (daftarPeserta_[i].kode() == kode) {
                return &daftarPeserta_[i];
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
            const DataPeserta& peserta = daftarPeserta_[i];
            keluaran << i + 1 << ". " << peserta.kode() << " | " << peserta.nama()
                     << " | " << namaKategori(peserta.kategori()) << " | "
                     << formatRupiah(peserta.tagihan().totalTagihan) << " | "
                     << (peserta.sudahMembayar() ? "Lunas" : "Belum lunas") << '\n';
        }
    }

    bool ubahPilihanTambahan(const std::string& kode, bool pesanSertifikat,
                             bool pesanMakan) {
        DataPeserta* peserta = cariDataMutable(kode);
        if (peserta == nullptr) {
            return false;
        }

        peserta->ubahPilihanTambahan(pesanSertifikat, pesanMakan);
        peserta->setTagihan(hitungTagihan(*peserta));
        return true;
    }

    bool prosesPembayaran(const std::string& kode, bool sudahMembayar) {
        DataPeserta* peserta = cariDataMutable(kode);
        if (peserta == nullptr) {
            return false;
        }

        peserta->setTagihan(hitungTagihan(*peserta));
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
            const DataPeserta& peserta = daftarPeserta_[i];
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
            if (peserta.jumlahAnggota() >= 5) ++hasil.jumlahKelompok;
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

    static RincianTagihan hitungTagihan(const DataPeserta& peserta) {
        constexpr double DISKON_EARLY_BIRD = 0.20;
        constexpr double DISKON_KELOMPOK = 0.10;
        constexpr double BIAYA_SERTIFIKAT = 20000.0;
        constexpr double BIAYA_MAKAN = 35000.0;

        RincianTagihan hasil;
        switch (peserta.kategori()) {
            case KategoriPeserta::Mahasiswa:
                hasil.tarifDasar = 75000.0;
                break;
            case KategoriPeserta::Dosen:
                hasil.tarifDasar = 125000.0;
                break;
            case KategoriPeserta::Umum:
                hasil.tarifDasar = 175000.0;
                break;
        }

        hasil.diskonEarlyBird =
            peserta.earlyBird() ? hasil.tarifDasar * DISKON_EARLY_BIRD : 0.0;
        const double tarifSetelahEarlyBird =
            hasil.tarifDasar - hasil.diskonEarlyBird;
        hasil.diskonKelompok =
            peserta.jumlahAnggota() >= 5
                ? tarifSetelahEarlyBird * DISKON_KELOMPOK
                : 0.0;
        hasil.biayaTambahan =
            (peserta.pesanSertifikat() ? BIAYA_SERTIFIKAT : 0.0) +
            (peserta.pesanMakan() ? BIAYA_MAKAN : 0.0);
        hasil.totalDiskon = hasil.diskonEarlyBird + hasil.diskonKelompok;
        hasil.totalTagihan =
            tarifSetelahEarlyBird - hasil.diskonKelompok + hasil.biayaTambahan;
        return hasil;
    }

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

    DataPeserta* cariDataMutable(const std::string& kode) {
        for (std::size_t i = 0; i < jumlahData_; ++i) {
            if (daftarPeserta_[i].kode() == kode) {
                return &daftarPeserta_[i];
            }
        }
        return nullptr;
    }

    std::array<DataPeserta, KAPASITAS> daftarPeserta_{};
    std::size_t jumlahData_ = 0;
};

}  // namespace seminar_uas

#endif
