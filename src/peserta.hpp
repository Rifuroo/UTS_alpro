#ifndef PESERTA_HPP
#define PESERTA_HPP

#include <cctype>
#include <cmath>
#include <memory>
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

class Peserta {
public:
    static constexpr double DISKON_EARLY_BIRD = 0.20;
    static constexpr double DISKON_KELOMPOK = 0.10;
    static constexpr int MIN_ANGGOTA_KELOMPOK = 5;
    static constexpr double BIAYA_SERTIFIKAT = 20000.0;
    static constexpr double BIAYA_MAKAN = 35000.0;

    Peserta(const std::string& kode, const std::string& nama,
            bool earlyBird, int jumlahAnggota,
            bool pesanSertifikat, bool pesanMakan)
        : kode_(kode),
          nama_(nama),
          earlyBird_(earlyBird),
          jumlahAnggota_(jumlahAnggota),
          pesanSertifikat_(pesanSertifikat),
          pesanMakan_(pesanMakan) {
        validasiData(kode_, nama_, jumlahAnggota_);
    }

    virtual ~Peserta() = default;

    const std::string& kode() const { return kode_; }
    const std::string& nama() const { return nama_; }
    bool earlyBird() const { return earlyBird_; }
    int jumlahAnggota() const { return jumlahAnggota_; }
    bool pesanSertifikat() const { return pesanSertifikat_; }
    bool pesanMakan() const { return pesanMakan_; }
    bool sudahMembayar() const { return sudahMembayar_; }
    const RincianTagihan& tagihan() const { return tagihan_; }

    virtual KategoriPeserta kategori() const = 0;
    virtual double tarifDasar() const = 0;
    virtual std::string jenisPeserta() const = 0;
    virtual std::string infoKhusus() const = 0;
    virtual std::unique_ptr<Peserta> clone() const = 0;

    virtual void validasi() const {
        validasiData(kode_, nama_, jumlahAnggota_);
    }

    RincianTagihan hitungTagihan() {
        RincianTagihan hasil;
        hasil.tarifDasar = tarifDasar();

        hasil.diskonEarlyBird =
            earlyBird_ ? hasil.tarifDasar * DISKON_EARLY_BIRD : 0.0;
        const double tarifSetelahEarlyBird =
            hasil.tarifDasar - hasil.diskonEarlyBird;

        hasil.diskonKelompok =
            (jumlahAnggota_ >= MIN_ANGGOTA_KELOMPOK)
                ? tarifSetelahEarlyBird * DISKON_KELOMPOK
                : 0.0;

        hasil.biayaTambahan =
            (pesanSertifikat_ ? BIAYA_SERTIFIKAT : 0.0) +
            (pesanMakan_ ? BIAYA_MAKAN : 0.0);

        hasil.totalDiskon = hasil.diskonEarlyBird + hasil.diskonKelompok;
        hasil.totalTagihan =
            tarifSetelahEarlyBird - hasil.diskonKelompok + hasil.biayaTambahan;

        tagihan_ = hasil;
        return tagihan_;
    }

    void ubahPilihanTambahan(bool pesanSertifikat, bool pesanMakan) {
        pesanSertifikat_ = pesanSertifikat;
        pesanMakan_ = pesanMakan;
        hitungTagihan();
    }

    void setStatusPembayaran(bool sudahMembayar) {
        hitungTagihan();
        sudahMembayar_ = sudahMembayar;
    }

    void tampilkanInfo(std::ostream& keluaran) const {
        keluaran << "Kode registrasi : " << kode_
                 << "\nNama            : " << nama_
                 << "\nKategori        : " << jenisPeserta()
                 << "\nKeterangan      : " << infoKhusus()
                 << "\nEarly bird      : " << (earlyBird_ ? "Ya" : "Tidak")
                 << "\nJumlah anggota  : " << jumlahAnggota_
                 << "\nSertifikat      : " << (pesanSertifikat_ ? "Ya" : "Tidak")
                 << "\nPaket makan     : " << (pesanMakan_ ? "Ya" : "Tidak")
                 << "\nStatus bayar    : " << (sudahMembayar_ ? "Lunas" : "Belum lunas")
                 << "\nTotal diskon    : " << formatRupiah(tagihan_.totalDiskon)
                 << "\nTotal tagihan   : " << formatRupiah(tagihan_.totalTagihan)
                 << '\n';
    }

    static bool kosongAtauSpasi(const std::string& teks) {
        for (unsigned char karakter : teks) {
            if (!std::isspace(karakter)) {
                return false;
            }
        }
        return true;
    }

