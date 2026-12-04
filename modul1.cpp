#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <limits>
#include <iomanip>

using namespace std;

// ==================== VERI YAPILARI ====================

// Cift yonlu bagli liste dugumu (Kitap kaydi)
struct KitapNode {
    int id;
    string baslik;
    string yazar;
    int sayfaSayisi;
    KitapNode* prev;
    KitapNode* next;

    KitapNode(int kId, const string& kBaslik, const string& kYazar, int kSayfa)
        : id(kId), baslik(kBaslik), yazar(kYazar), sayfaSayisi(kSayfa), prev(nullptr), next(nullptr) {}
};

// Tek yonlu dairesel bagli liste dugumu (Duyuru kaydi)
struct DuyuruNode {
    int duyuruId;
    string metin;
    DuyuruNode* next;

    DuyuruNode(int dId, const string& dMetin)
        : duyuruId(dId), metin(dMetin), next(nullptr) {}
};

// Modul 1 yoneticisi
struct Modul1Sistem {
    KitapNode* kitapHead;
    KitapNode* kitapTail;
    DuyuruNode* duyuruTail; // Dairesel listede son dugum; duyuruTail->next ilk dugumdur
    int sonrakiDuyuruId;

    Modul1Sistem()
        : kitapHead(nullptr), kitapTail(nullptr), duyuruTail(nullptr), sonrakiDuyuruId(1) {}
};

// ==================== YARDIMCI GIRDI FONKSIYONLARI ====================

void tamponTemizle() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int tamSayiOku(const string& mesaj) {
    int deger;
    while (true) {
        cout << mesaj;
        if (cin >> deger) {
            tamponTemizle();
            return deger;
        }
        cout << "[HATA] Lutfen gecerli bir tam sayi giriniz.\n";
        tamponTemizle();
    }
}

string satirOku(const string& mesaj) {
    string metin;
    while (true) {
        cout << mesaj;
        getline(cin, metin);
        if (!metin.empty()) {
            return metin;
        }
        cout << "[HATA] Bu alan bos birakilamaz.\n";
    }
}

bool kitapIdVarMi(KitapNode* head, int id) {
    KitapNode* curr = head;
    while (curr != nullptr) {
        if (curr->id == id) {
            return true;
        }
        curr = curr->next;
    }
    return false;
}

// ==================== CIFT YONLU BAGLI LISTE (KITAP KATALOGU) ====================

void kitapBasaEkle(Modul1Sistem& sys, int id, const string& baslik, const string& yazar, int sayfa) {
    if (sayfa <= 0) {
        cout << "[HATA] Sayfa sayisi 0'dan buyuk olmalidir.\n";
        return;
    }
    if (kitapIdVarMi(sys.kitapHead, id)) {
        cout << "[HATA] Bu kitap ID'si (" << id << ") zaten kayitli.\n";
        return;
    }

    KitapNode* yeni = new KitapNode(id, baslik, yazar, sayfa);
    if (sys.kitapHead == nullptr) {
        sys.kitapHead = sys.kitapTail = yeni;
    } else {
        yeni->next = sys.kitapHead;
        sys.kitapHead->prev = yeni;
        sys.kitapHead = yeni;
    }
    cout << "[OK] Kitap basariyla basa eklendi (ID: " << id << ").\n";
}

void kitapSonaEkle(Modul1Sistem& sys, int id, const string& baslik, const string& yazar, int sayfa) {
    if (sayfa <= 0) {
        cout << "[HATA] Sayfa sayisi 0'dan buyuk olmalidir.\n";
        return;
    }
    if (kitapIdVarMi(sys.kitapHead, id)) {
        cout << "[HATA] Bu kitap ID'si (" << id << ") zaten kayitli.\n";
        return;
    }

    KitapNode* yeni = new KitapNode(id, baslik, yazar, sayfa);
    if (sys.kitapTail == nullptr) {
        sys.kitapHead = sys.kitapTail = yeni;
    } else {
        yeni->prev = sys.kitapTail;
        sys.kitapTail->next = yeni;
        sys.kitapTail = yeni;
    }
    cout << "[OK] Kitap basariyla sona eklendi (ID: " << id << ").\n";
}

