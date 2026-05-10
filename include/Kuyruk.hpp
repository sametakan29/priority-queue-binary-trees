/**
 * @file        Kuyruk.hpp
 * @description
 *              Ağaçları öncelik sırasına görede tutan kuyruk veri yapısını tanımlayan sınıf başlığıdır.

 * @assignment  Proje-2
 * @date        13.12.2025
 * @author      Abdülsamet AKAN
 */
#ifndef KUYRUK_HPP
#define KUYRUK_HPP

#include "Agac.hpp"

class Kuyruk
{
private:
    class Node
    {
    public:
        Agac *agac;  // agac isimli Agac pointerı
        int oncelik; // öncelik değeri (ağaç yüksekliği)
        Node *sonraki;

        Node(Agac *a, int onc);
    };
    Node *bas;       // baştan çıkarmak için
    Node *son;       // sona hızlıca eklemek için
    int dugumsayisi; // toplam düğüm sayısı

public:
    Kuyruk();
    ~Kuyruk();
    // not: const sadece okurkene iyidir
    void ekle(Agac *agac);                                     // sona düğüm(ağaç) ekle (max 6)
    Agac *cikarFifo();                                         // Baştan ağaç çıkar (FIFO)
    Agac *enOncelikliAgacBul() const;                          // En yüksek öncelikli ağacın adresini bul(ve derefernce et)
    bool bosMu() const;                                        // Kuyruk boş mu?
    bool doluMu() const;                                       // Kuyruk dolu mu? (6 düğüm)
    void yazdir() const;                                       // Kuyruk düğümlerini yazdır
    void dagitBaskaKuyruga(Agac *kaynak, Kuyruk *hedefKuyruk); // Kaynak ağacın düğümlerini hedef kuyruğun ağaçlarına dağıt
};
#endif