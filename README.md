# Task 3 — Game Loop, Sistem Skor & Observer Pattern (Balatro)

Mata Kuliah: Desain Pattern  
Folder: `Task3/` (Diselaraskan dengan materi *Game Loop dan Sistem Skor — Pengenalan Observer Pattern*)

---

## Pembagian Tugas Komponen (Sesuai Materi)

1. **`GameManager` (`GameManager.h/.cpp`)**:
   Mengatur urutan proses permainan dalam `runSession()`, menyimpan daftar Joker terdaftar (`std::vector<JokerCard*> jokers`), mendaftarkan Joker via `addJoker()`, serta memanggil `notifyAllObservers(ScoreEvent&)`.
2. **Pemeriksa Kombinasi (`HandChecker.h/.cpp`, `ConcreteCheckers.h/.cpp`)**:
   Mengenali jenis `PokerHand` dari `ChosenHand` menggunakan *Chain of Responsibility* 12 kombinasi Balatro (*Flush Five* hingga *High Card*) dengan visualisasi langkah demi langkah di terminal.
3. **`HandScoreTable` (`HandScoreTable.h/.cpp`)**:
   Menyimpan tabel nilai *base Chips* dan *base Multiplier* (`std::map<PokerHand, int>`) serta menyediakan `getChips()`, `getMultiplier()`, `upgradeChips()`, dan `upgradeMultiplier()`.
4. **`ScoringRule` (`ScoringRule.h/.cpp`)**:
   Fokus hanya mengurus perhitungan skor dasar (`getBaseScore()`) dari `HandChecker` + `HandScoreTable`, menghasilkan `ScoreResult` tanpa mencampurkan aturan Joker.
5. **Observer & `ScoreEvent` (`ScoreEvent.h`, `JokerCard.h/.cpp`, `ConcreteJokers.h/.cpp`, `JokerGenerator.h/.cpp`)**:
   - `ScoreEvent` membawa paket informasi (`hand`, `pokerHand`, `baseScore`, `chips`, `mult`, `allCardsAreFace`, `firstFaceScored`).
   - `JokerCard` menyediakan `onScoreCalculated(ScoreEvent&)` (menerima kabar) dan `modifyScore(int, ScoreEvent&)` (menerapkan efek tambahan).
   - `JokerGenerator::generateJokers(3, 5)` menentukan secara acak 3–5 kartu Joker unik dari 7 varian (*Misprint*, *Scary Face*, *Photograph*, *Scholar*, *Pareidolia*, *Even Steven*, *Odd Todd*), menampilkannya di terminal, lalu mendaftarkannya ke `GameManager::addJoker()`.

---

## Alur `GameManager::runSession()` (8 Langkah)

1. `Hand hand = handGenerator.generateHand();` — Menghasilkan 8 kartu acak (rank 2–14, suit H/D/C/S, duplikat diizinkan).
2. `ChosenHand chosenHand = handPlayer.playHand(hand);` — Memilih maksimal 5 kartu ke dalam `ChosenHand`.
3. `ScoreResult result = scoringRule.getBaseScore(chosenHand);` — Mendeteksi `PokerHand` via Chain Checker dan menghitung skor dasar dari `HandScoreTable`.
4. Menyiapkan paket `ScoreEvent eventData` (`hand`, `pokerHand`, `baseScore`, `chips`, `mult`).
5. `notifyAllObservers(eventData);` — Memanggil `joker->onScoreCalculated(eventData)` pada setiap Joker terdaftar (`Pareidolia` mengaktifkan status semua kartu sebagai *face card* di tahap ini).
6. `score = joker->modifyScore(score, eventData);` — Menjalankan efek setiap Joker secara berurutan sesuai daftar pendaftaran.
7. `bool win = blindRule.checkBlind(score);` — Membandingkan skor akhir dengan target blind (`300`).
8. `int reward = rewardRule.earnMoney(win, score);` — Menghitung hadiah uang kemenangan.

---

## Cara Kompilasi dan Menjalankan

```powershell
cd "D:\VSCode\Antigravity\Desain Pattern\Task3"
g++ -std=c++17 -Wall -Wextra -O2 main.cpp HandGenerator.cpp ChosenHand.cpp HandPlayer.cpp HandChecker.cpp ConcreteCheckers.cpp HandScoreTable.cpp ScoringRule.cpp JokerCard.cpp ConcreteJokers.cpp JokerGenerator.cpp BlindRule.cpp RewardRule.cpp GameManager.cpp -o main.exe
.\main.exe
```
