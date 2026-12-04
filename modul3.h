// ============================================================================
// MODUL3.H - MODUL 3: SIRALAMA VE ARAMA ALGORITMALARI
// Hazirlayan: Yavuz Selim Matrac | Okul No: 202507012030 | GitHub: yavuzsmc
// Modul 1'deki bagli listeden (KitapNode) veriler diziye aktarilir; Bubble Sort,
// Insertion Sort, Quick Sort ve Binary Search dizi uzerinde calisir.
// ============================================================================
#ifndef MODUL3_H
#define MODUL3_H

#include "ortak.h"
#include "modul1.h"     // KitapNode yapisi buradan gelir

// ============================================================================
// MODUL 3: SIRALAMA VE ARAMA ALGORITMALARI (DIZI UZERINDE)
// Sorumlu: 3. ogrenci
// Kullanilan algoritmalar: Bubble Sort, Insertion Sort, Quick Sort, Binary Search
// ============================================================================

// Dizide tutulacak kitap kaydi. Bagli listedeki KitapNode'dan farkli olarak
// prev/next isaretcisi yoktur; sadece veri alanlari vardir (dizi elemani olarak kullanilir).
struct KitapKaydi {
    int id;
    string baslik;
    string yazar;
    int sayfaSayisi;
};

// ---------------------------------------------------------------------------
// YARDIMCI FONKSIYONLAR
// ---------------------------------------------------------------------------

// Iki dizi elemaninin yerini degistirir (takas icin kullanilir)
void kayitTakasEt(KitapKaydi& a, KitapKaydi& b) {
    KitapKaydi gecici = a;
    a = b;
    b = gecici;
}

// Bagli listedeki kitaplari dinamik (new[]) bir diziye aktarir.
// boyut: listedeki kitap sayisi disari bu parametre ile verilir.
// Liste bossa nullptr doner. Donen diziyi cagiran taraf delete[] ile silmelidir.
KitapKaydi* listedenDiziyeAktar(KitapNode* head, int& boyut) {
    boyut = 0;
    KitapNode* curr = head;
    while (curr != nullptr) {         // 1. gecis: kac kitap var say
        boyut++;
        curr = curr->next;
    }
    if (boyut == 0) {
        return nullptr;
    }

    KitapKaydi* dizi = new KitapKaydi[boyut];
    curr = head;
    int i = 0;
    while (curr != nullptr) {         // 2. gecis: verileri diziye kopyala
        dizi[i].id = curr->id;
        dizi[i].baslik = curr->baslik;
        dizi[i].yazar = curr->yazar;
        dizi[i].sayfaSayisi = curr->sayfaSayisi;
        i++;
        curr = curr->next;
    }
    return dizi;
}

// Bir dizinin birebir kopyasini olusturur. Boylece ayni diziyi farkli
// algoritmalarla sirasiz halinden baslayarak adil sekilde karsilastirabiliriz.
KitapKaydi* diziKopyala(const KitapKaydi* kaynak, int boyut) {
    KitapKaydi* kopya = new KitapKaydi[boyut];
    for (int i = 0; i < boyut; i++) {
        kopya[i] = kaynak[i];
    }
    return kopya;
}

// Diziyi ekrana tablo seklinde yazdirir
void diziYazdir(const KitapKaydi* dizi, int boyut, const string& baslik) {
    cout << "\n--- " << baslik << " ---\n";
    for (int i = 0; i < boyut; i++) {
        cout << (i + 1) << ". [ID: " << dizi[i].id << "] " << dizi[i].baslik
             << " | Yazar: " << dizi[i].yazar
             << " | Sayfa: " << dizi[i].sayfaSayisi << "\n";
    }
}

// Dizi sayfa sayisina gore kucukten buyuge sirali mi? (dogrulama icin)
bool sayfaSiraliMi(const KitapKaydi* dizi, int boyut) {
    for (int i = 0; i + 1 < boyut; i++) {
        if (dizi[i].sayfaSayisi > dizi[i + 1].sayfaSayisi) {
            return false;
        }
    }
    return true;
}

// Dizi ID'ye gore kucukten buyuge sirali mi? (dogrulama icin)
bool idSiraliMi(const KitapKaydi* dizi, int boyut) {
    for (int i = 0; i + 1 < boyut; i++) {
        if (dizi[i].id > dizi[i + 1].id) {
            return false;
        }
    }
    return true;
}