    static void validasiData(const std::string& kode, const std::string& nama,
                             int jumlahAnggota) {
        if (kosongAtauSpasi(kode)) {
            throw std::invalid_argument("Kode registrasi tidak boleh kosong.");
        }
        if (kosongAtauSpasi(nama)) {
            throw std::invalid_argument("Nama peserta tidak boleh kosong.");
        }
        if (jumlahAnggota <= 0) {
            throw std::invalid_argument("Jumlah anggota harus lebih dari nol.");
        }
    }

protected:
    Peserta(const Peserta&) = default;
    Peserta& operator=(const Peserta&) = default;

private:
    std::string kode_;
    std::string nama_;
    bool earlyBird_ = false;
    int jumlahAnggota_ = 1;
    bool pesanSertifikat_ = false;
    bool pesanMakan_ = false;
    bool sudahMembayar_ = false;
    RincianTagihan tagihan_;
};

class PesertaMahasiswa : public Peserta {
public:
    static constexpr double TARIF_DASAR = 75000.0;

    PesertaMahasiswa(const std::string& kode, const std::string& nama,
                     bool earlyBird, int jumlahAnggota,
                     bool pesanSertifikat, bool pesanMakan,
                     const std::string& asalKampus = "Universitas Ma Chung")
        : Peserta(kode, nama, earlyBird, jumlahAnggota, pesanSertifikat, pesanMakan),
          asalKampus_(asalKampus) {
        hitungTagihan();
    }

    const std::string& asalKampus() const { return asalKampus_; }
    void setAsalKampus(const std::string& asalKampus) { asalKampus_ = asalKampus; }

    KategoriPeserta kategori() const override { return KategoriPeserta::Mahasiswa; }
    double tarifDasar() const override { return TARIF_DASAR; }
    std::string jenisPeserta() const override { return "Mahasiswa"; }

    std::string infoKhusus() const override {
        return "Tarif mahasiswa (" + formatRupiah(TARIF_DASAR) + ") - " + asalKampus_;
    }

    std::unique_ptr<Peserta> clone() const override {
        return std::make_unique<PesertaMahasiswa>(*this);
    }

private:
    std::string asalKampus_;
};

class PesertaDosen : public Peserta {
public:
    static constexpr double TARIF_DASAR = 125000.0;

    PesertaDosen(const std::string& kode, const std::string& nama,
                 bool earlyBird, int jumlahAnggota,
                 bool pesanSertifikat, bool pesanMakan,
                 const std::string& institusi = "Perguruan Tinggi")
        : Peserta(kode, nama, earlyBird, jumlahAnggota, pesanSertifikat, pesanMakan),
          institusi_(institusi) {
        hitungTagihan();
    }

    const std::string& institusi() const { return institusi_; }
    void setInstitusi(const std::string& institusi) { institusi_ = institusi; }

    KategoriPeserta kategori() const override { return KategoriPeserta::Dosen; }
    double tarifDasar() const override { return TARIF_DASAR; }
    std::string jenisPeserta() const override { return "Dosen"; }

    std::string infoKhusus() const override {
        return "Tarif dosen (" + formatRupiah(TARIF_DASAR) + ") - " + institusi_;
    }

    std::unique_ptr<Peserta> clone() const override {
        return std::make_unique<PesertaDosen>(*this);
    }

private:
    std::string institusi_;
};

class PesertaUmum : public Peserta {
public:
    static constexpr double TARIF_DASAR = 175000.0;

    PesertaUmum(const std::string& kode, const std::string& nama,
                bool earlyBird, int jumlahAnggota,
                bool pesanSertifikat, bool pesanMakan,
                const std::string& profesi = "Profesional / Umum")
        : Peserta(kode, nama, earlyBird, jumlahAnggota, pesanSertifikat, pesanMakan),
          profesi_(profesi) {
        hitungTagihan();
    }

    const std::string& profesi() const { return profesi_; }
    void setProfesi(const std::string& profesi) { profesi_ = profesi; }

    KategoriPeserta kategori() const override { return KategoriPeserta::Umum; }
    double tarifDasar() const override { return TARIF_DASAR; }
    std::string jenisPeserta() const override { return "Umum"; }

    std::string infoKhusus() const override {
        return "Tarif umum (" + formatRupiah(TARIF_DASAR) + ") - " + profesi_;
    }

    std::unique_ptr<Peserta> clone() const override {
        return std::make_unique<PesertaUmum>(*this);
    }

private:
    std::string profesi_;
};

inline std::unique_ptr<Peserta> buatPeserta(
    const std::string& kode, const std::string& nama,
    KategoriPeserta kategori, bool earlyBird, int jumlahAnggota,
    bool pesanSertifikat, bool pesanMakan) {
    switch (kategori) {
        case KategoriPeserta::Mahasiswa:
            return std::make_unique<PesertaMahasiswa>(
                kode, nama, earlyBird, jumlahAnggota, pesanSertifikat, pesanMakan);
        case KategoriPeserta::Dosen:
            return std::make_unique<PesertaDosen>(
                kode, nama, earlyBird, jumlahAnggota, pesanSertifikat, pesanMakan);
        case KategoriPeserta::Umum:
            return std::make_unique<PesertaUmum>(
                kode, nama, earlyBird, jumlahAnggota, pesanSertifikat, pesanMakan);
    }
    throw std::invalid_argument("Kategori peserta tidak valid.");
}

}  // namespace seminar_uas

#endif
