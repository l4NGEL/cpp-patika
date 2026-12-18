#pragma once

#include <condition_variable>
#include <mutex>
#include <queue>
#include <vector>

#include <Eigen/Dense>

// FİNAL PROVASI: bu dosyadaki her şeyi daha önce yazdın. Bu sefer eski ödevlere BAKMADAN, süre tutarak yaz.

// ---- 1. IoU (Ödev 03) ----------------------------------------------------------------------
struct Kutu {
    double x, y, w, h;  // sol üst köşe + boyut
};
double iou(const Kutu& a, const Kutu& b);

// ---- 2. NMS (Ödev 10) ----------------------------------------------------------------------
struct Tespit {
    Kutu kutu;
    double skor;
};
// Tutulan tespitlerin indeksleri, skora göre azalan sırada. IoU > esik olan daha düşük skorlular atılır.
std::vector<int> nms(const std::vector<Tespit>& tespitler, double esik);

// ---- 3. Kalman: 1B sabit hız, durum [konum, hız] (Ödev 14–15) -------------------------------
//  F = [[1, dt], [0, 1]]      H = [1, 0]
//  Q = q · [[dt⁴/4, dt³/2], [dt³/2, dt²]]      R = r
class Kalman {
public:
    Kalman(double dt, double q, double r);
    void baslat(double konum, double varyans);  // x = [konum, 0], P = diag(varyans, varyans)
    void tahmin();
    void guncelle(double z);                    // P'yi Joseph biçimiyle güncelle
    double konum() const { return x_(0); }
    double hiz() const { return x_(1); }
    const Eigen::Matrix2d& P() const { return P_; }

private:
    Eigen::Matrix2d F_, Q_, P_;
    Eigen::RowVector2d H_;
    double R_;
    Eigen::Vector2d x_;
};

// ---- 4. Thread güvenli kuyruk (Ödev 23) ----------------------------------------------------
class IntKuyruk {
public:
    void koy(int deger);
    bool al(int& cikti);  // boşsa bekle; kapalı ve boşsa false
    void kapat();

private:
    std::mutex m_;
    std::condition_variable cv_;
    std::queue<int> q_;
    bool kapali_ = false;
};
