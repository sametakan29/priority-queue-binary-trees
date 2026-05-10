/**
 * @file        Kuyruk.cpp
 * @description
 *              Kuyruk veri yapısının işlevlerinin,başka kuyruğa dağıtma ve öncelik yönetiminin gerçekleştirildiği kaynak dosyasıdır.

 * @assignment  Proje-2
 * @date        13.12.2025
 * @author      Abdülsamet AKAN
 */
#include "Kuyruk.hpp"
#include <iostream>

Kuyruk::Node::Node(Agac *a, int onc)
{
    agac = a;
    oncelik = onc;
    sonraki = nullptr;
} // her bir node içinde bir ağaç ve ağacın önceliğini tutuyor

Kuyruk::Kuyruk()
{
    bas = nullptr;
    son = nullptr;
    dugumsayisi = 0;
}
Kuyruk::~Kuyruk()
{
    // Önce ağaç nesnelerini sil
    while (!bosMu())
    {
        Agac *agac = cikarFifo();
        delete agac; // Agac destructor'ı düğümlerini de silecek
    }
}

bool Kuyruk::bosMu() const
{
    return bas == nullptr;
}

bool Kuyruk::doluMu() const
{
    return dugumsayisi == 6;
}

void Kuyruk::ekle(Agac *agac)
{
    // Max 6 düğüm kontrolü - dolu ise sessizce dön
    if (dugumsayisi == 6)
        throw "max 6 dugum(ekle())!";

    if (agac == nullptr)
        throw "Agac nullptr olamaz!";

    // Öncelik = ağaç yüksekliği
    int oncelik = agac->yukseklik();

    Node *yeni = new Node(agac, oncelik);

    if (bosMu())
    {
        bas = yeni;
        son = yeni;
    }
    else
    {
        // Sona ekle (Fifo için)
        son->sonraki = yeni;
        son = yeni;
    }
    dugumsayisi++;
}

Agac *Kuyruk::cikarFifo()
{
    if (bosMu())
        throw "Kuyruk bostur!(cikarFifo())";

    Node *temp = bas;       // bası tut
    Agac *agac = bas->agac; // bas icindeki agacı ptra ata
    bas = bas->sonraki;     // Bası ilerlet

    if (bas == nullptr) // 1 eleman varken bas son elemanı gosterirse ve sonraki denirse null gosterecek ve!
        son = nullptr;  // son olanda o elemanı gosterirken yine aynı elemanı gosterecek eleman kalmamasına ragmen!! dangling olacaktı

    dugumsayisi--;
    delete temp; // tmpnin gosterdigi nodeu sil!!
    return agac; // agaci don
}

Agac *Kuyruk::enOncelikliAgacBul() const
{
    if (bosMu())
        throw "Kuyruk bostur!(enOncelikliAgacBul())";

    Node *current = bas;
    Node *enOncelikli = bas;
    int enOncelikliAgacYukseklik = enOncelikli->agac->yukseklik(); // bastakini al önce
    // Tüm düğümleri gezarak en yüksek yüksekliğe sahip ağacı bul
    while (current != nullptr)
    {
        // Güncel yükseklik hesapla en önce baştaki kuyruk
        int currentYukseklik = current->agac->yukseklik();

        if (currentYukseklik > enOncelikliAgacYukseklik)
        { // ilk buldugu en oncelikli agaci bulacak
            enOncelikli = current;
            enOncelikliAgacYukseklik = currentYukseklik;
        } // bulamazsa dewam
        current = current->sonraki;
    }

    return enOncelikli->agac; // agac ptrını dondur
}

void Kuyruk::yazdir() const
{
    if (bosMu()) // sıkıntı kardesim yaw
    {
        std::cout << "_ "; // Boş kuyruk _ gösterir
        return;
    }

    // En öncelikli ağacı bul (en yüksek yüksekliğe sahip olan)
    Agac *enOncelikliAgac = enOncelikliAgacBul();
    int enOncelikliKok = enOncelikliAgac->kokDegeri();

    // fifoya göre ilk çıkacak ağaç (bas)
    int fifoKok = bas->agac->kokDegeri();

    // Temsil eden sayı = FIFO'ya göre ilk çıkacak ağacın root / en öncelikli ağacın root
    int temsil = 0;
    if (enOncelikliKok != 0) // temsil eden default 0 olacak 0la falan uğraşma:D
    {
        temsil = fifoKok / enOncelikliKok;
    }
    std::cout << temsil << " ";
}

void Kuyruk::dagitBaskaKuyruga(Agac *kaynak, Kuyruk *hedefKuyruk)
{
    if (kaynak == nullptr || hedefKuyruk == nullptr || hedefKuyruk->bosMu() || kaynak->root == nullptr)
        return;

    // Hedef kuyruğun ağaçlarına circular şekilde düğüm dağıt
    Node *current = hedefKuyruk->bas;

    // ağacın düğümü postorder sırayla kopar ve hedef kuyruğun ağaçlarına ekle
    while (kaynak->root != nullptr)
    {
        Agac::Node *dugum = kaynak->postorderBirDugumKopar();
        if (dugum == nullptr)
            continue; // nullptr ise sonraki iterasyona geç

        // Mevcut ağaca düğümü ekle (adres ile)
        current->agac->root = current->agac->ekleNode(current->agac->root, dugum);

        // Sonraki ağaca geç (circular)
        current = current->sonraki;
        if (current == nullptr)         // eğer sondaki kuyruksa nullptr gösterir bu kuyruk
            current = hedefKuyruk->bas; // Başa dön
    }

    // Kaynak ağacın root'unu nullptr yap
    kaynak->root = nullptr;
}