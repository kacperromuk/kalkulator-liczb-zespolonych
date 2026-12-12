# Kalkulator liczb zespolonych

Aplikacja okienkowa do obliczeń na liczbach zespolonych, napisana w C++17 z użyciem biblioteki Qt 6 Widgets. Działa na macOS i Windows.

![Okno programu](docs/screenshots/01-okno-glowne.png)

## Funkcje

Oznaczenia: z₁ = a + bi, z₂ = c + di, φ = arg z₁.

| Działanie | Wzór | Uwagi |
|---|---|---|
| Dodawanie | z₁ + z₂ = (a + c) + (b + d)i | |
| Odejmowanie | z₁ − z₂ = (a − c) + (b − d)i | |
| Mnożenie | z₁ · z₂ = (ac − bd) + (ad + bc)i | |
| Dzielenie | z₁ / z₂ = [(ac + bd) + (bc − ad)i] / (c² + d²) | błąd, gdy z₂ = 0 |
| Potęgowanie | z₁ⁿ = \|z₁\|ⁿ · (cos nφ + i sin nφ) | wzór de Moivre'a, n od −20 do 20 |
| Pierwiastkowanie | wₖ = ⁿ√\|z₁\| · (cos((φ + 2kπ)/n) + i sin((φ + 2kπ)/n)) | wszystkie n pierwiastków, n od 1 do 12 |
| Sprzężenie | z₁* = a − bi | |
| Moduł | \|z₁\| = √(a² + b²) | |
| Argument | φ = atan2(b, a), φ ∈ (−π, π] | w radianach i stopniach, błąd dla z₁ = 0 |

Dodatkowo program:

- pokazuje wynik w postaci algebraicznej i trygonometrycznej,
- wypisuje wszystkie pierwiastki n-tego stopnia,
- zgłasza błędy (np. dzielenie przez zero) czerwonym komunikatem w oknie, bez wyskakujących okienek,
- zapisuje do 50 ostatnich obliczeń w tabeli historii,
- ma podpowiedzi ze wzorami po najechaniu kursorem na przycisk działania.

## Pobieranie i uruchamianie

Gotowe wersje są w zakładce [Releases](https://github.com/kacperromuk/kalkulator-liczb-zespolonych/releases):

- **macOS** (Apple Silicon): `KalkulatorZespolony-macOS.dmg`
- **Windows** (64-bit): `KalkulatorZespolony-Windows.zip`

Aplikacja nie jest podpisana certyfikatem dewelopera, więc system przy pierwszym uruchomieniu ostrzega przed nieznanym programem.

**macOS**

1. Otwórz plik `.dmg` i przeciągnij `KalkulatorZespolony` na skrót `Applications`.
2. Uruchom aplikację. System wyświetli komunikat, że nie może jej zweryfikować – kliknij **Gotowe**.
3. Otwórz **Ustawienia systemowe → Prywatność i ochrona**, przewiń do sekcji **Ochrona** i kliknij **Otwórz mimo to** przy `KalkulatorZespolony`, a następnie potwierdź hasłem lub Touch ID.

Zamiast kroków 2–3 można też jednorazowo wykonać w Terminalu:

```bash
xattr -dr com.apple.quarantine /Applications/KalkulatorZespolony.app
```

**Windows**

1. Rozpakuj archiwum `.zip` do dowolnego folderu.
2. Uruchom `KalkulatorZespolony.exe`.
3. Gdy pojawi się okno SmartScreen: **Więcej informacji → Uruchom mimo to**.

## Budowanie ze źródeł

Wymagania: kompilator C++17, CMake 3.21 lub nowszy, Qt 6 (moduł Widgets).

**macOS (Homebrew)**

```bash
brew install cmake qt
cmake -B build -DCMAKE_PREFIX_PATH="$(brew --prefix qt)" -DCMAKE_BUILD_TYPE=Release
cmake --build build
open build/KalkulatorZespolony.app
```

**Windows (Visual Studio + Qt)**

1. Zainstaluj [Visual Studio 2022](https://visualstudio.microsoft.com/) (wystarczy darmowe Community lub Build Tools) z pakietem **Programowanie aplikacji klasycznych w języku C++**. CMake jest instalowany razem z nim.
2. Zainstaluj Qt 6 przez [Qt Online Installer](https://www.qt.io/download-qt-installer). W kreatorze zaznacz komponent **MSVC 2022 64-bit** dla wybranej wersji Qt.
3. Otwórz **x64 Native Tools Command Prompt for VS 2022**, przejdź do folderu projektu i wykonaj polecenia, podając ścieżkę do swojej wersji Qt:

```bat
cmake -B build -DCMAKE_PREFIX_PATH="C:\Qt\6.10.1\msvc2022_64"
cmake --build build --config Release
C:\Qt\6.10.1\msvc2022_64\bin\windeployqt.exe --release build\Release\KalkulatorZespolony.exe
build\Release\KalkulatorZespolony.exe
```

`windeployqt` kopiuje obok pliku `.exe` biblioteki Qt potrzebne do uruchomienia programu.

Gotowe wersje dla obu systemów są też budowane automatycznie w GitHub Actions (plik [`.github/workflows/build.yml`](.github/workflows/build.yml)) przy każdym Pull Requeście i przy każdej nowej wersji.

## Struktura projektu

```
kalkulator-liczb-zespolonych/
├── CMakeLists.txt              konfiguracja budowania
├── .github/workflows/build.yml budowanie dla macOS i Windows w GitHub Actions
├── src/
│   ├── main.cpp                start aplikacji
│   ├── core/                   obliczenia (czysty C++, bez Qt)
│   │   ├── Complex.h           typ Complex, typ wyliczeniowy Operation, struktura CalcResult, stałe
│   │   ├── ComplexMath.h       deklaracje funkcji
│   │   └── ComplexMath.cpp     działania i funkcja calculate()
│   └── ui/                     interfejs graficzny
│       ├── MainWindow.ui       wygląd okna (Qt Designer)
│       ├── MainWindow.h        klasa okna
│       └── MainWindow.cpp      obsługa przycisków, wyświetlanie wyniku, historia
└── docs/
    └── screenshots/            zrzuty ekranu
```

Obliczenia są oddzielone od interfejsu: okno odczytuje liczby z pól, wywołuje jedną funkcję `calculate(operacja, z1, z2, n)` i wyświetla zwrócony wynik. Rodzaj działania wybiera instrukcja `switch` na podstawie typu wyliczeniowego `Operation`.

## Technologie

- C++17
- Qt 6 Widgets, interfejs zaprojektowany w Qt Designer
- CMake
- GitHub Actions (automatyczne budowanie i wydania dla macOS i Windows)
