#include "algoritmalar.hpp"
#include "degerlendirme.hpp"
#include "ders_kaydi.hpp"
#include "ders_tanimi.hpp"
#include "harf_notu.hpp"
#include "hash_tablosu.hpp"
#include "hatalar.hpp"
#include "karne.hpp"
#include "liste.hpp"
#include "not_defteri.hpp"
#include "obek.hpp"
#include "odev.hpp"
#include "ogrenci.hpp"
#include "proje.hpp"
#include "sinav.hpp"

#include <cassert>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

namespace {

bool yakinMi(double a, double b, double eps = 1e-6) {
    return std::abs(a - b) < eps;
}

void testOgrenci() {
    using okul::Ogrenci;

    const Ogrenci gecersiz1("12", "", "Yılmaz");
    assert(!gecersiz1.gecerliMi());

    const Ogrenci gecersiz2("20261234A", "Ali", "Veli");
    assert(!gecersiz2.gecerliMi());

    const Ogrenci gecersiz3("202612345", "   ", "Veli");
    assert(!gecersiz3.gecerliMi());

    const Ogrenci gecersiz4("202612345", "Ali", "");
    assert(!gecersiz4.gecerliMi());

    const Ogrenci a("202612345", "Ayşe", "Yılmaz");
    const Ogrenci b("202612345", "Farklı", "İsim");
    const Ogrenci c("202612346", "Mehmet", "Demir");

    assert(a.gecerliMi());
    assert(a == b); // Yalnız numaraya göre eşitlik
    assert(a != c);
    assert(a < c);
    assert(c > a);

    std::ostringstream oss;
    oss << a;
    assert(oss.str() == "Ayşe Yılmaz (202612345)");
}

void testDegerlendirmeVeDersKaydi() {
    using okul::Degerlendirme;
    using okul::DersKaydi;
    using okul::DersTanimi;
    using okul::Odev;
    using okul::Proje;
    using okul::Sinav;

    static_assert(std::is_abstract_v<Degerlendirme>);

    const Odev lab("Lab", 20.0, 90.0, 1);
    assert(yakinMi(lab.puan(), 80.0));
    assert(lab.tur() == "Ödev");
    assert(lab.detay() == "(ham 90, 1 gün gecikme)");

    const Odev cokGec("Geç Ödev", 10.0, 15.0, 5);
    assert(yakinMi(cokGec.puan(), 0.0)); // Eksiye düşmemeli

    const Proje prj("Dönem Projesi", 40.0, 85.0, 90.0);
    assert(yakinMi(prj.puan(), 88.0));
    assert(prj.tur() == "Proje");

    auto yg = std::make_shared<const DersTanimi>(DersTanimi{"BILB2001", "Yazılım Geliştirme I", 5});
    assert(yg.use_count() == 1);

    DersKaydi k1(yg);
    DersKaydi k2(yg);
    assert(yg.use_count() == 3); // Kopyalanmadan shared_ptr ile paylaşılıyor
    assert(k1.ders().get() == k2.ders().get());

    k1 += std::make_unique<Sinav>("Ara Sınav", 40.0, 78.0);
    assert(!k1.agirlikUygunMu()); // Henüz %40

    k1 += std::make_unique<Odev>("Lab Ödevleri", 20.0, 90.0, 1);
    k1 += std::make_unique<Proje>("Dönem Projesi", 40.0, 85.0, 90.0);
    assert(k1.agirlikUygunMu());
    assert(yakinMi(k1.ortalama(), 82.4));
    assert(k1.harf() == "BB");
}

void testHarfNotuVeKarne() {
    using okul::DersTanimi;
    using okul::Karne;
    using okul::Sinav;
    using okul::harfKatsayisi;
    using okul::harfNotu;

    assert(harfNotu(82.4) == "BB");
    assert(harfNotu(49.9) == "FF");
    assert(harfNotu(89.99999999) == "AA"); // Yuvarlama testi
    assert(harfNotu(90.0) == "AA");
    assert(harfNotu(85.0) == "BA");
    assert(harfNotu(50.0) == "FD");
    assert(yakinMi(harfKatsayisi("AA"), 4.0));
    assert(yakinMi(harfKatsayisi("BB"), 3.0));
    assert(yakinMi(harfKatsayisi("FF"), 0.0));

    Karne bos("202612345");
    assert(yakinMi(bos.gano(), 0.0));
    assert(bos.toplamKredi() == 0);

    auto d1 = std::make_shared<const DersTanimi>(DersTanimi{"D1", "Ders 1", 4});
    auto d2 = std::make_shared<const DersTanimi>(DersTanimi{"D2", "Ders 2", 6});

    auto& k1 = bos.kayitEkle(d1);
    k1 += std::make_unique<Sinav>("Final", 100.0, 92.0); // AA = 4.0
    auto& k2 = bos.kayitEkle(d2);
    k2 += std::make_unique<Sinav>("Final", 100.0, 82.0); // BB = 3.0

    // GANO = (4.0*4 + 3.0*6) / (4+6) = 34 / 10 = 3.40
    assert(bos.toplamKredi() == 10);
    assert(yakinMi(bos.gano(), 3.40));
}

void testListe() {
    using okul::Liste;
    using okul::Ogrenci;

    static_assert(!std::is_copy_constructible_v<Liste<Ogrenci>>);

    Liste<Ogrenci> liste;
    assert(liste.bosMu());
    assert(liste.boyut() == 0);

    int sayac = 0;
    for (const auto& o : liste) {
        (void)o;
        ++sayac;
    }
    assert(sayac == 0);

    Ogrenci& ilk = liste.ekleSona(Ogrenci("202612345", "Ayşe", "Yılmaz"));
    const Ogrenci* ilkAdres = &ilk;
    assert(!liste.bosMu());
    assert(liste.boyut() == 1);

    liste.ekleSona(Ogrenci("202612346", "Mehmet", "Demir"));
    liste.ekleSona(Ogrenci("202612347", "Zeynep", "Kaya"));
    assert(liste.boyut() == 3);

    // Bağlı listede sona ekleme mevcut düğüm adresini geçersiz kılmamalı
    assert(&(*liste.begin()) == ilkAdres);

    const Liste<Ogrenci>& sabitListe = liste;
    std::vector<std::string> numaralar;
    for (const auto& o : sabitListe) {
        numaralar.push_back(o.no());
    }
    assert((numaralar == std::vector<std::string>{"202612345", "202612346", "202612347"}));

    // Taşıma semantiği
    Liste<Ogrenci> tasinan(std::move(liste));
    assert(liste.bosMu() && liste.boyut() == 0);
    assert(tasinan.boyut() == 3);
    tasinan.temizle();
    assert(tasinan.bosMu() && tasinan.boyut() == 0);
}

void testOrnekVeriRaporlarVeOnurListesi() {
    using okul::NotDefteri;

    NotDefteri defter;
    defter.ornekVeriEkle();
    assert(defter.ogrenciSayisi() == 3);

    // Tekrar çağrıldığında mükerrer ekleme olmamalı
    defter.ornekVeriEkle();
    assert(defter.ogrenciSayisi() == 3);

    // PDF örnek çıktısı: Ayşe Yılmaz BILB2001 = 82.4 BB, GANO = 3.00
    const auto* ayseKarne = defter.karneBul("202612345");
    assert(ayseKarne != nullptr);
    const auto* ayseYg = ayseKarne->kayitBul("BILB2001");
    assert(ayseYg != nullptr);
    assert(yakinMi(ayseYg->ortalama(), 82.4));
    assert(ayseYg->harf() == "BB");
    assert(yakinMi(ayseKarne->gano(), 3.00));

    // Shared_ptr paylaşımı: BILB2001 tek nesne olarak 3 kayıtta + dersler_ vektöründe
    assert(defter.dersBul("BILB2001").use_count() >= 4);

    // Ders raporu (E5: sirala, filtrele, topla)
    const auto rapor = defter.dersRaporu("BILB2001");
    assert(rapor.ogrenciSayisi == 3);
    assert(rapor.siraliSonuclar.size() == 3);
    assert(rapor.siraliSonuclar[0].ogrenciNo == "202612346"); // Mehmet en yüksek
    assert(rapor.siraliSonuclar[2].ogrenciNo == "202612347"); // Zeynep en düşük (FF)
    assert(rapor.kalanlar.size() == 1);
    assert(rapor.kalanlar[0].ogrenciNo == "202612347");
    assert(rapor.harfHistogrami.at("BB") == 1);
    assert(rapor.harfHistogrami.at("AA") == 1);
    assert(rapor.harfHistogrami.at("FF") == 1);

    // Onur listesi (E1: Obek)
    assert(defter.onurListesi(0).empty());
    const auto onur = defter.onurListesi(2);
    assert(onur.size() == 2);
    assert(onur[0].second == "202612346"); // Mehmet (4.00)
    assert(onur[1].second == "202612345"); // Ayşe (3.00)

    // İstenen sayı mevcut öğrenci sayısından büyükse güvenli dönmeli
    assert(defter.onurListesi(50).size() == 3);
}

void testIstisnalarE4() {
    using okul::AgirlikHatasi;
    using okul::GecersizNot;
    using okul::NotDefteri;
    using okul::Ogrenci;
    using okul::OgrenciBulunamadi;

    NotDefteri defter;
    defter.ornekVeriEkle();

    // 1) OgrenciBulunamadi
    bool yakalandi = false;
    try {
        defter.derseKaydet("999999999", "BILB2001");
    } catch (const OgrenciBulunamadi& h) {
        yakalandi = true;
        assert(h.ogrenciNo() == "999999999");
    }
    assert(yakalandi);

    // 2) GecersizNot (100 üstü veya negatif) -> bileşen eklenmemeli
    assert(defter.ogrenciEkle(Ogrenci("202699999", "Test", "Öğrenci")));
    defter.derseKaydet("202699999", "BILB2001");
    yakalandi = false;
    try {
        defter.sinavNotuEkle("202699999", "BILB2001", "Hatalı Sınav", 50.0, 125.0);
    } catch (const GecersizNot& h) {
        yakalandi = true;
        assert(yakinMi(h.puan(), 125.0));
    }
    assert(yakalandi);
    assert(defter.karneBul("202699999")->kayitBul("BILB2001")->bilesenler().empty());

    // 3) AgirlikHatasi (toplam %100'ü aşıyor)
    defter.sinavNotuEkle("202699999", "BILB2001", "Vize", 60.0, 70.0);
    yakalandi = false;
    try {
        defter.sinavNotuEkle("202699999", "BILB2001", "Final", 50.0, 80.0);
    } catch (const AgirlikHatasi& h) {
        yakalandi = true;
        assert(h.dersKodu() == "BILB2001");
        assert(yakinMi(h.toplam(), 110.0));
    }
    assert(yakalandi);
    assert(defter.karneBul("202699999")->kayitBul("BILB2001")->bilesenler().size() == 1);
}

void testHashTablosuE3VeObekE1() {
    using okul::HashTablosu;
    using okul::NotDefteri;
    using okul::Obek;
    using okul::Ogrenci;

    HashTablosu<std::string, int> tablo(2);
    for (int i = 0; i < 50; ++i) {
        tablo.ekle("k_" + std::to_string(i), i * 3);
    }
    assert(tablo.boyut() == 50);
    assert(tablo.kovaSayisi() > 2);
    for (int i = 0; i < 50; ++i) {
        const int* val = tablo.ara("k_" + std::to_string(i));
        assert(val != nullptr && *val == i * 3);
    }

    // 300 öğrenci ile NotDefteri hash indeksi adres doğrulaması
    NotDefteri buyuk;
    for (int i = 0; i < 300; ++i) {
        const std::string no = std::to_string(202600000 + i);
        assert(buyuk.ogrenciEkle(Ogrenci(no, "Ad" + std::to_string(i), "Soyad")));
    }
    assert(buyuk.ogrenciSayisi() == 300);
    for (const auto& o : buyuk.ogrenciler()) {
        assert(buyuk.ogrenciBul(o.no()) == &o);
    }
    assert(buyuk.ogrenciBul("999999999") == nullptr);

    // Obek sınır durumları
    Obek<std::pair<double, std::string>> obek;
    obek.cikar(); // Boş öbek güvenli
    bool firlatildi = false;
    try {
        (void)obek.tepe();
    } catch (const std::out_of_range&) {
        firlatildi = true;
    }
    assert(firlatildi);

    obek.ekle({2.5, "202600001"});
    obek.ekle({3.9, "202600002"});
    obek.ekle({3.1, "202600003"});
    assert(obek.tepe().second == "202600002");
    obek.cikar();
    assert(obek.tepe().second == "202600003");
}

void testDosyaAkislariE6() {
    using okul::DosyaHatasi;
    using okul::NotDefteri;

    NotDefteri kaynak;
    kaynak.ornekVeriEkle();

    std::ostringstream cikti;
    kaynak.kaydet(cikti);
    const std::string metin = cikti.str();
    assert(metin.find("OGRENCI;202612345;Ayşe;Yılmaz\n") != std::string::npos);
    assert(metin.find("DERS;BILB2001;Yazılım Geliştirme I;5\n") != std::string::npos);
    assert(metin.find("SINAV;202612345;BILB2001;Ara Sınav;40;78\n") != std::string::npos);
    assert(metin.find("ODEV;202612345;BILB2001;Lab Ödevleri;20;90;1\n") != std::string::npos);
    assert(metin.find("PROJE;202612345;BILB2001;Dönem Projesi;40;85;90\n") != std::string::npos);

    const std::string yol = "test_notdefteri.txt";
    kaynak.dosyayaKaydet(yol);

    NotDefteri yuklenen;
    yuklenen.dosyadanYukle(yol);
    std::remove(yol.c_str());

    assert(yuklenen.ogrenciSayisi() == 3);
    assert(yuklenen.dersler().size() == 2);
    assert(yakinMi(yuklenen.karneBul("202612345")->kayitBul("BILB2001")->ortalama(), 82.4));
    assert(yakinMi(yuklenen.karneBul("202612345")->gano(), 3.00));

    // UTF-8 BOM + CRLF okuma
    std::istringstream bomlu("\xEF\xBB\xBFOGRENCI;202612345;Ayşe;Yılmaz\r\n");
    NotDefteri bomDefter;
    bomDefter.yukle(bomlu);
    assert(bomDefter.ogrenciSayisi() == 1);

    // Bozuk dosyada mevcut veri korunmalı
    std::istringstream bozuk("OGRENCI;202699999;Yeni;Kişi\nBILINMEYEN;1;2\n");
    bool yakalandi = false;
    try {
        yuklenen.yukle(bozuk);
    } catch (const DosyaHatasi&) {
        yakalandi = true;
    }
    assert(yakalandi);
    assert(yuklenen.ogrenciSayisi() == 3);
    assert(yuklenen.ogrenciBul("202699999") == nullptr);
}

} // namespace

int main() {
    testOgrenci();
    testDegerlendirmeVeDersKaydi();
    testHarfNotuVeKarne();
    testListe();
    testOrnekVeriRaporlarVeOnurListesi();
    testIstisnalarE4();
    testHashTablosuE3VeObekE1();
    testDosyaAkislariE6();
    std::cout << "Tüm testler geçti.\n";
    return 0;
}
