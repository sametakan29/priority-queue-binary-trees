/**
 * @file        Agac.hpp
 * @description
 *              İkili ağaç yapısı ve temel ağaç işlemlerini tanımlayan sınıf başlığıdır.

 * @assignment  Proje-2
 * @date        13.12.2025
 * @author      Abdülsamet AKAN
 */
#ifndef AGAC_HPP
#define AGAC_HPP

class Kuyruk; // dümenden tanımlama

class Agac
{
    friend class Kuyruk; // Kuyruk sınıfı private üyelere erişebilir

private:
    class Node
    {
    public:
        int data; // ağaç nodeunun tuttuğu sayı
        Node *sol;
        Node *sag;

        Node(int val); // Ağaç Node kurucu fonks
    };
    // temel islevler(taşıma yok)
    Node *root;                      // ağacın kökünü gösteren ptr
    int yukseklik(Node *node) const; // node yuksekligi
    Node *ekle(Node *node, int val); // dosyadan okurken ağaca node eklendigi
    void silTumDugumler(Node *node); // tüm düğümleri recursive sil
    // taşıma işlemi:
    Node *ekleNode(Node *node, Node *yeniNode); // mevcut düğümü adresiyle diğer ağaca ekler
    Node *postorderKopar(Node *&node);          // Postorder'da bir sonraki düğümü kopar

public:
    // kullanıcıya sunulan içeriğini bilmediği şeyler
    Agac();
    ~Agac();
    void ekle(int val);    // agaca dugumleri ekle
    int yukseklik() const; // agacın yuksekligi!!
    int kokDegeri() const; // agacın kok degeri!
    void temizle();        // root'u nullptr yap (düğümler taşındıysa kullan)

    Node *postorderBirDugumKopar(); // Postorder sırayla bir düğüm kopar ve döndür
};
#endif