// ---------------------------------------------------------------------------
// 1) BUBBLE SORT (sayfa sayisina gore, kucukten buyuge)
// Mantik: Yan yana iki eleman karsilastirilir, soldaki buyukse yer degistirilir.
// Her turda en buyuk eleman sona "kabarcik gibi" yerlesir.
// Zaman karmasikligi: en kotu/ortalama O(n^2), en iyi (zaten sirali) O(n).
// ---------------------------------------------------------------------------
void bubbleSort(KitapKaydi* dizi, int boyut, long& karsilastirma, long& takas) {
    karsilastirma = 0;
    takas = 0;
    for (int tur = 0; tur < boyut - 1; tur++) {
        bool degisti = false;   // Bu turda hic takas olmazsa dizi zaten siralidir
        // Her turda sondaki "tur" kadar eleman yerine oturdu, onlari tekrar gezmeyiz
        for (int j = 0; j < boyut - tur - 1; j++) {
            karsilastirma++;
            if (dizi[j].sayfaSayisi > dizi[j + 1].sayfaSayisi) {
                kayitTakasEt(dizi[j], dizi[j + 1]);
                takas++;
                degisti = true;
            }
        }
        if (!degisti) {
            break;              // Erken cikis: gereksiz turlari engeller
        }
    }
}

// ---------------------------------------------------------------------------
// 2) INSERTION SORT (sayfa sayisina gore, kucukten buyuge)
// Mantik: Dizinin sol tarafi hep sirali tutulur. Siradaki eleman (anahtar),
// sol taraftaki buyuk elemanlar saga kaydirilarak dogru yerine yerlestirilir.
// Zaman karmasikligi: en kotu/ortalama O(n^2), en iyi (zaten sirali) O(n).
// ---------------------------------------------------------------------------
void insertionSort(KitapKaydi* dizi, int boyut, long& karsilastirma, long& kaydirma) {
    karsilastirma = 0;
    kaydirma = 0;
    for (int i = 1; i < boyut; i++) {
        KitapKaydi anahtar = dizi[i];   // Yerlestirilecek eleman
        int j = i - 1;
        while (j >= 0) {
            karsilastirma++;
            if (dizi[j].sayfaSayisi > anahtar.sayfaSayisi) {
                dizi[j + 1] = dizi[j];  // Buyuk elemani bir sag'a kaydir
                kaydirma++;
                j--;
            } else {
                break;                  // Dogru yer bulundu
            }
        }
        dizi[j + 1] = anahtar;          // Anahtari acilan bosluga koy
    }
}

// ---------------------------------------------------------------------------
// 3) QUICK SORT (ID'ye gore, kucukten buyuge)
// Mantik: Bir pivot secilir (burada alt dizinin son elemani). Pivottan kucukler
// sola, buyukler saga toplanir (partition). Sonra sol ve sag parca ayni yontemle
// ozyinelemeli (recursive) siralanir.
// Zaman karmasikligi: ortalama O(n log n), en kotu O(n^2) (dizi zaten sirali iken).
// ---------------------------------------------------------------------------

// Lomuto partition: pivotu (son eleman) dogru yerine oturtur ve o indeksi dondurur
int quickBolumle(KitapKaydi* dizi, int alt, int ust, long& karsilastirma, long& takas) {
    int pivot = dizi[ust].id;
    int i = alt - 1;                    // Pivottan kucuklerin son indeksi
    for (int j = alt; j < ust; j++) {
        karsilastirma++;
        if (dizi[j].id < pivot) {
            i++;
            if (i != j) {               // Ayni elemanla takas sayilmaz
                kayitTakasEt(dizi[i], dizi[j]);
                takas++;
            }
        }
    }
    if (i + 1 != ust) {                 // Pivotu kucuklerin hemen sagina yerlestir
        kayitTakasEt(dizi[i + 1], dizi[ust]);
        takas++;
    }
    return i + 1;
}

void quickSortOzyinelemeli(KitapKaydi* dizi, int alt, int ust, long& karsilastirma, long& takas) {
    if (alt < ust) {                    // Taban durum: tek elemanli veya bos parca zaten sirali
        int pivotIndeksi = quickBolumle(dizi, alt, ust, karsilastirma, takas);
        quickSortOzyinelemeli(dizi, alt, pivotIndeksi - 1, karsilastirma, takas);
        quickSortOzyinelemeli(dizi, pivotIndeksi + 1, ust, karsilastirma, takas);
    }
}

// Disaridan cagrilan sarmalayici fonksiyon
void quickSort(KitapKaydi* dizi, int boyut, long& karsilastirma, long& takas) {
    karsilastirma = 0;
    takas = 0;
    if (boyut > 1) {
        quickSortOzyinelemeli(dizi, 0, boyut - 1, karsilastirma, takas);
    }
}

