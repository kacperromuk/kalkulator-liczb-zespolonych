# Kalkulator liczb zespolonych

Aplikacja okienkowa (Qt 6 Widgets, C++17) do obliczeń na liczbach zespolonych. Działa na macOS i Windows.

## Działania

- dodawanie, odejmowanie, mnożenie, dzielenie,
- potęgowanie (wzór de Moivre'a),
- pierwiastkowanie (wszystkie n pierwiastków),
- sprzężenie,
- moduł,
- argument (w radianach i stopniach).

## Budowanie (macOS)

```bash
brew install cmake qt
cmake -B build -DCMAKE_PREFIX_PATH="$(brew --prefix qt)" -DCMAKE_BUILD_TYPE=Debug
cmake --build build
open build/KalkulatorZespolony.app
```

## Pobieranie

Gotowe wersje dla macOS i Windows są w zakładce **Releases**.
