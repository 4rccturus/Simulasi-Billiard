# Simulasi Permainan Billiard (8-Ball Pool)

Aplikasi simulasi permainan billiard 8-Ball berbasis C++ menggunakan library **SFML (Simple and Fast Multimedia Library)**. Mendukung mode **Single Player** (melawan AI Computer) dan **Multi Player** (2 pemain bergantian dalam satu perangkat) lengkap dengan antarmuka menu, pengaturan suara, mekanik fisika pantulan bola & dinding meja, aturan foul/ball-in-hand, serta layar skor akhir.

## Fitur Utama
- **Mode Permainan:**
  - **Single Player:** Bermain melawan AI (`Computer`) dengan jeda berpikir otomatis dan penempatan *ball-in-hand*.
  - **Multi Player:** Bermain bergantian antara `P1` dan `P2`.
- **Aturan 8-Ball Lengkap:**
  - Penentuan kelompok bola otomatis (*Solid* 1–7 dan *Stripe* 9–15) saat bola pertama masuk secara sah.
  - Deteksi *foul* (bola putih masuk lubang, tidak menyentuh bola target, atau tidak menyentuh *rail*), pemberian *ball-in-hand*, serta penentuan menang/kalah saat bola 8 masuk.
- **Kontrol & Antarmuka:**
  - Garis bidik (*aiming line*) beserta prediksi arah pantulan bola target.
  - Indikator kekuatan pukulan (*power bar*) bertingkat saat menahan klik kiri mouse.
  - Menu **Pause** (`Esc` / `P`), tombol **Restart** (`R`), dan halaman **Pengaturan** untuk mengatur volume serta *toggle* Musik dan Efek Suara.

## Struktur Proyek
```text
billiard/
├── assets/               # Aset gambar latar belakang & ikon UI (.png)
├── billiard.dev          # File proyek Dev-C++
├── main.cpp              # Kode sumber utama game
├── .gitignore            # Daftar file build/DLL yang diabaikan Git
└── README.md             # Dokumentasi proyek