// ---------------------------------------------------------------------------
// 4) BINARY SEARCH (ID'ye gore SIRALI dizide arama)
// Mantik: Ortadaki elemana bakilir. Aranan kucukse sol yariya, buyukse sag
// yariya gecilir. Her adimda arama alani yariya iner.
// Zaman karmasikligi: O(log n). On kosul: dizi ID'ye gore sirali olmalidir.
// Donus: bulunursa dizideki indeks, bulunamazsa -1. adim: arama adim sayisi.
// ---------------------------------------------------------------------------
int ikiliArama(const KitapKaydi* dizi, int boyut, int arananId, int& adim) {
    adim = 0;
    int sol = 0;
    int sag = boyut - 1;
    while (sol <= sag) {
        adim++;
        int orta = sol + (sag - sol) / 2;   // (sol+sag)/2 yerine tasmayi onleyen bicim
        if (dizi[orta].id == arananId) {
            return orta;
        } else if (dizi[orta].id < arananId) {
            sol = orta + 1;                 // Aranan sag yarida
        } else {
            sag = orta - 1;                 // Aranan sol yarida
        }
    }
    return -1;                              // Bulunamadi
}

// Arama sonucunu ekrana yazar
void aramaSonucunuGoster(const KitapKaydi* dizi, int boyut, int arananId) {
    int adim = 0;
    int indeks = ikiliArama(dizi, boyut, arananId, adim);
    if (indeks >= 0) {
        cout << "[BULUNDU] ID " << arananId << " -> " << dizi[indeks].baslik
             << " (" << dizi[indeks].yazar << ", " << dizi[indeks].sayfaSayisi
             << " sayfa) | Dizi indeksi: " << indeks
             << " | Arama adim sayisi: " << adim << "\n";
    } else {
        cout << "[BULUNAMADI] ID " << arananId << " dizide yok."
             << " | Arama adim sayisi: " << adim << "\n";
    }
}

// ---------------------------------------------------------------------------
// MENU ISLEMLERI
// ---------------------------------------------------------------------------

// Menu 1: Bubble Sort ve Insertion Sort karsilastirmasi (sayfa sayisina gore)
void bubbleVeInsertionKarsilastir(KitapNode* head) {
    int boyut = 0;
    KitapKaydi* asil = listedenDiziyeAktar(head, boyut);
    if (asil == nullptr) {
        cout << "[BILGI] Kitap listesi bos. Siralama yapilamadi.\n";
        return;
    }

    // Iki algoritma da ayni siralanmamis veriden baslasin diye iki kopya kullanilir
    KitapKaydi* bubbleDizi = diziKopyala(asil, boyut);
    KitapKaydi* insertionDizi = diziKopyala(asil, boyut);

    diziYazdir(asil, boyut, "SIRALAMA ONCESI (Bagli listeden aktarilan dizi)");

    long bKarsilastirma, bTakas, iKarsilastirma, iKaydirma;
    bubbleSort(bubbleDizi, boyut, bKarsilastirma, bTakas);
    insertionSort(insertionDizi, boyut, iKarsilastirma, iKaydirma);

    diziYazdir(bubbleDizi, boyut, "BUBBLE SORT SONUCU (Sayfa sayisina gore, kucukten buyuge)");
    cout << "Karsilastirma sayisi: " << bKarsilastirma << " | Takas sayisi: " << bTakas << "\n";
    cout << "Dogrulama: " << (sayfaSiraliMi(bubbleDizi, boyut) ? "Dizi dogru siralandi." : "HATA: dizi sirali degil!") << "\n";

    diziYazdir(insertionDizi, boyut, "INSERTION SORT SONUCU (Sayfa sayisina gore, kucukten buyuge)");
    cout << "Karsilastirma sayisi: " << iKarsilastirma << " | Kaydirma sayisi: " << iKaydirma << "\n";
    cout << "Dogrulama: " << (sayfaSiraliMi(insertionDizi, boyut) ? "Dizi dogru siralandi." : "HATA: dizi sirali degil!") << "\n";

    cout << "\n--- KARSILASTIRMA OZETI (" << boyut << " kitap) ---\n";
    cout << left << setw(16) << "Algoritma" << setw(18) << "Karsilastirma" << "Takas / Kaydirma\n";
    cout << left << setw(16) << "Bubble Sort" << setw(18) << bKarsilastirma << bTakas << " takas\n";
    cout << left << setw(16) << "Insertion Sort" << setw(18) << iKarsilastirma << iKaydirma << " kaydirma\n";

    delete[] asil;
    delete[] bubbleDizi;
    delete[] insertionDizi;
}

