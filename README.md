# Algoritma-ve-Programlama-Proje
# Malzeme Bilimi ve Isıl Deney Simülasyon Sistemi

**Bursa Teknik Üniversitesi — Mühendislik ve Doğa Bilimleri Fakültesi**  
**Bilgisayar Mühendisliği Bölümü | Algoritmalar ve Programlama Proje Ödevi (2026–2027 Güz Dönemi)**

Bu proje; bir malzeme mühendisinin laboratuvar ortamında 8 farklı mühendislik malzemesi üzerinde gerçekleştirdiği 9 temel ısıl deneyi taklit eden, standart C diliyle geliştirilmiş konsol tabanlı bir simülasyon uygulamasıdır.

---

## Proje Bilgileri

* **Geliştirici:** Almina Yanar
* **Öğrenci No:** 25360859069
* **Şube:** 1
* **Çalışma Şekli:** Bireysel
* **Programlama Dili ve Standardı:** C (C17 standardı, harici kütüphane bağımlılığı yoktur)
* **Test ve Derleme Ortamı:** Visual Studio Code (macOS — Apple clang 17.0.0)

---

## Özellikler ve Teknik Mimari

Uygulama, proje yönergesindeki fonksiyonel ve bellek yönetimi kurallarına uygun olarak modüler biçimde tasarlanmıştır:

* **Paralel Dizi Mimarisi (`struct` kullanılmadan):** 8 malzemenin adları ve termofiziksel özellikleri aynı indis sırasını koruyan 5 paralel dizide tutulur.
* **Saf Pointer Aritmetiği:** Dizi elemanlarına erişimde köşeli parantez (`dizi[i]`) yerine yalnızca adres/işaretçi aritmetiği (`*(dizi + i)`) kullanılmıştır.
* **Dinamik Bellek Yönetimi:** Her deney fonksiyonunda 8 elemanlı sonuç dizisi çalışma zamanında `malloc` ile tahsis edilir, `NULL` kontrolü yapılır ve tutanak oluşturulduktan sonra `free` ile belleğe iade edilir.
* **Girdi Doğrulama ve Hata Yönetimi:**
  * Negatif girilemeyecek fiziksel büyüklükler (kütle, hacim, uzunluk, alan, kalınlık, güç) `if` veya `fabs` yerine **üçlü operatör (`?:`)** ile mutlak değere dönüştürülür.
  * Sıfıra bölme hataları ($m = 0$, $d = 0$, $P = 0$, $m_1 = m_2 = 0$), ısıtıcı deneyinde negatif $\Delta T$ girişi ve menü dışı seçimler yakalanarak kullanıcı uyarılır.
  * Ardışık girişlerde tampon bellek sorunlarını önlemek için özel `temizleTampon()` fonksiyonu kullanılır.
* **Standart Deney Tutanağı Çıktısı:** Her deney sonunda mühendis bilgileri, parametreler, 8 malzemenin SI birimli sonuçları, en yüksek/en düşük değere sahip malzemeler ve fiziksel yorum ekrana basılır.

---

## Kullanılan Malzemeler ve Sabitler

Simülasyonda yer alan malzemelerin oda sıcaklığındaki termofiziksel özellikleri ve sabitler (`C_SU = 4186.0 J/kg·K`):

| İndis | Malzeme | Özgül Isı $c$ ($\text{J/kg}\cdot\text{K}$) | Özkütle $\rho$ ($\text{kg/m}^3$) | Boyca Uzama Katsayısı $\alpha$ ($1/\text{K}$) | Isı İletkenliği $k$ ($\text{W/m}\cdot\text{K}$) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| **0** | Alüminyum | 900 | 2700 | $23 \times 10^{-6}$ | 237 |
| **1** | Bakır | 385 | 8960 | $17 \times 10^{-6}$ | 401 |
| **2** | Demir | 450 | 7870 | $12 \times 10^{-6}$ | 80 |
| **3** | Gümüş | 235 | 10490 | $19 \times 10^{-6}$ | 429 |
| **4** | Altın | 129 | 19300 | $14 \times 10^{-6}$ | 318 |
| **5** | Kurşun | 128 | 11340 | $29 \times 10^{-6}$ | 35 |
| **6** | Titanyum | 523 | 4510 | $8.6 \times 10^{-6}$ | 22 |
| **7** | Cam | 840 | 2500 | $9 \times 10^{-6}$ | 1.0 |

---

## Simülasyondaki 9 Isıl Deney

| No | Deney Adı | Kullanılan Formül | Girdiler | Çıktı & Birim |
| :---: | :--- | :--- | :--- | :--- |
| **1** | Isı Miktarı Deneyi | $Q = m \cdot c \cdot \Delta T$ | $m\ (\text{kg}),\ \Delta T\ (^\circ\text{C})$ | $Q\ (\text{J})$ |
| **2** | Sıcaklık Değişimi Deneyi | $\Delta T = \frac{Q}{m \cdot c}$ | $Q\ (\text{J}),\ m\ (\text{kg})$ | $\Delta T\ (^\circ\text{C})$ |
| **3** | Kütle Ölçüm Deneyi | $m = \rho \cdot V$ | $V\ (\text{m}^3)$ | $m\ (\text{kg})$ |
| **4** | Isı Sığası Deneyi | $C = \rho \cdot V \cdot c$ | $V\ (\text{m}^3)$ | $C\ (\text{J/K})$ |
| **5** | Boyca Uzama Deneyi | $\Delta L = L_0 \cdot \alpha \cdot \Delta T,\quad L = L_0 + \Delta L$ | $L_0\ (\text{m}),\ \Delta T\ (^\circ\text{C})$ | $\Delta L\ (\text{mm}),\ L\ (\text{m})$ |
| **6** | Hacimce Genleşme Deneyi | $\Delta V = V_0 \cdot (3\alpha) \cdot \Delta T$ | $V_0\ (\text{m}^3),\ \Delta T\ (^\circ\text{C})$ | $\Delta V\ (\text{cm}^3)$ |
| **7** | Isı İletimi Deneyi | $P = \frac{k \cdot A \cdot (T_1 - T_2)}{d}$ | $A\ (\text{m}^2),\ d\ (\text{m}),\ T_1, T_2\ (^\circ\text{C})$ | $P\ (\text{W})$ |
| **8** | Isıtıcı Süresi Deneyi | $t = \frac{m \cdot c \cdot \Delta T}{P}$ | $m\ (\text{kg}),\ \Delta T\ (^\circ\text{C}),\ P\ (\text{W})$ | $t\ (\text{s ve dk:sn})$ |
| **9** | Isıl Denge (Kalorimetre) | $T_{\text{son}} = \frac{m_1 c T_1 + m_2 c_{\text{su}} T_2}{m_1 c + m_2 c_{\text{su}}}$ | $m_1, m_2\ (\text{kg}),\ T_1, T_2\ (^\circ\text{C})$ | $T_{\text{son}}\ (^\circ\text{C})$ |

---

## Dosyayı İndirme ve Terminalden Çalıştırma

Uygulamayı çalıştırmak için `algoritma.c` dosyasını indirmeniz ve standart bir C derleyicisi (`gcc` veya `clang`) ile derleyip terminalden çalıştırmanız yeterlidir.

## Depo Yapısı
Algoritma-ve-Programlama-Proje/
├── algoritma.c                     # Uygulamanın tüm C kaynak kodu
├── 25360859069_AlminaYanar.pdf     # Proje raporu ve ekran çıktıları
└── README.md                       # Proje dokümantasyonu