void kitapArayaEkleOncesine(Modul1Sistem& sys, int hedefId, int id, const string& baslik, const string& yazar, int sayfa) {
    if (sayfa <= 0) {
        cout << "[HATA] Sayfa sayisi 0'dan buyuk olmalidir.\n";
        return;
    }
    if (sys.kitapHead == nullptr) {
        cout << "[UYARI] Kitap listesi bos. Araya ekleme yapilamadi.\n";
        return;
    }
    if (kitapIdVarMi(sys.kitapHead, id)) {
        cout << "[HATA] Yeni kitap ID'si (" << id << ") zaten mevcut.\n";
        return;
    }

    KitapNode* curr = sys.kitapHead;
    while (curr != nullptr && curr->id != hedefId) {
        curr = curr->next;
    }

    if (curr == nullptr) {
        cout << "[HATA] Hedef kitap ID (" << hedefId << ") bulunamadi.\n";
        return;
    }

    // Hedef dugum listenin basindaysa basa ekleme ile ayni islemdir
    if (curr == sys.kitapHead) {
        kitapBasaEkle(sys, id, baslik, yazar, sayfa);
        return;
    }

    KitapNode* yeni = new KitapNode(id, baslik, yazar, sayfa);
    yeni->prev = curr->prev;
    yeni->next = curr;
    curr->prev->next = yeni;
    curr->prev = yeni;

    cout << "[OK] Kitap ID " << id << ", ID " << hedefId << " oncesine eklendi.\n";
}

void kitapSilById(Modul1Sistem& sys, int id) {
    if (sys.kitapHead == nullptr) {
        cout << "[UYARI] Kitap listesi bos, silme islemi yapilamadi.\n";
        return;
    }

    KitapNode* curr = sys.kitapHead;
    while (curr != nullptr && curr->id != id) {
        curr = curr->next;
    }

    if (curr == nullptr) {
        cout << "[HATA] ID " << id << " ile eslesen kitap bulunamadi.\n";
        return;
    }

    // Tek dugum varsa
    if (curr == sys.kitapHead && curr == sys.kitapTail) {
        sys.kitapHead = sys.kitapTail = nullptr;
    }
    // Ilk dugum siliniyorsa
    else if (curr == sys.kitapHead) {
        sys.kitapHead = curr->next;
        sys.kitapHead->prev = nullptr;
    }
    // Son dugum siliniyorsa
    else if (curr == sys.kitapTail) {
        sys.kitapTail = curr->prev;
        sys.kitapTail->next = nullptr;
    }
    // Ortadaki dugum siliniyorsa
    else {
        curr->prev->next = curr->next;
        curr->next->prev = curr->prev;
    }

    delete curr;
    cout << "[OK] ID " << id << " olan kitap silindi ve bellek iade edildi.\n";
}

void kitaplariBastanSonaListele(const Modul1Sistem& sys) {
    if (sys.kitapHead == nullptr) {
        cout << "[BILGI] Kitap katalogu su an bos.\n";
        return;
    }

    cout << "\n--- KITAP KATALOGU (BASTAN SONA / NEXT) ---\n";
    KitapNode* curr = sys.kitapHead;
    int sira = 1;
    while (curr != nullptr) {
        cout << sira++ << ". [ID: " << curr->id << "] "
             << curr->baslik << " | Yazar: " << curr->yazar
             << " | Sayfa: " << curr->sayfaSayisi << "\n";
        curr = curr->next;
    }
}

void kitaplariSondanBasaListele(const Modul1Sistem& sys) {
    if (sys.kitapTail == nullptr) {
        cout << "[BILGI] Kitap katalogu su an bos.\n";
        return;
    }

    cout << "\n--- KITAP KATALOGU (SONDAN BASA / PREV) ---\n";
    KitapNode* curr = sys.kitapTail;
    int sira = 1;
    while (curr != nullptr) {
        cout << sira++ << ". [ID: " << curr->id << "] "
             << curr->baslik << " | Yazar: " << curr->yazar
             << " | Sayfa: " << curr->sayfaSayisi << "\n";
        curr = curr->prev;
    }
}

