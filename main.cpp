// ============================================================================
// MODUL 2 TEST - TEK DOSYADA TAM KOD
// ============================================================================
#include <iostream>
#include <string>
#include <limits>
#include <cctype>

using namespace std;

// ============================================================================
// YARDIMCI GIRDI FONKSIYONLARI
// ============================================================================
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

// ============================================================================
// MODUL 2 - VERI YAPILARI (UYE DUGUMU VE MODUL 2 SISTEMI)
// ============================================================================
struct UyeNode {
    int uyeId;
    string adSoyad;
    string telefon;
    string bolum;
    UyeNode* next;

    UyeNode(int id, const string& ad, const string& tel, const string& uyeBolum)
        : uyeId(id), adSoyad(ad), telefon(tel), bolum(uyeBolum), next(nullptr) {}
};

struct Modul2Sistem {
    UyeNode* uyeHead;

    Modul2Sistem() : uyeHead(nullptr) {}
};

// ============================================================================
// MODUL 2 - YARDIMCI KONTROL VE ARAMA FONKSIYONLARI
// ============================================================================
bool uyeIdVarMi(UyeNode* head, int uyeId) {
    UyeNode* curr = head;
    while (curr != nullptr) {
        if (curr->uyeId == uyeId) {
            return true;
        }
        curr = curr->next;
    }
    return false;
}

string uyeMetinKucult(const string& metin) {
    string sonuc = metin;
    for (size_t i = 0; i < sonuc.size(); ++i) {
        sonuc[i] = static_cast<char>(tolower(static_cast<unsigned char>(sonuc[i])));
    }
    return sonuc;
}

// ============================================================================
// MODUL 2 - UYE EKLEME, LISTELEME, ARAMA VE SILME ISLEMLERI
// ============================================================================
void uyeEkle(Modul2Sistem& m2, int uyeId, const string& adSoyad, const string& telefon, const string& bolum) {
    if (uyeId <= 0) {
        cout << "[HATA] Uye ID pozitif bir tam sayi olmalidir.\n";
        return;
    }
    if (uyeIdVarMi(m2.uyeHead, uyeId)) {
        cout << "[HATA] Bu Uye ID (" << uyeId << ") zaten kayitli.\n";
        return;
    }

    UyeNode* yeni = new UyeNode(uyeId, adSoyad, telefon, bolum);
    if (m2.uyeHead == nullptr) {
        m2.uyeHead = yeni;
    } else {
        UyeNode* curr = m2.uyeHead;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = yeni;
    }
    cout << "[OK] Uye basariyla eklendi (ID: " << uyeId << " - " << adSoyad << ").\n";
}

void uyeleriListele(const Modul2Sistem& m2) {
    if (m2.uyeHead == nullptr) {
        cout << "[BILGI] Kayitli uye bulunmuyor.\n";
        return;
    }

    cout << "\n--- KAYITLI UYE LISTESI ---\n";
    UyeNode* curr = m2.uyeHead;
    int sira = 1;
    while (curr != nullptr) {
        cout << sira++ << ". [ID: " << curr->uyeId << "] "
             << curr->adSoyad << " | Tel: " << curr->telefon
             << " | Bolum: " << curr->bolum << "\n";
        curr = curr->next;
    }
}

void uyeAra(const Modul2Sistem& m2, const string& anahtar) {
    if (m2.uyeHead == nullptr) {
        cout << "[BILGI] Arama yapilacak uye kaydi yok.\n";
        return;
    }

    string aranan = uyeMetinKucult(anahtar);
    UyeNode* curr = m2.uyeHead;
    int bulunan = 0;

    cout << "\n--- UYE ARAMA SONUCLARI ('" << anahtar << "') ---\n";
    while (curr != nullptr) {
        string adKucuk = uyeMetinKucult(curr->adSoyad);
        string bolumKucuk = uyeMetinKucult(curr->bolum);

        if (adKucuk.find(aranan) != string::npos || bolumKucuk.find(aranan) != string::npos) {
            bulunan++;
            cout << bulunan << ". [ID: " << curr->uyeId << "] "
                 << curr->adSoyad << " | Tel: " << curr->telefon
                 << " | Bolum: " << curr->bolum << "\n";
        }
        curr = curr->next;
    }

    if (bulunan == 0) {
        cout << "[BILGI] Aranan kriterle eslesen uye bulunamadi.\n";
    }
}

