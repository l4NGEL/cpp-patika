#pragma once

#include <cstddef>
#include <stdexcept>
#include <unordered_map>
#include <vector>

#include "kutu.hpp"

enum class IzDurumu { Yeni, Onayli, Kayip };

struct Iz {
    int id = 0;
    Kutu kutu;
    int yas = 1;      // kaç karedir var (eklendiği kare dahil)
    int isabet = 1;   // toplam kaç kez tespitle eşleşti
    int kayip = 0;    // art arda kaç karedir eşleşmedi
    IzDurumu durum = IzDurumu::Yeni;
};

class IzDeposu {
public:
    // onay_isabet: Yeni bir iz kaç isabette Onayli olur. max_kayip: Onayli/Kayip iz kaç kare kaçırılabilir.
    IzDeposu(int onay_isabet, int max_kayip) : onay_isabet_(onay_isabet), max_kayip_(max_kayip) {}

    // Yeni iz ekler; kimlikler 1'den başlar ve hiç tekrar kullanılmaz. isabet = 1, yas = 1, kayip = 0.
    // Durum: isabet >= onay_isabet ise Onayli, değilse Yeni. Kimliği döndürür.
    int ekle(const Kutu& k);

    // id'li iz bu karede bir tespitle eşleşti: kutu = k, yas++, isabet++, kayip = 0.
    // Yeni iken isabet >= onay_isabet olursa Onayli; Kayip ise tekrar Onayli. id yoksa std::out_of_range.
    void isabet(int id, const Kutu& k);

    // id'li iz bu karede eşleşmedi: yas++, kayip++. Onayli ise Kayip olur. id yoksa std::out_of_range.
    void kacirdi(int id);

    // Siler: (Yeni ve kayip > 0) ya da (kayip > max_kayip). Kaç iz silindiğini döndürür.
    int temizle();

    // id'li iz; yoksa nullptr. (Depoyu değiştirmez.)
    const Iz* bul(int id) const;

    // Onayli durumdaki izlerin kimlikleri, küçükten büyüğe.
    std::vector<int> onayli_idler() const;

    std::size_t boyut() const { return izler_.size(); }  // hazır

private:
    std::unordered_map<int, Iz> izler_;
    int sonraki_id_ = 1;
    int onay_isabet_;
    int max_kayip_;
};
