# Małe sensory LiDAR/ToF do drona 3,5″ — raport porównawczy

**Projekt:** DeepSpace SEEKER35 3.5″  
**Stan źródeł i cen:** 1 grudnia 2026 r.  
**Cel:** eksploracja nieznanego wnętrza, przybliżona mapa 3D ścian, podłogi i sufitu oraz dane do lokalizacji i unikania przeszkód; obliczenia mapy mogą być wykonywane poza dronem.

> **Najważniejsze zastrzeżenie konstrukcyjne:** ten raport nie dowodzi, że którakolwiek konfiguracja zmieści się na konkretnej ramie ani że gotowy dron ją bezpiecznie uniesie. Trzeba zważyć kompletny zestaw z przewodami, przetwornicami, osłonami i mocowaniem, zmierzyć środek ciężkości oraz zweryfikować ciąg, prąd, temperatury i czas lotu na użytych silnikach, śmigłach i akumulatorze.

## 1. Wniosek w skrócie

1. **Najbardziej wiarygodna lekka ścieżka badawcza:** pierścień czujników ToF, najlepiej **VL53L5CX albo VL53L8CX**, z czterema modułami poziomymi oraz jednym skierowanym w górę i jednym w dół. Taki układ jest lekki i daje sześć małych obrazów głębi, ale cztery poziome pola po 45° pokrywają chwilowo tylko około połowy azymutu. Do zbudowania mapy całego pokoju potrzebny będzie obrót drona wokół osi pionowej i dobra estymacja pozy. Publikacja Karam i in. pokazała na rzeczywistym mikrodronie o rozmiarze zbliżonym do SEEKER35, że już sześć jedno-punktowych VL53L1X pozwala odtworzyć płaskie ściany, podłogę i sufit metodą grafowego SLAM-u.
2. **Najlepszy kompromis dla natychmiastowej obserwacji ścian dookoła:** lekki skaner 2D klasy **LDROBOT LD06** na górze oraz po jednym ToF w górę i w dół. Daje to 360° w jednej płaszczyźnie bez obracania drona i bez jego przechylania, lecz wynik jest raczej mapą 2,5D niż gęstą mapą 3D.
3. **Unitree L1** daje zdecydowanie najpełniejszy pomiar i ma oficjalne sterowniki ROS 2, ale sam sensor waży 230 g, pobiera typowo 6 W i ma wymiary 75 × 75 × 65 mm. Dla drona 3,5″ jest to rozwiązanie wysokiego ryzyka mechanicznego i energetycznego. Ponadto pole 360° × 90° jest półsferą: w typowym ustawieniu sensor widzi ściany i sufit, ale nie podłogę bez dodatkowego czujnika.
4. **CygLiDAR D2** jest znacznie lżejszy (w tabeli producenta 31 g), lecz jego tryb 3D ma tylko 120° × 65° i konserwatywnie 2 m zasięgu. Jeden egzemplarz zostawia duże martwe strefy, a trzy ważą już około 93 g, kosztują około 546 USD i nadal mają ograniczone pokrycie pionowe. Jest interesujący jako przedni sensor głębi, lecz słabszy jako rdzeń całego systemu mapowania.

W praktyce rekomenduję zacząć od **VL53L5CX**, jeżeli priorytetem są dostępne przykłady badawcze i prostsze zasilanie/oprogramowanie, albo od **VL53L8CX**, jeżeli ważniejsza jest odporność na światło otoczenia i akceptowalna jest trudniejsza integracja. Unitree L1 warto rozważyć dopiero po teście ciągu z masą zastępczą i sprawdzeniu miejsca na ramie.

## 2. Jak czytać liczby

- **Dane katalogowe** poniżej są deklaracjami producenta lub parametrami płytki sklepowej. Nie są gwarancją osiągnięcia maksymalnego zasięgu na czarnej farbie, szkle, powierzchni błyszczącej albo pod kątem.
- **Wyniki eksperymentalne** są osobno oznaczone. Wynik innego drona nie dowodzi, że identyczny rezultat zostanie osiągnięty na SEEKER35.
- Ceny są orientacyjne, bez wysyłki, VAT/cła i kosztu mocowania. Mogą zmienić się szybko.
- „Masa sensora” często nie obejmuje przewodu, adaptera USB, płytki nośnej, obudowy, przetwornicy ani śrub.
- Pole widzenia kilku czujników nie sumuje się bezwarunkowo: kadłub, akumulator, śmigła i osłony mogą zasłaniać promienie, a na granicach pól potrzebny jest zapas na tolerancje montażu.

## 3. Punkt odniesienia: rama i budżet masy