void uyeSilById(Modul2Sistem& m2, int uyeId) {
    if (m2.uyeHead == nullptr) {
        cout << "[UYARI] Uye listesi bos, silme islemi yapilamadi.\n";
        return;
    }

    UyeNode* curr = m2.uyeHead;
    UyeNode* prev = nullptr;

    while (curr != nullptr && curr->uyeId != uyeId) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        cout << "[HATA] ID " << uyeId << " ile eslesen uye bulunamadi.\n";
        return;
    }

    if (prev == nullptr) {
        m2.uyeHead = curr->next;
    } else {
        prev->next = curr->next;
    }

    delete curr;
    cout << "[OK] ID " << uyeId << " olan uye kaydi silindi.\n";
}

// ============================================================================
// MODUL 2 - BELLEK TEMIZLIGI VE ORNEK VERILER
// ============================================================================
void modul2BellekTemizle(Modul2Sistem& m2) {
    UyeNode* curr = m2.uyeHead;
    while (curr != nullptr) {
        UyeNode* silinecek = curr;
        curr = curr->next;
        delete silinecek;
    }
    m2.uyeHead = nullptr;
}

void modul2OrnekVeriYukle(Modul2Sistem& m2) {
    modul2BellekTemizle(m2);
    uyeEkle(m2, 201, "Ayse Yilmaz", "0532 111 22 33", "Bilgisayar Programciligi");
    uyeEkle(m2, 202, "Can Demir", "0533 444 55 66", "Yazilim Muhendisligi");
    uyeEkle(m2, 203, "Zeynep Kaya", "0535 777 88 99", "Kontrol ve Otomasyon");
    cout << "[OK] Modul 2 icin ornek uye verileri yuklendi.\n";
}

// ============================================================================
// MODUL 2 - ALT MENU VE TEST MAIN
// ============================================================================
void modul2MenuCalistir(Modul2Sistem& m2) {
    int secim = -1;

    do {
        cout << "\n======================================================\n";
        cout << "[MODUL 2: UYE YONETIMI (TEK YONLU BAGLI LISTE)]\n";
        cout << "1. Yeni Uye Ekle\n";
        cout << "2. Uyeleri Listele\n";
        cout << "3. Uye Ara (Ad / Bolum)\n";
        cout << "4. Uye Sil (ID ile)\n";
        cout << "5. Ornek Uye Verilerini Yukle\n";
        cout << "0. Cikis\n";
        cout << "======================================================\n";
        secim = tamSayiOku("Seciminiz: ");

        if (secim == 1) {
            int id = tamSayiOku("Uye ID: ");
            string ad = satirOku("Ad Soyad: ");
            string tel = satirOku("Telefon: ");
            string bolum = satirOku("Bolum: ");
            uyeEkle(m2, id, ad, tel, bolum);
        } else if (secim == 2) {
            uyeleriListele(m2);
        } else if (secim == 3) {
            string anahtar = satirOku("Aranacak Ad Soyad veya Bolum: ");
            uyeAra(m2, anahtar);
        } else if (secim == 4) {
            int id = tamSayiOku("Silinecek Uye ID: ");
            uyeSilById(m2, id);
        } else if (secim == 5) {
            modul2OrnekVeriYukle(m2);
        } else if (secim == 0) {
            cout << "[BILGI] Modul 2 menusu kapatiliyor...\n";
        } else {
            cout << "[HATA] Gecersiz secim. Lutfen 0-5 arasinda bir deger giriniz.\n";
        }
    } while (secim != 0);
}

int main() {
    Modul2Sistem modul2;
    modul2OrnekVeriYukle(modul2);
    modul2MenuCalistir(modul2);
    modul2BellekTemizle(modul2);
    cout << "[OK] Modul 2 bellegi temizlendi ve test tamamlandi.\n";
    return 0;
}