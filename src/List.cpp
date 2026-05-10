/**
 * @file        List.cpp
 * @description
 *              Birden fazla kuyruğu bağlı liste olarak yöneten ve ekleme, koparma, yazdırma işlemlerini içeren dosyadır.

 * @assignment  Proje-2
 * @date        13.12.2025
 * @author      Abdülsamet AKAN
 */
#include "List.hpp"
#include <iostream>
using namespace std;
List::Node::Node(Kuyruk *k)
{
    kuyruk = k; // kuyruk ptrını alır her bir list nodu
    sonraki = nullptr;
}

List::List()
{
    head = nullptr;
}

List::~List()
{
    // Önce kuyruk nesnelerini sil
    while (!bosMu())
    {
        Kuyruk *kuyruk = ListilkKuyruguKoparDon(); // gelen her birini sil!!!
        delete kuyruk;                             // Kuyruk destructor'ı ağaçları da silecek
    }
}

bool List::bosMu() const
{
    return head == nullptr; // head null gosterirse true don
}

int List::kuyrukSayisi() const // list nodelerini tek tek git
{
    int sayac = 0;
    Node *current = head;
    while (current != nullptr)
    {
        sayac++;
        current = current->sonraki;
    }
    return sayac;
}

void List::yazdir() const
{
    if (bosMu())
    {
        cout << "Liste bostur!" << endl;
        return;
    }

    Node *current = head;
    int sayac = 0;

    while (current != nullptr)
    {
        current->kuyruk->yazdir(); // listin her nodesi icindeki kuyrugun icindeki kuyruk nodelerini yazdir
        sayac++;

        // Her 6 kuyrukta bir satır sonu
        if (sayac % 6 == 0)
        {
            cout << endl;
        }

        current = current->sonraki; // list nodesini birer ilerlet
    }
    // Eğer son satır 6'ya tamamlanmadıysa satır sonu ekle ve bit
    if (sayac % 6 != 0)
    {
        cout << endl;
    }
}

void List::ekle(Kuyruk *kuyruk) // liste param olrk gelen kuyrukları node olarak ekle
{
    if (kuyruk == nullptr)
        throw "Kuyruk nullptr olamaz!";

    Node *yeni = new Node(kuyruk); // yeni node oluştur ve yeni ptrı ile göster

    if (bosMu())
    {
        head = yeni; // list boşsa head yeni eklenen nodeu gostercek
    }
    else // en sona bir list nodeu ekler araya falan gerek yok ilk oluşurken bu yeter
    {
        Node *current = head;               // curr ptrı headi gostersin
        while (current->sonraki != nullptr) // curr sonrk null gost kadar git
        {
            current = current->sonraki;
        }
        current->sonraki = yeni; // en sone yeni nodeu ekle
    }
}

Kuyruk *List::ListilkKuyruguKoparDon()
{
    if (bosMu())
        throw "Liste bostur!";

    Node *temp = head;             // headi tut
    Kuyruk *kuyruk = head->kuyruk; // headin içindeki kuyruğu tut
    head = head->sonraki;          // headi ilerlet(ilk node silinir)
    delete temp;                   // Eski headi sil
    return kuyruk;                 // eski headdeki kuyruğu döndür
}

Kuyruk *List::kuyrukAl(int index)
{ // belirtilen indexteki kuyrğun ptrını doner
    Node *current = head;
    int sayac = 0;
    while (current != nullptr)
    {
        if (sayac == index) // headden sona kadar giderken kacinci diye tut ve node ıcındeki kuyrugu don
            return current->kuyruk;
        sayac++;
        current = current->sonraki;
    }
    return nullptr; // list bossa
}
Kuyruk *List::kuyrukAlCircular(int index)
{
    int toplam = kuyrukSayisi(); // list node sayisii
    if (toplam == 0)
        return nullptr;

    // Indexi sınırlar içine al (circular)
    index = index % toplam; // 10 list dugumu varken 15inciyi istersen 5inciyi verir
    if (index < 0)          // index - ise toplamli halini verir
        index += toplam;

    return kuyrukAl(index); // o indexteki kuyrugu don
}