void katalogIstatistikAnalizi(const Modul1Sistem& sys) {
    if (sys.kitapHead == nullptr) {
        cout << "[BILGI] Katalog bos oldugu icin istatistik hesaplanamadi.\n";
        return;
    }

    int toplamKitap = 0;
    long long toplamSayfa = 0;

    KitapNode* curr = sys.kitapHead;
    KitapNode* minKitap = curr;
    KitapNode* maxKitap = curr;

    while (curr != nullptr) {
        toplamKitap++;
        toplamSayfa += curr->sayfaSayisi;

        if (curr->sayfaSayisi < minKitap->sayfaSayisi) {
            minKitap = curr;
        }
        if (curr->sayfaSayisi > maxKitap->sayfaSayisi) {
            maxKitap = curr;
        }
        curr = curr->next;
    }

    double ortalamaSayfa = static_cast<double>(toplamSayfa) / toplamKitap;

    cout << "\n--- KATALOG ISTATISTIK ANALIZI ---\n";
    cout << "Toplam Kitap Sayisi  : " << toplamKitap << "\n";
    cout << "Toplam Sayfa Sayisi  : " << toplamSayfa << "\n";
    cout << "Ortalama Sayfa Sayisi: " << fixed << setprecision(2) << ortalamaSayfa << "\n";
    cout << "En Az Sayfali Kitap  : " << minKitap->baslik << " (" << minKitap->sayfaSayisi
         << " sayfa, ID: " << minKitap->id << ")\n";
    cout << "En Cok Sayfali Kitap : " << maxKitap->baslik << " (" << maxKitap->sayfaSayisi
         << " sayfa, ID: " << maxKitap->id << ")\n";

    int esik = tamSayiOku("\nSayfa esigi giriniz (bu degeri asan kitaplar listelenecek): ");
    cout << "--- " << esik << " SAYFA ESIGINI ASAN KITAPLAR ---\n";
    curr = sys.kitapHead;
    bool esikBulundu = false;
    while (curr != nullptr) {
        if (curr->sayfaSayisi > esik) {
            cout << "- [ID: " << curr->id << "] " << curr->baslik
                 << " (" << curr->sayfaSayisi << " sayfa)\n";
            esikBulundu = true;
        }
        curr = curr->next;
    }
    if (!esikBulundu) {
        cout << "[BILGI] Girilen sayfa esigini asan kitap bulunamadi.\n";
    }
}

// ==================== TEK YONLU DAIRESEL BAGLI LISTE (DUYURULAR) ====================

void duyuruEkle(Modul1Sistem& sys, const string& metin) {
    DuyuruNode* yeni = new DuyuruNode(sys.sonrakiDuyuruId++, metin);
    if (sys.duyuruTail == nullptr) {
        sys.duyuruTail = yeni;
        yeni->next = yeni;
    } else {
        yeni->next = sys.duyuruTail->next;
        sys.duyuruTail->next = yeni;
        sys.duyuruTail = yeni;
    }
    cout << "[OK] Duyuru eklendi (Duyuru No: " << yeni->duyuruId << ").\n";
}

void duyurulariTamTurYazdir(const Modul1Sistem& sys) {
    if (sys.duyuruTail == nullptr) {
        cout << "[BILGI] Duyuru panosu su an bos.\n";
        return;
    }

    cout << "\n--- DUYURU PANOSU (DAIRESEL LISTE - 1 TAM TUR) ---\n";
    DuyuruNode* baslangic = sys.duyuruTail->next;
    DuyuruNode* curr = baslangic;
    int adim = 1;

    do {
        cout << adim++ << ". [Duyuru #" << curr->duyuruId << "] " << curr->metin << "\n";
        curr = curr->next;
    } while (curr != baslangic);

    cout << "[BILGI] Baslangic dugumune (Duyuru #" << baslangic->duyuruId << ") geri donuldu.\n";
}

// ==================== DOSYA ISLEMLERI (OFSTREAM / IFSTREAM) ====================

// Ayirac olarak '|' kullanilir; metin icinde '|' varsa bosluga cevrilir
string alanTemizle(const string& s) {
    string sonuc = s;
    for (size_t i = 0; i < sonuc.size(); ++i) {
        if (sonuc[i] == '|') {
            sonuc[i] = '/';
        }
    }
    return sonuc;
}

