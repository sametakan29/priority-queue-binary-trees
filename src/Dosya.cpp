/**
 * @file        Dosya.cpp
 * @description
 *              Dosya okuma ve listeye aktarma işlemlerinin gerçekleştirildiği kaynak dosyasıdır.

 * @assignment  Proje-2
 * @date        13.12.2025
 * @author      Abdülsamet AKAN
 */
#include "Dosya.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

void Dosya::dosyadanOku(List &kuyrukListesi)
{
    // dosya açıldı mı sorun oldu mu bakılacak
    const string dosyaAdi = "Data.txt";
    ifstream dosya(dosyaAdi);
    if (!dosya.is_open())
    {
        cerr << dosyaAdi << " dosyası açılamadı!" << endl;
        return;
    }
    // her 6 satırda 1 kuyruk her 6 kuyrukta 1 list oluşacak
    Kuyruk *aktifKuyruk = nullptr;
    int kuyrukNodeSayisi = 0;
    string satir;

    while (getline(dosya, satir))
    {
        if (satir.empty())
            continue;
        if (kuyrukNodeSayisi == 0) // kuyruğun nodeu yoksa olştur
        {
            aktifKuyruk = new Kuyruk();
        }
        Agac *agac = new Agac(); // ağaç olşacak doldurulacak
        istringstream iss(satir);
        int deger;
        while (iss >> deger)
        {
            agac->ekle(deger);
        }
        aktifKuyruk->ekle(agac);
        kuyrukNodeSayisi++;
        if (kuyrukNodeSayisi == 6) // 6 adet(ağaç)kuyruk nodeu olduysa
        {
            kuyrukListesi.ekle(aktifKuyruk);
            aktifKuyruk = nullptr;
            kuyrukNodeSayisi = 0;
        }
    }
    // Son kalan kuyruk 6 dan azsa ekle
    if (kuyrukNodeSayisi > 0 && aktifKuyruk != nullptr)
    {
        kuyrukListesi.ekle(aktifKuyruk);
    }
    dosya.close();

    system("cls");
    cout << "Tur: 0" << endl;
    kuyrukListesi.yazdir(); // bütün listi yazdır
}