// Menu 2: Quick Sort (ID'ye gore) sonra kullanicinin girdigi ID icin Binary Search
void quickSortVeIkiliArama(KitapNode* head) {
    int boyut = 0;
    KitapKaydi* dizi = listedenDiziyeAktar(head, boyut);
    if (dizi == nullptr) {
        cout << "[BILGI] Kitap listesi bos. Siralama ve arama yapilamadi.\n";
        return;
    }

    diziYazdir(dizi, boyut, "SIRALAMA ONCESI (Bagli listeden aktarilan dizi)");

    long karsilastirma, takas;
    quickSort(dizi, boyut, karsilastirma, takas);

    diziYazdir(dizi, boyut, "QUICK SORT SONUCU (ID'ye gore, kucukten buyuge)");
    cout << "Karsilastirma sayisi: " << karsilastirma << " | Takas sayisi: " << takas << "\n";
    cout << "Dogrulama: " << (idSiraliMi(dizi, boyut) ? "Dizi dogru siralandi." : "HATA: dizi sirali degil!") << "\n";

    // Dizi artik ID'ye gore sirali oldugu icin Binary Search kullanilabilir
    cout << "\n--- BINARY SEARCH (ID ile ikili arama) ---\n";
    int devam = 1;
    while (devam == 1) {
        int arananId = tamSayiOku("Aranacak Kitap ID: ");
        aramaSonucunuGoster(dizi, boyut, arananId);
        devam = tamSayiOku("Baska ID aramak icin 1, donmek icin 0 giriniz: ");
    }

    delete[] dizi;
}

// Menu 3: Otomatik test. Hem bulunan hem bulunamayan ID ile Binary Search dener.
void ikiliAramaOtomatikTest(KitapNode* head) {
    int boyut = 0;
    KitapKaydi* dizi = listedenDiziyeAktar(head, boyut);
    if (dizi == nullptr) {
        cout << "[BILGI] Kitap listesi bos. Test yapilamadi.\n";
        return;
    }

    long karsilastirma, takas;
    quickSort(dizi, boyut, karsilastirma, takas);   // Binary Search icin once ID'ye gore sirala
    diziYazdir(dizi, boyut, "ID'ye gore sirali dizi (Quick Sort ile hazirlandi)");

    cout << "\n--- OTOMATIK TEST ---\n";
    cout << "Test 1: Dizinin ilk elemani (bulunmali)\n";
    aramaSonucunuGoster(dizi, boyut, dizi[0].id);
    cout << "Test 2: Dizinin ortadaki elemani (bulunmali)\n";
    aramaSonucunuGoster(dizi, boyut, dizi[boyut / 2].id);
    cout << "Test 3: Dizinin son elemani (bulunmali)\n";
    aramaSonucunuGoster(dizi, boyut, dizi[boyut - 1].id);
    cout << "Test 4: Dizide olmayan buyuk bir ID (bulunamamali)\n";
    aramaSonucunuGoster(dizi, boyut, dizi[boyut - 1].id + 1000);
    cout << "Test 5: Dizide olmayan kucuk bir ID (bulunamamali)\n";
    aramaSonucunuGoster(dizi, boyut, dizi[0].id - 1);

    delete[] dizi;
}

// Modul 3 alt menusu. Ana programdan modul3MenuCalistir(modul1.kitapHead) ile cagrilir.
void modul3MenuCalistir(KitapNode* kitapHead) {
    int secim = -1;
    do {
        cout << "\n======================================================\n";
        cout << "[MODUL 3: SIRALAMA VE ARAMA ALGORITMALARI]\n";
        cout << "1. Bubble Sort vs Insertion Sort (Sayfa Sayisina Gore Karsilastirma)\n";
        cout << "2. Quick Sort (ID'ye Gore) ve Binary Search (Ikili Arama)\n";
        cout << "3. Binary Search Otomatik Test (Bulunan ve Bulunamayan ID)\n";
        cout << "0. Ana Menuye Don\n";
        cout << "======================================================\n";
        secim = tamSayiOku("Alt Seciminiz: ");

        if (secim == 1) {
            bubbleVeInsertionKarsilastir(kitapHead);
        } else if (secim == 2) {
            quickSortVeIkiliArama(kitapHead);
        } else if (secim == 3) {
            ikiliAramaOtomatikTest(kitapHead);
        } else if (secim == 0) {
            cout << "[BILGI] Ana menuye donuluyor...\n";
        } else {
            cout << "[HATA] Gecersiz secim. Lutfen 0-3 arasinda bir deger giriniz.\n";
        }
    } while (secim != 0);
}

#endif