- [Karta ramy DeepSpace SEEKER35 w DronExpert — opis, cena i zdjęcia](https://dronexpert.eu/rama-deepspace-seeker35-fpv-frame-35inch-dc-dla-dji-o4pro-p-16354.html).
- Publiczne karty produktu nie są spójne: [GetFPV](https://www.getfpv.com/multi-rotor-frames/3-quad-frames/deepspace-seeker-35-dc-frame-kit.html) podaje rozstaw około 167 mm i masę ramy 106 g, a [inna karta handlowa](https://alexnld.com/product/deepspace-seeker35-3-5-inch-176mm-6s-dc-xl-frame-kit-compatible-with-dji-o4-pro-air-unit-fpv-racing-drone/) podaje 176 mm oraz 106 ± 5 g. Mogą to być różne rewizje lub warianty. Należy zmierzyć posiadaną sztukę.
- Dla kontekstu, a nie jako parametr tej konkretnej konstrukcji, [przegląd gotowego SEEKER35](https://oscarliang.com/deepspace-seeker35/) podaje około 280 g bez akumulatora i 473 g z akumulatorem 6S 1100 mAh. Inny zestaw silników, elektroniki i baterii może mieć zupełnie inny zapas ciągu.

Sensor Unitree L1 jest więc ponad dwa razy cięższy od deklarowanej masy samej ramy. Zestaw sześciu gołych układów ToF może ważyć gramy, lecz sześć gotowych płytek, przewody, osłona, mikrokontroler i zasilanie również tworzą zauważalny budżet masy. Właściwą wielkością do porównania jest **masa startowa całego drona**, nie masa pojedynczego układu scalonego.

## 4. Unitree L1 — pełny LiDAR 3D

### Dane producenta

Źródła: [strona producenta i galeria zdjęć](https://www.unitree.com/LiDAR/), [instrukcja L1](https://oss-global-cdn.unitree.com/static/52b72f707b304d229d4321eea223738f.pdf), [oficjalny sklep ze zdjęciami i ceną](https://shop.unitree.com/products/unitree-4d-lidar-l1).

| Parametr | Wartość deklarowana |
|---|---|
| Wymiary i masa | 75 × 75 × 65 mm; 230 g |
| Rodzaj danych | trójwymiarowa chmura punktów z intensywnością/skalą szarości; wbudowany 3-osiowy żyroskop i akcelerometr |
| Pole widzenia | 360° poziomo × 90° pionowo, opisywane jako półsfera nad radarem |
| Zasięg | PM: 20 m przy 90% reflektancji i 10 m przy 10%; RM: 30 m i 15 m; minimum 0,05 m |
| Dokładność | ±2 cm według producenta |
| Strumień | 43 200 pomiarów/s surowo, 21 600 efektywnych punktów/s; obrót poziomy 11 Hz, skan pionowy 180 Hz |
| Zasilanie | typowo 6 W; instrukcja wymaga wejścia 12 V / 1 A |
| Interfejs | UART 3,3 V TTL; złącze GH1.25 4-pin: 12 V, GND, RX, TX |
| Cena orientacyjna | oficjalny sklep: 249 USD (PM) albo 309 USD (RM), przed wysyłką i podatkami |

Wymagany w tym projekcie zasięg 5 m mieści się z dużym zapasem w specyfikacji obu wersji. Nie oznacza to jednak automatycznie poprawnego pomiaru każdej czarnej, lustrzanej lub szklanej powierzchni.

### Montaż i martwe strefy

Najbardziej logiczne jest sztywne zamocowanie L1 nad środkiem ciężkości i nad płaszczyzną ramion, z wolną półsferą nad sensorem. W pozycji „kopułą do góry” dostaje się ściany od horyzontu po sufit, ale **cała dolna półsfera, w tym podłoga pod dronem, pozostaje niewidoczna**. Odwrócenie sensora zamienia problem: widoczna jest podłoga, lecz nie sufit. Do celu z raportu należy więc dodać mały ToF skierowany w dół albo w górę.

Średnica 75 mm jest duża wobec centralnej części ramy 3,5″. Mocowanie nie może wejść w tarcze śmigieł, ograniczać chłodzenia elektroniki ani przenosić dużych drgań. Potrzebne są: przetwornica 12 V o zapasie prądowym, przewód UART–USB lub komputer jednopłytkowy/radiomodem oraz kalibracja transformacji LiDAR–IMU–korpus. Miękkie zawieszenie tłumi drgania, ale zbyt elastyczne zmienia położenie sensora względem drona i psuje chmurę.

### Użyteczność

- **Mapowanie kształtu pomieszczenia: bardzo dobre.** Pełne 360° w poziomie pozwala mapować ściany bez celowego obrotu drona; 90° w pionie daje wiele przekrojów sufitu i ścian. Po dodaniu dalmierza w dół otrzymuje się najbogatszy zestaw danych spośród rozważanych wariantów.
- **Nawigacja i unikanie przeszkód: bardzo dobre geometrycznie**, ale opóźnienie całego toru, zakłócenia ruchem drona i martwa dolna półsfera muszą być uwzględnione. L1 nie zastępuje niezależnego regulatora lotu ani bezpiecznego estymatora stanu.
- **Główne ryzyko:** masa, pobór mocy, gabaryt oraz ruchoma mechanika. W tym formacie drona te czynniki mogą być ważniejsze niż jakość samego pomiaru.

### ROS 2 i rzeczywisty przykład

Unitree udostępnia [oficjalny SDK i pakiety ROS/ROS 2](https://github.com/unitreerobotics/unilidar_sdk). Sterownik ROS 2 publikuje chmurę i IMU; dokumentacja wymienia Ubuntu 20.04, ROS 2 Foxy i PCL 1.10, więc nowszą dystrybucję trzeba przetestować. Jest też [adaptacja Point-LIO dla UniLiDAR](https://github.com/unitreerobotics/point_lio_unilidar).

[Projekt Matteo Gigera z L1 i FAST-LIO/Point-LIO](https://matteogiger.ch/projects/lidar-slam.html) dotyczył drona około 2,45 kg z Pixhawkiem 4 i Jetsonem — **wielokrotnie większego niż SEEKER35**. Autor uzyskał stabilny krótki lot we wnętrzu z odometrią LiDAR, ale nie przedstawił ilościowej oceny pełnej autonomicznej eksploracji ani dokładności mapy. Opisał za to praktyczny problem: niewyważony wirnik L1 powodował drgania i zniekształcenia skanu; potrzebne były przeciwwaga i nowe mocowanie. Jest to wartościowy opis inżynierski, ale nie recenzowany dowód działania na dronie 3,5″.

## 5. CygLiDAR D2 — jeden lub kilka sensorów półprzewodnikowych

### Dane producenta

Źródła: [strona producenta i zdjęcia](https://cygbot.com/s2/s2_1.php), [instrukcja D2](https://cdn.sparkfun.com/assets/1/1/b/c/b/CygLiDAR_D2_Manual_ENG__V.0.4.0.pdf), [SparkFun — zdjęcia i cena](https://www.sparkfun.com/cygbot-cyglidar-d2.html).

| Parametr | Wartość deklarowana |
|---|---|
| Wymiary i masa | około 37,4 × 37,4 × 24,5 mm; tabela producenta: 31 g. Tekst marketingowy na tej samej stronie podaje 28 g — rozbieżność niewyjaśniona |
| Rodzaj danych | tryb 2D: skan odległości; tryb 3D: obraz głębi/amplitudy i chmura 160 × 60 |
| Pole widzenia | 2D: 120°; 3D: 120° × 65° |
| Zasięg | 2D: 0,2–7 m; 3D: 0,05–2 m w tabeli specyfikacji |
| Częstotliwość | 15 Hz; w 2D rozdzielczość kątowa 0,75° |
| Zasilanie | 5 V, wejście opisane jako 500 mA; pobór mocy 1,2 W |
| Interfejs | UART 3,3 V TTL, 3 000 000 bit/s; dostępne zestawy/adaptery USB |
| Cena orientacyjna | 181,95 USD w SparkFun; jeden egzemplarz |

Nowsza część instrukcji/protokołu wspomina do 3 m w trybie 3D, podczas gdy główna tabela producenta i karta sklepu podają 2 m. Bez testu konkretnej rewizji przyjmuję **2 m jako bezpieczną wartość projektową**. Producent podaje błąd poniżej ±1% odległości, ale nie znalazłem niezależnej charakterystyki na typowych materiałach budowlanych.

Dokumentacja opisuje komendy wyboru trybu 2D i 3D. Nie znalazłem jednoznacznego potwierdzenia, że oba kompletne strumienie są dostępne równocześnie, dlatego projekt nie powinien tego zakładać bez testu konkretnego firmware'u.

### Wariant A: jeden D2

Sensor można zamontować z przodu, możliwie blisko osi drona i poza polem śmigieł. Otrzymuje się dość szeroki fragment głębi, lecz tył i znaczna część boków są całkowicie ślepe. Obracanie drona wokół osi pionowej może zebrać pełną panoramę do mapy, o ile każdy kadr ma dokładny znacznik czasu i zsynchronizowaną pozycję. Nie daje jednak natychmiastowego wykrywania przeszkód ze wszystkich kierunków.

Pole pionowe 65° jest problemem dla podłogi i sufitu. Przykładowo przy wysokości lotu 1,5 m najniższy promień, odchylony o 32,5°, przecina podłogę około 2,35 m w poziomie — dalej niż konserwatywny zasięg 3D 2 m. Stały sensor w przód może więc nie widzieć podłogi ani sufitu w typowym locie. Rozwiązaniem są dodatkowe małe ToF skierowane pionowo.

### Wariant B: trzy lub cztery D2 dookoła

Trzy sensory rozstawione co 120° dają nominalnie 360° bez nakładania pól. To rozwiązanie kruche: tolerancje, ramiona, bateria i śmigła tworzą szczeliny. Cztery sensory zapewniłyby zakładkę, lecz gwałtownie rosną masa, cena i pobór energii.

| Konfiguracja | Same D2: masa | Moc | Cena katalogowa |
|---|---:|---:|---:|
| 1 × D2 | około 31 g | 1,2 W | 181,95 USD |
| 3 × D2 | około 93 g | 3,6 W | 545,85 USD |
| 4 × D2 | około 124 g | 4,8 W | 727,80 USD |

To wartości bez koncentratora UART, przewodów, przetwornicy, mocowań i osłon. Każdy sensor nadal ma tylko 65° pokrycia pionowego i zasięg 3D około 2 m.

### Użyteczność i ROS 2

- **Jeden D2:** dobry przedni sensor unikania przeszkód i lokalnego modelu głębi; średni do mapowania po aktywnym obrocie; słaby do pełnej ochrony dookoła.
- **Kilka D2:** lepsza ochrona pozioma, lecz relacja cena/masa/zasięg jest gorsza niż w układzie małych ToF albo skanera 2D.
- Producent udostępnia [pakiet ROS 2 `CygLiDAR-ROS/cyglidar_d2`](https://github.com/CygLiDAR-ROS/cyglidar_d2), publikujący m.in. skan 2D, chmurę 3D, obraz i temperaturę. Repozytorium jest niewielkie, a przykładowa instalacja odnosi się do ROS 2 Foxy; zgodność z wybraną współczesną dystrybucją trzeba sprawdzić przed projektem płytki.
- [Demonstracja Cygbot: D2, Jetson Nano i iRobot Create 3](https://www.youtube.com/watch?v=_G9JiKEF0ck) pokazuje SLAM 2D w czasie rzeczywistym na **robocie naziemnym**, nie na dronie. Nie jest to recenzowana praca ani demonstracja pełnego mapowania 3D czy autonomicznego lotu. W przejrzanych źródłach nie znalazłem dobrze opisanego, recenzowanego wdrożenia D2 na mikrodronie zbliżonym do 3,5″.

## 6. Małe sensory ToF firmy ST

Wszystkie trzy układy są bardzo małe, ale mierzą inną ilość informacji:

- **VL53L1X:** jedna odległość w regulowanym stożku — nie jest kamerą głębi;
- **VL53L5CX i VL53L8CX:** 4 × 4 albo 8 × 8 stref, czyli bardzo mały obraz głębi; 64 odległości nie odpowiadają rozdzielczości klasycznego LiDAR-u 3D, ale są znacznie bogatsze niż pojedynczy promień.

### 6.1. VL53L1X

Źródła i zdjęcia: [ST — produkt](https://www.st.com/en/imaging-and-photonics-solutions/vl53l1x.html), [arkusz danych](https://www.st.com/resource/en/datasheet/vl53l1x.pdf), [płytka Pololu — zdjęcia i cena](https://www.pololu.com/product/3415).

| Parametr | Wartość |
|---|---|
| Goły układ | 4,9 × 2,5 × 1,56 mm na stronie tytułowej arkusza; wewnętrzna tabela tego samego arkusza podaje 4,4 × 2,5 × 1,56 mm; ST nie podaje masy |
| Typ pomiaru | pojedyncza odległość; programowalne pole widzenia około 15–27° po przekątnej |
| Zasięg katalogowy | do 4 m w trybie długim |
| Częstotliwość | do 50 Hz w trybie krótkim, około 30 Hz w długim |
| Interfejs i zasilanie | I²C do 400 kHz; goły układ 2,6–3,5 V; typowo około 20 mA aktywnie, maks. około 40 mA |
| Gotowa płytka Pololu | 13 × 18 × 2 mm, około 0,5 g, wejście 2,6–5,5 V, cena 22,95 USD |

„4 m” jest maksimum w sprzyjających warunkach. W tabelach charakterystyki ST dla trybu długiego i ciemności biały cel 88% ma typowo 3,6 m, lecz szary cel 17% tylko około 1,7 m. Producent podaje również minima odpowiednio około 2,6 i 0,8 m. Nie należy projektować bezpieczeństwa lotu tak, jakby każdy fragment ciemnej ściany był pewnie widoczny z 4–5 m.

**Montaż:** cztery czujniki poziome (przód, tył, lewo, prawo) plus góra i dół dokładnie odpowiadają układowi z pracy Karam i in. Martwe strefy między wąskimi stożkami są ogromne; mapa powstaje dopiero z ruchu i przy założeniu dużych, płaskich powierzchni. Do szybkiego wykrywania cienkiego słupka między promieniami taki system jest słaby.

**ROS 2:** ST dostarcza bibliotekę C/API, ale nie oficjalny pakiet ROS 2. Przykładem społecznościowym jest [`ROS2-VL53L1X`](https://github.com/slaghuis/ROS2-VL53L1X), testowany według autora na Raspberry Pi 3, Ubuntu 20.04 i Foxy. To lekki punkt startowy, nie produkt o gwarantowanym utrzymaniu.

### 6.2. VL53L5CX

Źródła i zdjęcia: [ST — produkt](https://www.st.com/en/imaging-and-photonics-solutions/vl53l5cx.html), [arkusz danych](https://www.st.com/resource/en/datasheet/vl53l5cx.pdf), [Adafruit — płytka, zdjęcia i cena](https://www.adafruit.com/product/6503), [SparkFun Qwiic Mini](https://www.sparkfun.com/sparkfun-qwiic-mini-tof-imager-vl53l5cx.html).

| Parametr | Wartość |
|---|---|
| Goły układ | 6,4 × 3,0 × 1,5 mm; masa niepodana przez ST |
| Typ pomiaru | 8 × 8 stref przy maks. 15 Hz lub 4 × 4 przy maks. 60 Hz |
| Pole widzenia | 45° × 45°, około 65° po przekątnej |
| Zasięg katalogowy | 0,02–4 m; rzeczywisty zależy silnie od reflektancji i światła |
| Interfejs i zasilanie | I²C 400 kHz–1 MHz; AVDD 2,8/3,3 V, IOVDD 1,8/2,8/3,3 V |
| Moc | około 216–313 mW typowo w trybie ciągłym, zależnie od napięć; reklamowane kilka mW dotyczy bardzo rzadkiego trybu autonomicznego, nie ciągłego 15 Hz |
| Przykładowa płytka | Adafruit: 25,4 × 17,7 × 4,6 mm, 1,9 g, 19,95 USD; SparkFun Mini: około 25,95 USD |

64 strefy tworzą użyteczny fragment powierzchni ściany i pozwalają odróżnić szeroką przeszkodę od wolnego obszaru. Nadal jest to siatka o kroku około 5,6° na strefę, nie gęsty obraz. Przy 2 m pojedyncza strefa odpowiada z grubsza obszarowi o szerokości około 20 cm, zanim uwzględni się optykę i przenikanie między strefami.

**ROS 2 i sterowniki:** ST udostępnia [sterownik Linux STSW-IMG025](https://www.st.com/en/embedded-software/stsw-img025.html) i bibliotekę ULD, ale nie kompletny oficjalny węzeł ROS 2. Projekty społecznościowe obejmują [`vl53l5cx_ros2`](https://github.com/skhbk/vl53l5cx_ros2) z obsługą wielu sensorów i obrazów oraz [`tof_imager_ros`](https://github.com/adityakamath/tof_imager_ros), publikujący `PointCloud2`. Przed wyborem komputera trzeba uwzględnić ładowany przy starcie firmware sensora i sprawdzić pamięć mikrokontrolera.

### 6.3. VL53L8CX

Źródła i zdjęcia: [ST — produkt](https://www.st.com/en/imaging-and-photonics-solutions/vl53l8cx.html), [arkusz danych](https://www.st.com/resource/en/datasheet/vl53l8cx.pdf), [zestaw SATEL-VL53L8 w DigiKey](https://www.digikey.com/en/products/detail/stmicroelectronics/SATEL-VL53L8/18110499), [X-NUCLEO-53L8A1 — zdjęcia i cena](https://estore.st.com/en/products/evaluation-tools/solution-evaluation-tools/sensor-solution-eval-boards/x-nucleo-53l8a1.html).

| Parametr | Wartość |
|---|---|
| Goły układ | 6,4 × 3,0 × 1,75 mm; masa niepodana przez ST |
| Typ pomiaru | 8 × 8 przy maks. 15 Hz albo 4 × 4 przy maks. 60 Hz |
| Pole widzenia i zasięg | 45° × 45° (65° przekątna); 0,02–4 m katalogowo |
| Interfejs | I²C do 1 MHz albo SPI do 3 MHz |
| Zasilanie | AVDD 3,3 V, CORE 1,8 V, IOVDD 1,2/1,8 V — więcej szyn niż w typowej płytce L5CX |
| Moc | około 215 mW typowo w ciągłym trybie pomiarowym |
| Cena orientacyjna | odczyty regionalne: goły układ około 7,51 EUR; SATEL-VL53L8 około 28,21 EUR za zestaw dwóch małych płytek; X-NUCLEO około 37,49 USD; ceny zależą od dystrybutora |

L8CX jest nowszy i lepiej radzi sobie ze światłem otoczenia, ale „4 m” nadal nie jest uniwersalnym zasięgiem. W warunkach pomiarowych producenta dla 8 × 8 przy 15 Hz: w ciemności wewnętrzne strefy widziały biały cel do około 4 m, a szary 17% typowo około 2,45 m; przy 5 klx wartości spadały mniej więcej do 1,55 m i 1,15 m. Wyniki dotyczą pełnego celu, bez szyby ochronnej, po kalibracji i przy warunkach z arkusza danych. W trybie 4 × 4 można uzyskać większy zasięg kosztem rozdzielczości.

Nie znalazłem oficjalnego pakietu ROS 2 od ST dla L8CX. ST udostępnia [sterownik Linux STSW-IMG042](https://www.st.com/en/embedded-software/stsw-img042.html) i bibliotekę ULD, ale zgodności społecznościowych sterowników L5CX z L8CX nie należy zakładać bez portu i testów. L8CX ma najlepsze parametry z tej trójki, lecz większy koszt integracji zasilania i oprogramowania.

### 6.4. Proponowane rozmieszczenie ToF

Minimalny sensowny układ do geometrii pomieszczenia bez przechylania drona:

```text
                         ToF w górę
                             ↑
                  lewo ← [ DRON ] → prawo
                           ↙     ↘
                         tył     przód
                             ↓
                         ToF w dół
```

W praktyce cztery czujniki poziome są skierowane co 90°, a dwa pionowo. Dla VL53L5CX/L8CX cztery poziome pola po 45° dają nominalnie tylko 180° łącznego azymutu — pozostają cztery luki po około 45°. Okresowy obrót drona w osi pionowej wypełnia je w mapie, ale nie usuwa chwilowych martwych stref unikania przeszkód. Osiem sensorów poziomych dałoby nominalne 360° bez zakładki; do niezawodności potrzebna byłaby niewielka zakładka i kontrola przesłonięcia przez konstrukcję.

Dla sześciu przykładowych płytek:

- 6 × Pololu VL53L1X: około 3 g samych płytek i 137,70 USD;
- 6 × Adafruit VL53L5CX: około 11,4 g samych płytek i 119,70 USD;
- customowa płytka z gołymi sensorami może być znacznie lżejsza, ale wymaga projektu optycznego/mechanicznego, prawidłowych napięć, reflow i kalibracji; nie należy kopiować masy gołego układu do budżetu gotowego systemu.

Wszystkie egzemplarze danego modelu startują zwykle pod tym samym adresem I²C. Potrzebne są osobne linie `XSHUT`/`LPn` do sekwencyjnego nadania adresów, ekspander GPIO lub multiplekser I²C. Mikrokontroler powinien odczytywać sensory, oznaczać próbki czasem i wysyłać skompresowane dane do komputera naziemnego. Dla 6 × 64 stref × 2 bajty × 15 Hz sam strumień odległości to tylko około 11,5 kB/s; po dodaniu statusów, intensywności i nagłówków nadal jest to łatwe dla sensownego łącza telemetrycznego. To oszacowanie, nie specyfikacja protokołu.

## 7. Dodatkowa opcja: LDROBOT LD06 + pionowe ToF

Źródła i zdjęcia: [arkusz danych LD06](https://www.debix.io/Uploads/Temp/file/20220921/LDrobot_LD06_Datasheet.pdf), [przykładowy sklep](https://www.robot-maker.com/shop/capteurs/468-lidar-ld06-468.html), [sterownik ROS 2 producenta](https://github.com/ldrobotSensorTeam/ldlidar_stl_ros2), [integracja ArduPilot](https://ardupilot.org/copter/docs/common-ld06.html).

| Parametr | LD06 |
|---|---|
| Rodzaj danych | obracający się skan 2D, 360° w jednej płaszczyźnie |
| Wymiary i masa | około 38,6 × 38,6 × 33,5 mm; 42 g bez przewodu |
| Zasięg | 0,02–12 m dla celu 70% według producenta |
| Strumień | około 4500 próbek/s; 5–13 Hz, typowo 10 Hz |
| Zasilanie i interfejs | 5 V, około 180 mA w pracy i do 300 mA przy rozruchu; UART 230 400 bit/s |
| Cena | orientacyjnie około 70–100 EUR/USD zależnie od dostępności i rewizji |

LD06 ustawiony poziomo nad ramą daje ściany dookoła bez obracania drona. Dwa małe ToF — do góry i do dołu — dodają wysokość sufitu i podłogi. Taki system dobrze pasuje do nawigacji 2D i planarnych wnętrz, a z ruchem drona może utworzyć przybliżoną mapę 3D/2,5D. Nie widzi kształtu powierzchni poza płaszczyzną skanu, więc belka powyżej albo niski przedmiot poniżej promienia może pozostać niewidoczny.

Montaż wymaga wolnego „horyzontu” skanera. Ramiona i bateria umieszczone na tej samej wysokości będą zasłaniały część pomiarów. Ruchomy skaner jest także wrażliwy na wibracje, a przechył drona obraca całą płaszczyznę skanu; do korekcji potrzebna jest zsynchronizowana IMU.

## 8. Elementy wspólne, których nie zastąpi sam sensor

### Estymacja ruchu

Do składania kolejnych pomiarów w mapę potrzebna jest poza samym dalmierzem:

- IMU z kontrolera lotu albo osobna, zsynchronizowana z pomiarami;
- estymacja przesunięcia: optyczny czujnik przepływu (np. PMW3901) z dalmierzem w dół, VIO z kamery albo odometria LiDAR/ToF;
- informacja o wysokości; pionowy ToF pomaga, lecz może zgubić błyszczącą lub bardzo ciemną podłogę;
- kalibracja położenia i orientacji każdego sensora względem środka drona;
- synchronizacja zegarów między kontrolerem lotu, koncentratorem sensorów i komputerem mapującym.

Optyczny przepływ nie jest bezwarunkowy: słabo działa na jednolitej, błyszczącej albo ciemnej podłodze, a szybki obrót w osi yaw zwiększa błędy. Warto łączyć go z IMU i pomiarami odległości, a nie traktować jako absolutną pozycję.

### Obliczenia i łącze

Skoro mapowanie może działać poza dronem, najlżejsza architektura to:

```text
ToF/LiDAR → mikrokontroler z timestampami → radio/USB-UART → komputer z ROS 2/SLAM
                         ↑
               IMU + stan kontrolera lotu
```

Komendy bezpieczeństwa nie powinny zależeć wyłącznie od łącza radiowego. Proste progi awaryjne — zatrzymanie, cofnięcie, limit prędkości — warto wykonywać lokalnie na mikrokontrolerze lub kontrolerze lotu. Komputer naziemny może prowadzić cięższą optymalizację grafu i budować mapę po locie.

### Zasilanie i mechanika

- osobna, filtrowana szyna dla sensorów ogranicza wpływ zakłóceń ESC i silników;
- należy policzyć prąd rozruchowy i straty przetwornic, nie tylko typową moc sensora;
- wszystkie apertury muszą mieć wolne pole widzenia; przezroczysta osłona może powodować odbicia i wymaga kalibracji crosstalk;
- śmigła w polu widzenia dają fałszywe, okresowe echa; programowe maskowanie powinno być ostatecznością, nie substytutem dobrego montażu;
- masa wysoko nad środkiem ciężkości zmniejsza stabilność i obciąża regulatory, a niesymetryczna masa wymaga korekty rozkładu komponentów.

## 9. Prace naukowe i rzeczywiste projekty

### 9.1. Karam i in., „Microdrone-Based Indoor Mapping with Graph SLAM” — najważniejszy przykład

Źródło: [artykuł i ilustracje](https://www.mdpi.com/2504-446X/6/11/352), [DOI](https://doi.org/10.3390/drones6110352).

- **Platforma:** rzeczywisty mikrodron 182 × 158 × 56 mm, masa startowa około 401,5 g i deklarowana maksymalna ładowność około 150 g; wymiarem bardzo zbliżony do publicznie podawanego rozstawu SEEKER35, ale inna rama, napęd i osłony. Ładowność tej platformy nie może być przeniesiona na SEEKER35.
- **Sensory:** sześć jedno-punktowych VL53L1X — przód, tył, lewo, prawo, góra i dół — oraz PMW3901 do optycznego przepływu, IMU i estymator stanu.
- **Co zademonstrowano:** rzeczywiste mapowanie kilku wnętrz. Grafowy SLAM wykrywał domknięcia pętli i budował planarną mapę 3D ścian, podłogi i sufitu. Chmura była rzadka i opierała się na założeniu dominujących płaszczyzn; nie był to gęsty skan powierzchni.
- **Sterowanie:** lot prowadzony przez operatora/komendy z klawiatury z pomocą lokalnego unikania przeszkód, a nie w pełni autonomiczna eksploracja nieznanego budynku.
- **Obliczenia:** podczas lotu generowano przewidywaną chmurę i wsparcie antykolizyjne, dane surowe trafiały do stacji naziemnej; optymalizacja mapy po locie trwała przeciętnie poniżej około dwóch minut. To „prawie w czasie rzeczywistym”, ale nie pełny onboard SLAM.
- **Wyniki:** bez domknięcia pętli średni dryf wyniósł 1,1%, czyli około 0,35 m na 31 m trajektorii. Około 85% odległości między chmurą mikrodrona i chmurą porównawczą z wielowarstwowego LiDAR-u było mniejszych niż 10 cm.

To najmocniejszy dowód, że **sześć bardzo prostych promieni wystarcza do celu „kształt pomieszczenia”**, jeśli akceptowane są płaskie powierzchnie, aktywny ruch i obliczenia na zewnątrz. Nie dowodzi niezawodnego wykrywania małych przeszkód ani gęstej rekonstrukcji 3D.

### 9.2. NanoSLAM — cztery VL53L5CX

Źródła: [publikacja](https://arxiv.org/abs/2309.12008), [kod i sprzęt](https://github.com/ETH-PBL/NanoSLAM).

- **Platforma:** Crazyflie 2.1, około 92 × 92 × 29 mm, 44 g z wyposażeniem — mniejszy i lżejszy niż SEEKER35.
- **Sensory:** cztery VL53L5CX poziomo, płytka ToF około 4,2 g, Flow deck i koprocesor GAP9. Autorzy podają około 42 mg dla pojedynczego gołego VL53L5CX; jest to liczba z publikacji/BOM-u, nie z arkusza danych ST.
- **Demonstracja:** rzeczywiste, w pełni pokładowe i autonomiczne mapowanie/SLAM w **2D**; raportowana dokładność mapy 4,5 cm i czas całego kroku poniżej 250 ms.
- **Ograniczenie względem tego projektu:** brak mapowania podłogi i sufitu oraz brak pełnej chmury 3D. Praca dobrze potwierdza użyteczność wielostrefowych ToF i niewielki budżet zasobów.

### 9.3. Müller i in. — VL53L5CX do omijania przeszkód

Źródła: [publikacja](https://arxiv.org/abs/2208.12624), [kod i dane](https://github.com/ETH-PBL/Matrix_ToF_Drones).

- **Platforma:** rzeczywisty Crazyflie 2.1, masa startowa 35 g.
- **Sensory:** w testach lotu jeden VL53L5CX skierowany do przodu; płytka obsługuje dwa; dodatkowo Flow deck.
- **Demonstracja:** w pełni pokładowe, autonomiczne omijanie przeszkód w wcześniej nieznanym wnętrzu, raportowane 100% powodzenia przy 0,5 m/s. Algorytm działał przy 15 kl./s.
- **Czego nie pokazano:** nie budowano mapy SLAM ani modelu podłogi i sufitu. To dowód przydatności do lokalnej nawigacji, nie do pełnej rekonstrukcji.

### 9.4. Rozproszony SLAM roju nano-dronów

Źródło: [Friess i in., publikacja](https://arxiv.org/abs/2309.03678).

- **Platforma:** do czterech rzeczywistych nano-UAV klasy Crazyflie, około 35 g każdy.
- **Sensory:** cztery 64-strefowe czujniki głębi na drona, skierowane poziomo.
- **Demonstracja:** autonomiczne, pokładowe i rozproszone tworzenie map siatkowych w trzech labiryntach; podana dokładność około 12 cm, bez zewnętrznej infrastruktury.
- **Ograniczenie:** mapa jest 2D, nie obejmuje podłogi ani sufitu. Autorzy zauważyli problemy estymacji przy obrotach, co jest ważne dla planowanego skanowania yaw.

### 9.5. LiDAR 2D na większym dronie

Źródło: [„RTOB SLAM: Real-Time Onboard Laser-Based Localization and Mapping”](https://www.mdpi.com/2624-8921/3/4/46).

- **Platforma:** rzeczywisty heksakopter o rozpiętości około 0,9 m — **znacznie większy** od SEEKER35.
- **Sensory:** RPLIDAR A2M4 2D, dolny dalmierz wysokości, Pixhawk i Intel UP Board; to nie LD06.
- **Demonstracja:** pokładowe mapowanie i lokalizacja 2D w czasie rzeczywistym oraz omijanie przeszkód w pomieszczeniu około 4,8 × 3,7 m. Pilot wydawał komendy kierunku, więc lot był wspomagany/semi-autonomiczny.
- **Znaczenie:** potwierdza architekturę „360° LiDAR 2D + wysokość”, ale nie jej masę ani wykonalność na dronie 3,5″ i nie pełne mapowanie 3D.

### 9.6. Przykłady, których nie należy nadinterpretować

- [Praca dyplomowa o układach VL53L1X i Cartographerze](https://www.hte.hu/documents/10180/4663645/Rausch_Marcell_dolgozat.pdf) dotyczy głównie **symulacji/odtwarzania danych**, nie kompletnego lotu. Wskazuje, że kilka promieni może wystarczyć do 2D, ale nie stanowi dowodu sprzętowego na niezawodne 3D.
- Demonstracja CygLiDAR D2 na robocie naziemnym nie jest demonstracją drona.
- Projekt Unitree L1 na dronie 2,45 kg jest użyteczny jako ostrzeżenie mechaniczne, lecz nie dowodzi wykonalności na 3,5″.
- W przejrzanych źródłach nie znalazłem recenzowanej pracy pokazującej CygLiDAR D2 albo Unitree L1 na dronie rozmiaru zbliżonego do SEEKER35. Brak wyniku jest tu istotną informacją, nie dowodem, że taki montaż jest niemożliwy.

## 10. Tabela porównawcza

Masy, moce i ceny zestawów poniżej dotyczą samych wymienionych sensorów/płytek. Nie obejmują przewodów, mocowania, ochrony, mikrokontrolera, radia, przetwornic ani dodatkowej IMU.

| Opcja | Dane i pole widzenia | Praktyczny/katalogowy zasięg | Masa sensorów | Moc sensorów | Cena orientacyjna | Mapa kształtu pokoju | Nawigacja i przeszkody | Najważniejsza luka / ROS 2 |
|---|---|---|---:|---:|---:|---|---|---|
| **Unitree L1 PM/RM** | chmura 3D, 360° × 90°, 21,6 tys. efektywnych pkt/s | 10–20 m PM zależnie od reflektancji; znacznie ponad wymagane 5 m | 230 g | typ. 6 W; wejście 12 V/1 A | 249/309 USD | **bardzo dobra**, najbogatsza geometria | **bardzo dobra**, pełny azymut | ślepa dolna półsfera w typowym montażu; oficjalny ROS 2, głównie Foxy |
| **1 × CygLiDAR D2** | 2D 120° lub 3D 160 × 60, 120° × 65° | 2D do 7 m; 3D konserwatywnie 2 m | ok. 31 g | 1,2 W | 181,95 USD | średnia po obrotach, słaba podłoga/sufit | dobra z przodu, ślepy tył/boki | duże martwe strefy; oficjalny, mały pakiet ROS 2 |
| **3 × D2** | trzy szerokie fragmenty 3D, nominalnie 360° poziomo | 3D ok. 2 m | ok. 93 g | 3,6 W | 545,85 USD | dobra dla bliskich ścian, nadal ograniczony pion | dobra poziomo, ryzykowne granice pól | brak zakładki i wysoki koszt; ROS 2 jak wyżej |
| **6 × VL53L1X** | sześć pojedynczych stożków 15–27° | do 4 m idealnie; szary cel typowo znacznie krócej | ok. 3 g dla płytek Pololu | ok. 0,34 W typowo dla układów | 137,70 USD | **udowodniona** dla płaskich wnętrz, lecz bardzo rzadka | podstawowa; łatwo przeoczyć mały obiekt | ogromne luki, brak oficjalnego ROS 2; istnieją proste sterowniki społeczne |
| **6 × VL53L5CX** | sześć obrazów 8 × 8, każdy 45° × 45° | do 4 m katalogowo, zwykle mniej na ciemnych celach | ok. 11,4 g dla płytek Adafruit | ok. 1,3–1,9 W | 119,70 USD | **dobra przy ruchu/yaw**, góra i dół mierzone bezpośrednio | dobra lokalnie; cztery boczne sensory mają luki | brak oficjalnego ROS 2, ale kilka projektów i prac open source |
| **6 × VL53L8CX** | jak L5CX; lepsza praca w świetle, opcja SPI | 4 m idealnie; przy 5 klx i szarym celu ok. 1,15 m w 8 × 8 w teście ST | zależy od własnej płytki | ok. 1,3 W dla samych układów | ok. 45 EUR za 6 gołych układów albo ok. 84,63 EUR za 3 zestawy SATEL po 2 płytki, przed elektroniką hosta | potencjalnie najlepsza z macierzy ToF | dobra lokalnie, szczególnie w 4 × 4/wyższym FPS | trudniejsze szyny zasilania i mniej gotowego ROS 2 |
| **LD06 + 2 pionowe ToF** | 360° skan 2D + góra/dół | LD06 do 12 m na 70%; ToF zależnie od modelu | ok. 43–46 g + mocowanie | LD06 ok. 0,9 W, plus ToF | ok. 100–150 EUR/USD | **bardzo dobra 2D/2,5D**, nie gęste 3D | **bardzo dobra w poziomie** | przeszkody nad/pod płaszczyzną; sterownik ROS 2 społeczność/producent |

## 11. Rekomendacja dla SEEKER35

### Rekomendacja główna: etapowy układ ToF

Do pierwszego prototypu wybrałbym:

1. **cztery VL53L5CX poziomo** co 90°;
2. **jeden VL53L5CX w górę i jeden w dół**;
3. mikrokontroler STM32/ESP32 z liniami `XSHUT`, timestampami i filtrowanym zasilaniem;
4. IMU/stan z kontrolera lotu oraz PMW3901 albo VIO do przesunięcia w poziomie;
5. lekkie łącze do komputera z ROS 2, gdzie powstanie mapa i będzie optymalizowany graf;
6. okresowe, kontrolowane obroty yaw w miejscach z zapasem przestrzeni, aby wypełnić luki między polami widzenia.

**Dlaczego L5CX:** istnieją rzeczywiste wyniki na nano-dronach, otwarty kod, sterowniki społecznościowe i płytki o prostszym zasilaniu. **Dlaczego nie od razu L8CX:** parametry są lepsze, ale integracja kilku napięć i oprogramowania jest mniej dojrzała. Po działającym prototypie L5CX można ocenić, czy ograniczenie w świetle/zasięgu naprawdę uzasadnia migrację do L8CX.

Jeżeli najważniejszym wymaganiem okaże się **natychmiastowe 360° wykrywanie ścian bez wykonywania obrotu**, wybrałbym zamiast czterech poziomych ToF **LD06 + VL53L5CX/L8CX w górę i w dół**. To bardziej przewidywalne dla nawigacji po płaskim wnętrzu, ale mniej bogate w pionie.

### Kiedy wybrać inne warianty

- **VL53L1X:** gdy celem jest najlżejszy, najprostszy eksperyment wiernie zbliżony do pracy Karam i akceptowane są rzadkie dane oraz założenie płaskich ścian. Jest słabszy do bezpieczeństwa niż macierz 8 × 8.
- **CygLiDAR D2:** gdy potrzebny jest jeden przedni, gotowy moduł głębi, a 2 m wystarcza. Nie wybrałbym trzech D2 jako pierwszej konstrukcji ze względu na 93 g, cenę i brak mocnego przykładu na małym dronie.
- **Unitree L1:** gdy ważniejsza jest pełna chmura 3D niż masa i po teście okaże się, że napęd ma duży zapas. Wtedy dodałbym dolny ToF, zamontował L1 nad środkiem ciężkości i zaczął od lotów z masą zastępczą. Nie należy po prostu przykręcać działającego L1 do pierwszego prototypu: opisany projekt na większym dronie wskazuje na możliwe drgania wirnika sensora.

### Kolejność walidacji przed lotem autonomicznym

1. **Test materiałów na stole:** biała i ciemna ściana, mat, połysk, szkło, kąty 0–60°, odległości 0,2–5 m i różne oświetlenie. Zapisać odsetek nieważnych stref, szum i opóźnienie — nie tylko średnią.
2. **Makieta geometrii:** ręcznie przenosić gotowy pierścień sensorów po pokoju, obracać go i sprawdzić mapę offline. To szybko ujawni błędy osi, adresacji i timestampów.
3. **Bilans masy i ciągu:** zważyć komplet, wykonać próbę statyczną napędu oraz lot ręczny z masą zastępczą o tej samej masie i położeniu środka ciężkości. Zmierzyć gaz zawisu, prąd, temperaturę i czas lotu.
4. **Lot z rejestracją:** sensory tylko logują; operator steruje ręcznie. Porównać mapę z prostym pomiarem referencyjnym pomieszczenia.
5. **Lokalne zabezpieczenia:** najpierw ograniczenie prędkości/stop, potem omijanie przeszkód, a dopiero na końcu autonomiczna eksploracja.

## 12. Pytania, które najbardziej doprecyzują wybór

1. Jaki dokładnie wariant/rewizję ramy posiadasz i ile miejsca pozostaje nad stosem elektroniki oraz między tarczami śmigieł?
2. Jakie są silniki, KV, śmigła, akumulator, ESC i rzeczywista masa startowa obecnej konfiguracji? Jaki jest zmierzony ciąg na silnik i gaz/prąd zawisu?
3. Jakiego kontrolera lotu i oprogramowania używasz: Betaflight, ArduPilot, PX4 czy własnego? Czy dostępne są zsynchronizowane próbki IMU i stan estymatora?
4. Jaka dystrybucja ROS 2 ma działać na komputerze i jakie radio/łącze jest dostępne? Jaki jest akceptowalny spadek pakietów i opóźnienie?
5. Czy wymagane jest wykrywanie przeszkód w każdej chwili w pełnych 360°, czy dron może zatrzymać się i wykonać kontrolowany obrót yaw?
6. Jaki jest najmniejszy obiekt, który musi zostać niezawodnie wykryty, z jakiej odległości i przy jakiej maksymalnej prędkości lotu?
7. Czy wnętrza będą ciemne, zadymione, zapylone albo będą zawierały szkło, lustra, czarne zasłony i błyszczące podłogi?
8. Czy podłoga i sufit mają być tylko płaszczyznami ograniczającymi pomieszczenie, czy trzeba odwzorować belki, schody, otwory i zwisające elementy?
9. Czy ma powstać mapa po locie, mapa „prawie online” na komputerze, czy mapa musi bezpośrednio zamykać pętlę sterowania autonomicznego?
10. Jaki jest budżet masy, mocy i kosztu całego podsystemu percepcji — wraz z mocowaniem, przewodami, radiem i przetwornicami?

## 13. Ostateczna konkluzja

Dla deklarowanego celu nie trzeba od razu montować pełnego LiDAR-u 3D. Najbardziej zbliżony rozmiarem rzeczywisty eksperyment naukowy pokazuje, że **sześć kierunkowych ToF + IMU + optical flow + grafowy SLAM poza dronem** wystarcza do przybliżonego kształtu planarnego wnętrza. Zastąpienie jedno-punktowych VL53L1X przez VL53L5CX daje lepszą lokalną obserwację przeszkód przy nadal małej masie. Cena tej lekkości to martwe strefy i konieczność aktywnego yaw.

Unitree L1 pozostaje jakościowym punktem odniesienia i najprostszą drogą do bogatej chmury 3D, ale 230 g, 6 W, duży gabaryt i ślepa dolna półsfera czynią go ryzykownym pierwszym wyborem dla SEEKER35. Ostateczna decyzja powinna zapaść dopiero po pomiarze konkretnej ramy i układu napędowego oraz po teście całego sensora na rzeczywistych powierzchniach, nie na podstawie samego maksymalnego zasięgu z karty katalogowej.
