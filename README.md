# Vilinus

Silnik szachowy pisany od zera w C++20. Projekt w trakcie rozwoju: generuje ruchy, ale jeszcze nie gra.

## Co działa

- Plansza w postaci bitboardów (64-bitowe maski)
- Wczytywanie pozycji z notacji FEN
- Prekomputowane ataki skoczka, króla i piona
- Ataki gońca, wieży i hetmana przez skanowanie promieni do pierwszej blokady
- Ruch zapisany w 16 bitach: pole startowe, pole docelowe, flagi
- Generator ruchów pseudolegalnych dla wszystkich figur, z biciem w przelocie i promocjami
- Wykrywanie atakowanych pól, z testami

## Poprawność generatora

| Pozycja | Vilinus | Wartość wzorcowa |
| --- | --- | --- |
| Startowa | 20 | 20 |
| Kiwipete | 46 | 48 |

Dwa brakujące ruchy w Kiwipete to roszady, których generator jeszcze nie obsługuje.

## Co dalej

- [ ] Wykonywanie i cofanie ruchu (make/unmake)
- [ ] Roszady
- [ ] Filtrowanie ruchów nielegalnych
- [ ] Test perft
- [ ] Ocena pozycji i przeszukiwanie alfa-beta
- [ ] Protokół UCI

## Struktura

| Plik | Zawartość |
| --- | --- |
| `types.h` | Podstawowe typy |
| `bitboard.h` | Operacje na bitach, podgląd planszy |
| `attacks.h` | Ataki figur |
| `position.h` | Stan pozycji, parser FEN |
| `movegen.h` | Generator ruchów |
| `main.cpp` | Uruchomienie i testy |

## Budowanie

Potrzebny jest CMake i kompilator z obsługą C++20.

```bash
cmake -B build
cmake --build build
./build/Vilinus
```
