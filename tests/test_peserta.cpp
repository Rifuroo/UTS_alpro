#include "../src/peserta.hpp"

#include <cassert>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace seminar_uas;

namespace {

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

void ujiChildClassMahasiswa() {
    PesertaMahasiswa mhs("M-001", "Sinta", true, 6, true, true, "Universitas Ma Chung");
    const Peserta& base = mhs;

    assert(base.kategori() == KategoriPeserta::Mahasiswa);
    assert(base.tarifDasar() == 75000.0);
    assert(base.jenisPeserta() == "Mahasiswa");
    assert(mhs.asalKampus() == "Universitas Ma Chung");
    assert(base.infoKhusus().find("Rp75.000") != std::string::npos);
    assert(base.infoKhusus().find("Universitas Ma Chung") != std::string::npos);

    // Tarif 75.000 -> EB 20% = 15.000 (sisa 60.000) -> Kelompok 10% = 6.000 (sisa 54.000)
    // Tambahan sertifikat 20.000 + makan 35.000 = 55.000 -> Total 109.000
    assert(base.tagihan().tarifDasar == 75000.0);
    assert(base.tagihan().diskonEarlyBird == 15000.0);
    assert(base.tagihan().diskonKelompok == 6000.0);
    assert(base.tagihan().biayaTambahan == 55000.0);
    assert(base.tagihan().totalDiskon == 21000.0);
    assert(base.tagihan().totalTagihan == 109000.0);
    assert(!base.sudahMembayar());

    mhs.setAsalKampus("Universitas Brawijaya");
    assert(mhs.asalKampus() == "Universitas Brawijaya");
}

void ujiChildClassDosenDanBatasDiskon() {
    // 4 anggota: belum mendapat diskon kelompok (batas >= 5)
    PesertaDosen dosen4("D-001", "Budi", false, 4, false, false);
    assert(dosen4.kategori() == KategoriPeserta::Dosen);
    assert(dosen4.tarifDasar() == 125000.0);
    assert(dosen4.jenisPeserta() == "Dosen");
    assert(dosen4.tagihan().diskonEarlyBird == 0.0);
    assert(dosen4.tagihan().diskonKelompok == 0.0);
    assert(dosen4.tagihan().totalTagihan == 125000.0);

    // 5 anggota: tepat di batas diskon kelompok 10%
    PesertaDosen dosen5("D-002", "Rina", false, 5, true, false);
    assert(dosen5.tagihan().diskonEarlyBird == 0.0);
    assert(dosen5.tagihan().diskonKelompok == 12500.0);
    assert(dosen5.tagihan().biayaTambahan == 20000.0);
    assert(dosen5.tagihan().totalTagihan == 132500.0);

    // Ubah pilihan tambahan dan status pembayaran
    dosen4.ubahPilihanTambahan(true, true);
    assert(dosen4.pesanSertifikat());
    assert(dosen4.pesanMakan());
    assert(dosen4.tagihan().totalTagihan == 180000.0);

    dosen4.setStatusPembayaran(true);
    assert(dosen4.sudahMembayar());
}

void ujiChildClassUmumDanPolimorfisme() {
    std::unique_ptr<Peserta> umum = buatPeserta(
        "U-001", "Ayu", KategoriPeserta::Umum, true, 5, false, true);

    assert(umum->kategori() == KategoriPeserta::Umum);
    assert(umum->tarifDasar() == 175000.0);
    assert(umum->jenisPeserta() == "Umum");

    // 175.000 -> EB 20% = 35.000 (sisa 140.000) -> Kelompok 10% = 14.000 (sisa 126.000)
    // Tambahan makan 35.000 -> Total 161.000
    assert(umum->tagihan().diskonEarlyBird == 35000.0);
    assert(umum->tagihan().diskonKelompok == 14000.0);
    assert(umum->tagihan().totalDiskon == 49000.0);
    assert(umum->tagihan().biayaTambahan == 35000.0);
    assert(umum->tagihan().totalTagihan == 161000.0);

    std::unique_ptr<Peserta> salinan = umum->clone();
    assert(salinan->kode() == "U-001");
    assert(salinan->tagihan().totalTagihan == 161000.0);

    std::ostringstream out;
    umum->tampilkanInfo(out);
    assert(out.str().find("U-001") != std::string::npos);
    assert(out.str().find("Umum") != std::string::npos);
    assert(out.str().find("Rp161.000") != std::string::npos);
}

void ujiValidasiInput() {
    harusMenolak<std::invalid_argument>([] {
        PesertaMahasiswa("", "Sinta", false, 1, false, false);
    });
    harusMenolak<std::invalid_argument>([] {
        PesertaMahasiswa("   ", "Sinta", false, 1, false, false);
    });
    harusMenolak<std::invalid_argument>([] {
        PesertaDosen("D-010", "", false, 1, false, false);
    });
    harusMenolak<std::invalid_argument>([] {
        PesertaDosen("D-011", "   \t ", false, 1, false, false);
    });
    harusMenolak<std::invalid_argument>([] {
        PesertaUmum("U-010", "Budi", false, 0, false, false);
    });
    harusMenolak<std::invalid_argument>([] {
        PesertaUmum("U-011", "Budi", false, -3, false, false);
    });
    harusMenolak<std::invalid_argument>([] {
        buatPeserta("X-001", "Nama", static_cast<KategoriPeserta>(99),
                    false, 1, false, false);
    });
}

}  // namespace

int main() {
    ujiChildClassMahasiswa();
    ujiChildClassDosenDanBatasDiskon();
    ujiChildClassUmumDanPolimorfisme();
    ujiValidasiInput();

    std::cout << "Semua pengujian class Peserta dan turunannya lulus.\n";
    return 0;
}
