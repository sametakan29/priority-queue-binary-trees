/**
 * @file        Main.cpp
 * @description
 *              Programın başlangıç noktasıdır. Dosyadan okuma, tur işlemleri ve ana kontrol akışı burada gerçekleştirilir.

 * @assignment  Proje-2
 * @date        13.12.2025
 * @author      Abdülsamet AKAN
 */
#include "Agac.hpp"
#include "Kuyruk.hpp"
#include "List.hpp"
#include "Dosya.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
using namespace std;

int main()
{
    List kuyrukListesi;

    // Dosyadan ağaçları ve kuyruğu oku
    Dosya::dosyadanOku(kuyrukListesi); // Ekranı temizle ve ilk durumu göster

    // Dosya okuma aşaması bittikten sonra tur sistemi başlasın
    int turSayisi = 0;

    cout << "tur sayisi gir: ";
    cin >> turSayisi;

    if (turSayisi <= 0)
    {
        cout << "Gecersiz tur sayisi!" << endl;
        return 1;
    }

    // Turları çalıştır
    int islemSayaci = 0;                                 // Her işlem için sayaç (tek/çift belirleme için)
    int blokBaslangic = 1;                               // 6 blok(sütun) yazılacak
    int blokBoyut = 6;                                   // BAKILACAK YENİDEN BLOK İSLEMLERİNE
    int toplamNodeSayisi = kuyrukListesi.kuyrukSayisi(); // Toplam list node sayısı

    for (int tur = 1; tur <= turSayisi; tur++)
    {
        islemSayaci = 0;   // Her tur başında sıfırla
        blokBaslangic = 1; // Her tur başında blok başlangıcı 1 olmalı
        int gezilenNodeSayisi = 0;
        while (gezilenNodeSayisi < toplamNodeSayisi) // Tüm nodeları zigzag sırasına göre gez
        {
            // İleri kısım
            for (int i = 0; i < blokBoyut && gezilenNodeSayisi < toplamNodeSayisi; i++)
            {
                int gercekNode = blokBaslangic + i;
                int mevcutNode = gercekNode;
                if (mevcutNode > toplamNodeSayisi)
                    break;

                int mevcutIndex = mevcutNode - 1;
                Kuyruk *aktifKuyruk = kuyrukListesi.kuyrukAlCircular(mevcutIndex);
                if (aktifKuyruk == nullptr || aktifKuyruk->bosMu())
                    continue;
                islemSayaci++;

                gezilenNodeSayisi++;
                int gercekHedef;

                // sonradan eklene
                if (mevcutNode == toplamNodeSayisi)
                {                    // SON KUYRUKSA
                    gercekHedef = 1; // İlk kuyruğa git
                } // sonradan ekleenn
                else if (i < blokBoyut - 1)
                {
                    gercekHedef = gercekNode + 1; // Eğer bloğun ortasındaysa bir sonraki kuyruk 2->3
                }
                else // sonundaysa 6->12ye gidecek karşı ucuna gidecek
                {
                    gercekHedef = blokBaslangic + blokBoyut * 2 - 1; // 1+6*2-1
                }
                int hedefNode = gercekHedef;
                if (hedefNode > toplamNodeSayisi)
                    hedefNode = ((hedefNode - 1) % toplamNodeSayisi) + 1;

                int hedefIndex = hedefNode - 1;

                Kuyruk *hedefKuyruk = kuyrukListesi.kuyrukAlCircular(hedefIndex);
                if (islemSayaci % 2 == 1)
                {
                    Agac *cikarilan = aktifKuyruk->cikarFifo();

                    if (hedefKuyruk != nullptr)
                    {
                        aktifKuyruk->dagitBaskaKuyruga(cikarilan, hedefKuyruk);
                    }
                }
                else
                {
                    Agac *enOncelikliAgac = aktifKuyruk->enOncelikliAgacBul();

                    if (hedefKuyruk != nullptr)
                    {
                        aktifKuyruk->dagitBaskaKuyruga(enOncelikliAgac, hedefKuyruk);
                    }
                }
            }
            // Geri kısım
            for (int i = blokBoyut * 2; i > blokBoyut && gezilenNodeSayisi < toplamNodeSayisi; i--)
            {
                int gercekNode = blokBaslangic + i - 1;
                int mevcutNode = gercekNode;
                if (mevcutNode > toplamNodeSayisi)
                    break;

                int mevcutIndex = mevcutNode - 1;
                Kuyruk *aktifKuyruk = kuyrukListesi.kuyrukAlCircular(mevcutIndex);
                if (aktifKuyruk == nullptr || aktifKuyruk->bosMu())
                    continue;
                islemSayaci++;

                gezilenNodeSayisi++;
                int gercekHedef;

                // sonradan eklene
                if (mevcutNode == toplamNodeSayisi)
                {                    // SON KUYRUKSA
                    gercekHedef = 1; // İlk kuyruğa git
                } // sonradan ekleenn
                else if (i > blokBoyut + 1) // ortadaysa geriye doğru 12 11 10
                {
                    gercekHedef = gercekNode - 1;
                }
                else // başındaysa 7->13 olur
                {
                    gercekHedef = blokBaslangic + blokBoyut * 2;
                }
                int hedefNode = gercekHedef;
                if (hedefNode > toplamNodeSayisi)
                    hedefNode = ((hedefNode - 1) % toplamNodeSayisi) + 1;

                int hedefIndex = hedefNode - 1;
                Kuyruk *hedefKuyruk = kuyrukListesi.kuyrukAlCircular(hedefIndex);
                if (islemSayaci % 2 == 1)
                {
                    Agac *cikarilan = aktifKuyruk->cikarFifo();

                    if (hedefKuyruk != nullptr)
                    {
                        aktifKuyruk->dagitBaskaKuyruga(cikarilan, hedefKuyruk);
                    }
                }
                else
                {
                    Agac *enOncelikliAgac = aktifKuyruk->enOncelikliAgacBul();

                    if (hedefKuyruk != nullptr)
                    {
                        aktifKuyruk->dagitBaskaKuyruga(enOncelikliAgac, hedefKuyruk);
                    }
                }
            }
            blokBaslangic += blokBoyut * 2;
        }

        // Her turdan sonra ekranı temizle ve güncellenmiş durumu göster
        system("cls"); // Windows için ekran temizleme
        cout << tur << ".tur" << endl;
        kuyrukListesi.yazdir();
    }

    cout << "Program bitti." << endl;
    return 0;
}