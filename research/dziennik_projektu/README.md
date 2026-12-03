# Dziennik projektu mapowania dronem

Edytowalne źródła polskiego dziennika projektu. Treść jest podzielona na pliki
w katalogu `sekcje/`, żeby kolejne wpisy i wyniki badań można było dopisywać bez
rozbudowy jednego dużego pliku.

Skład korzysta z oficjalnego pakietu `evan.sty` Evana Chena. Lokalna kopia
pakietu zawiera pełny tekst licencji Boost 1.0, a wygląd kolorowych nagłówków
KOMA-Script jest skonfigurowany w `dziennik_projektu.tex`.

## Budowanie

Wymagane są `latexmk`, XeLaTeX oraz standardowe pakiety TeX Live.

```bash
make
```

Gotowy dokument powstaje jako:

```text
../output/pdf/dziennik_projektu.pdf
```

Podgląd z automatycznym przebudowywaniem:

```bash
make watch
```

## Gdzie dopisywać informacje

- `sekcje/01_przeglad.tex` — cel, zakres i kryteria sukcesu;
- `sekcje/02_dziennik.tex` — wpisy dwutygodniowe;
- `sekcje/03_badania.tex` — ustalenia sprzętowe i algorytmiczne;
- `sekcje/04_zestawienie_projektow.tex` — porównanie podobnych realizacji;
- `sekcje/05_decyzje_ryzyka.tex` — decyzje, ryzyka i backlog;
- `sekcje/06_zrodla.tex` — źródła i materiały pomocnicze.
- `assets/` — osobne zdjęcia i wizualizacje porównywanych sensorów.
- `zestawienie_dla_managera.md` — krótka tabela rozwiązań z klikalnymi linkami,
  gotowa do przekazania poza repozytorium.

Każda karta sensora w sekcji badań ma własne zdjęcie, tabelę parametrów oraz
opis dowodu z literatury. Jeśli nie odnaleziono publikacji stosującej dokładnie
dany model na dronie, dokument mówi o tym wprost i podaje najbliższy projekt lub
architekturę zamiast przypisywać sensor do niewłaściwego artykułu.

Polecenie `\placeholder{...}` oznacza informację, którą należy jeszcze
uzupełnić. Po zmianie tytułu lub nagłówków warto uruchomić `make` dwukrotnie;
`latexmk` robi to automatycznie i aktualizuje spis treści.