void kataloguDosyayaYaz(const Modul1Sistem& sys, const string& dosyaAdi) {
    ofstream cikti(dosyaAdi.c_str());
    if (!cikti.is_open()) {
        cout << "[HATA] Dosya yazma icin acilamadi: " << dosyaAdi << "\n";
        return;
    }

    KitapNode* curr = sys.kitapHead;
    int kayitSayisi = 0;
    while (curr != nullptr) {
        cikti << curr->id << "|"
              << alanTemizle(curr->baslik) << "|"
              << alanTemizle(curr->yazar) << "|"
              << curr->sayfaSayisi << "\n";
        kayitSayisi++;
        curr = curr->next;
    }

    cikti.close();
    cout << "[OK] " << kayitSayisi << " kitap kaydi '" << dosyaAdi << "' dosyasina yazildi.\n";
}

void kataloguDosyadanOkuVeGoster(const string& dosyaAdi) {
    ifstream giris(dosyaAdi.c_str());
    if (!giris.is_open()) {
        cout << "[HATA] Dosya okuma icin acilamadi: " << dosyaAdi << "\n";
        return;
    }

    cout << "\n--- DOSYADAN OKUNAN KITAP KAYITLARI (" << dosyaAdi << ") ---\n";
    string satir;
    int satirNo = 0;
    while (getline(giris, satir)) {
        if (satir.empty()) {
            continue;
        }
        stringstream ss(satir);
        string idStr, baslik, yazar, sayfaStr;

        if (getline(ss, idStr, '|') &&
            getline(ss, baslik, '|') &&
            getline(ss, yazar, '|') &&
            getline(ss, sayfaStr)) {
            satirNo++;
            cout << satirNo << ". ID: " << idStr
                 << " | Kitap: " << baslik
                 << " | Yazar: " << yazar
                 << " | Sayfa: " << sayfaStr << "\n";
        } else {
            cout << "[UYARI] Hatali bicimli satir atlandi: " << satir << "\n";
        }
    }

    if (satirNo == 0) {
        cout << "[BILGI] Dosyada gosterilecek kayit bulunamadi.\n";
    }
    giris.close();
}

// ==================== BELLEK TEMIZLIGI & ORNEK VERI ====================

void modul1BellekTemizle(Modul1Sistem& sys) {
    KitapNode* kCurr = sys.kitapHead;
    while (kCurr != nullptr) {
        KitapNode* silinecek = kCurr;
        kCurr = kCurr->next;
        delete silinecek;
    }
    sys.kitapHead = nullptr;
    sys.kitapTail = nullptr;

    if (sys.duyuruTail != nullptr) {
        DuyuruNode* baslangic = sys.duyuruTail->next;
        DuyuruNode* dCurr = baslangic;
        sys.duyuruTail->next = nullptr; // Dairesel bagi gecici kirarak dogrusal temizle
        while (dCurr != nullptr) {
            DuyuruNode* silinecek = dCurr;
            dCurr = dCurr->next;
            delete silinecek;
        }
        sys.duyuruTail = nullptr;
    }
    sys.sonrakiDuyuruId = 1;
}

void ornekVerileriYukle(Modul1Sistem& sys) {
    modul1BellekTemizle(sys);
    kitapSonaEkle(sys, 101, "Veri Yapilari ve Algoritmalar", "Ahmet Yilmaz", 340);
    kitapSonaEkle(sys, 102, "C++ Programlama Temelleri", "Elif Demir", 250);
    kitapSonaEkle(sys, 103, "Isletim Sistemleri", "Mehmet Kaya", 480);

    duyuruEkle(sys, "Merkez Kutuphane sinav haftasinda 24 saat aciktir.");
    duyuruEkle(sys, "Odunc kitap iade suresi 15 gundur.");
    duyuruEkle(sys, "Yeni akademik kaynaklar kataloga eklendi.");
    cout << "[OK] Modul 1 icin ornek veriler yuklendi.\n";
}

// ==================== MODUL 1 ALT MENUSU ====================

