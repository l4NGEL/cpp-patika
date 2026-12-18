#pragma once

// Sol üst köşe (x, y), genişlik w, yükseklik h. Görüntüde y aşağı doğru büyür.
struct Kutu {
    double x, y, w, h;
};

double alan(const Kutu& k);                         // w veya h negatifse 0
double kesisim_alani(const Kutu& a, const Kutu& b); // örtüşme yoksa 0
double iou(const Kutu& a, const Kutu& b);           // birleşim 0 ise 0
double merkez_x(const Kutu& k);
double merkez_y(const Kutu& k);
