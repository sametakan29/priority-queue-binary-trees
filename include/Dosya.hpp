/**
 * @file        Dosya.hpp
 * @description
 *              Dosya işlemlerini ve veri okuma fonksiyonunu içeren sınıf başlığıdır.

 * @assignment  Proje-2
 * @date        13.12.2025
 * @author      Abdülsamet AKAN
 */
#ifndef DOSYA_HPP
#define DOSYA_HPP

#include "Agac.hpp"
#include "Kuyruk.hpp"
#include "List.hpp"

class Dosya
{
public:
    static void dosyadanOku(List &kuyrukListesi);
};

#endif