void modul1MenuCalistir(Modul1Sistem& sys) {
    const string varsayilanDosya = "katalog_kayitlari.txt";
    int secim = -1;

    do {
        cout << "\n======================================================\n";
        cout << "[MODUL 1: BAGLI LISTELER & DOSYA ISLEMLERI]\n";
        cout << "1. Kitap Basa Ekle (Cift Yonlu Bagli Liste)\n";
        cout << "2. Kitap Sona Ekle (Cift Yonlu Bagli Liste)\n";
        cout << "3. Kitap Araya Ekle (Hedef ID Oncesine)\n";
        cout << "4. Kitap Sil (ID ile)\n";
        cout << "5. Kitaplari Bastan Sona Listele (next ile Ileri)\n";
        cout << "6. Kitaplari Sondan Basa Listele (prev ile Ters)\n";
        cout << "7. Katalog Istatistik Analizi (Toplam, Ortalama, Min, Max, Esik)\n";
        cout << "8. Dairesel Bagli Liste Duyuru Panosu (Ekle / Tam Tur Goruntule)\n";
        cout << "9. Katalogu Dosyaya Yaz (ofstream) ve Dosyadan Oku (ifstream)\n";
        cout << "10. Ornek Verileri Yukle\n";
        cout << "0. Cikis / Ust Menuye Don\n";
        cout << "======================================================\n";
        secim = tamSayiOku("Seciminiz: ");

        if (secim == 1) {
            int id = tamSayiOku("Kitap ID: ");
            string baslik = satirOku("Kitap Adi: ");
            string yazar = satirOku("Yazar Adi: ");
            int sayfa = tamSayiOku("Sayfa Sayisi: ");
            kitapBasaEkle(sys, id, baslik, yazar, sayfa);
        } else if (secim == 2) {
            int id = tamSayiOku("Kitap ID: ");
            string baslik = satirOku("Kitap Adi: ");
            string yazar = satirOku("Yazar Adi: ");
            int sayfa = tamSayiOku("Sayfa Sayisi: ");
            kitapSonaEkle(sys, id, baslik, yazar, sayfa);
        } else if (secim == 3) {
            int hedefId = tamSayiOku("Oncesine eklenecek Hedef Kitap ID: ");
            int id = tamSayiOku("Yeni Kitap ID: ");
            string baslik = satirOku("Yeni Kitap Adi: ");
            string yazar = satirOku("Yeni Yazar Adi: ");
            int sayfa = tamSayiOku("Yeni Sayfa Sayisi: ");
            kitapArayaEkleOncesine(sys, hedefId, id, baslik, yazar, sayfa);
        } else if (secim == 4) {
            int id = tamSayiOku("Silinecek Kitap ID: ");
            kitapSilById(sys, id);
        } else if (secim == 5) {
            kitaplariBastanSonaListele(sys);
        } else if (secim == 6) {
            kitaplariSondanBasaListele(sys);
        } else if (secim == 7) {
            katalogIstatistikAnalizi(sys);
        } else if (secim == 8) {
            cout << "1) Yeni Duyuru Ekle\n2) Duyurulari Tam Tur Listele\n";
            int dSecim = tamSayiOku("Duyuru islemi seciniz: ");
            if (dSecim == 1) {
                string metin = satirOku("Duyuru metni: ");
                duyuruEkle(sys, metin);
            } else if (dSecim == 2) {
                duyurulariTamTurYazdir(sys);
            } else {
                cout << "[HATA] Gecersiz duyuru secimi.\n";
            }
        } else if (secim == 9) {
            kataloguDosyayaYaz(sys, varsayilanDosya);
            kataloguDosyadanOkuVeGoster(varsayilanDosya);
        } else if (secim == 10) {
            ornekVerileriYukle(sys);
        } else if (secim == 0) {
            cout << "[BILGI] Modul 1 menusu kapatiliyor...\n";
        } else {
            cout << "[HATA] Gecersiz secim. Lutfen 0-10 arasinda bir deger giriniz.\n";
        }
    } while (secim != 0);
}

int main() {
    Modul1Sistem modul1;
    ornekVerileriYukle(modul1);
    modul1MenuCalistir(modul1);
    modul1BellekTemizle(modul1);
    cout << "[OK] Modul 1 bellegi temizlendi ve program sonlandirildi.\n";
    return 0;
}