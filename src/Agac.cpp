/**
 * @file        Agac.cpp
 * @description
 *              Ağaçlar ve düğümleriyle ilgili temel işlemler yapıldı
 *              kuyruk friend tanımlandı private olan üyelere erişmek için

 * @assignment  Proje-2
 * @date        13.12.2025
 * @author      Abdülsamet AKAN
 */
#include "Agac.hpp"
#include <iostream>
using namespace std;
Agac::Node::Node(int val)
{
    data = val;
    sol = nullptr;
    sag = nullptr;
}
Agac::Agac()
{
    root = nullptr; // ağaç oluşurken önce kökümüz nullptr göstersin
}
Agac::~Agac()
{
    temizle(); // ağacın tüm düğümlerini temizle
}

void Agac::silTumDugumler(Node *node)
{
    if (node == nullptr)
        return;
    silTumDugumler(node->sol);
    silTumDugumler(node->sag);
    delete node;
}

void Agac::temizle()
{
    silTumDugumler(root); // roottan başlayarak recursive tüm düğümleri sil
    root = nullptr;
}

Agac::Node *Agac::ekle(Node *node, int val)
{ // node ekleme fonknu priv olması daha iyi kullanıcnn nasıl eklendıgını bilms gerek yok
    if (node == nullptr)
        return new Node(val); // hiç node yoksa yeni gelen node ve valuesi
    if (val <= node->data)
        node->sol = ekle(node->sol, val); // eklenen düğüm küçük/eşitse sola ekleencek!!!
    else
        node->sag = ekle(node->sag, val); // yeni düğüm büyükse sağa ekle
    return node;
}
void Agac::ekle(int val) // agaca node ekleme fonknu(agca eklnck sayıyı aldı)
{
    root = ekle(root, val); // ağaç oluşturduktan sonra ilk eklenecek değer root olack!!
}

int Agac::yukseklik(Node *node) const
{ // yukseklik hesaplamasını kullanıcının bilmesine gerek yok priv
    if (node == nullptr)
        return -1; // agac bossa yuksklik -1 kabul et
    int solYukseklik = yukseklik(node->sol);
    int sagYukseklik = yukseklik(node->sag);
    return 1 + (solYukseklik > sagYukseklik ? solYukseklik : sagYukseklik); // agacın yuksekligi max olandır
}
int Agac::yukseklik() const
{
    return yukseklik(root); // Agacin yuksekligini dondur
}

int Agac::kokDegeri() const
{
    if (root == nullptr)
        return -1;
    return root->data; // bos degilse rootun datasıdır
}

// node taşıma işlemi
Agac::Node *Agac::ekleNode(Node *node, Node *yeniNode)
{
    if (yeniNode == nullptr)
        return node;

    if (node == nullptr)
        return yeniNode;

    if (yeniNode->data <= node->data) // küçük eşitse! sola
        node->sol = ekleNode(node->sol, yeniNode);
    else
        node->sag = ekleNode(node->sag, yeniNode);

    return node; // node ptrını doner guncll agacın kokunu doner
}

//*& sayesinde fonksiyon çağrıldıkça ağaç güncellenir ve bir önceki koparılan düğüm artık ağaçta bulunmaz
Agac::Node *Agac::postorderKopar(Node *&node)
{
    if (node == nullptr)
        return nullptr;

    // Önce sol alt ağaçtan kopar
    Node *kopan = postorderKopar(node->sol);
    if (kopan != nullptr)
        return kopan;

    // Sonra sağ alt ağaçtan kopar
    kopan = postorderKopar(node->sag);
    if (kopan != nullptr)
        return kopan;

    // Sol ve sağ boş, bu düğümü kopar
    kopan = node;
    node = nullptr; // Bu satır node'u nullptr yapar (referans üzerinden root güncellenir)
    kopan->sol = nullptr;
    kopan->sag = nullptr;
    return kopan;
}

Agac::Node *Agac::postorderBirDugumKopar()
{
    // Her çağrıda postorder'da bir sonraki düğümü kopar
    // root nullptr olana kadar devam edebilir
    if (root == nullptr)
        return nullptr;

    return postorderKopar(root);
}