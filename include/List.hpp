/**
 * @file        List.hpp
 * @description
 *              Kuyrukları tutan ve yöneten bağlı liste veri yapısını tanımlayan sınıf başlığıdır.

 * @assignment  Proje-2
 * @date        13.12.2025
 * @author      Abdülsamet AKAN
 */
#ifndef LIST_HPP
#define LIST_HPP

#include "Kuyruk.hpp"

class List
{
private:
    class Node // listin nodeu
    {
    public:
        Kuyruk *kuyruk;
        Node *sonraki;

        Node(Kuyruk *k); // node içine kuyruk al
    };

    Node *head; // listi gösteren head

public:
    List();
    ~List();

    void ekle(Kuyruk *kuyruk);           // Yeni kuyruk ekle(sona ekler sadece dosyayı okurken lazım)
    Kuyruk *ListilkKuyruguKoparDon();    // İlk kuyruğu al ve sil
    Kuyruk *kuyrukAl(int index);         // İndeksteki kuyruğu al (silmeden)
    bool bosMu() const;                  // Liste boş mu?
    int kuyrukSayisi() const;            // herbir Kuyruktaki kuyruk node sayisi
    void yazdir() const;                 // Listi gezerek list içindeki tüm kuyrukları yazdır
    Kuyruk *kuyrukAlCircular(int index); //???
};

#endif