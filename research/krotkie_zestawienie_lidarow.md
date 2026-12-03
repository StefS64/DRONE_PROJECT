# Krótkie zestawienie sensorów LiDAR/ToF do drona 3,5″

## Cel porównania

Zestawienie dotyczy sensorów rozważanych do drona DeepSpace SEEKER35 3,5″, który ma poruszać się w nieznanych wnętrzach, wykrywać przeszkody oraz tworzyć przybliżoną mapę ścian, podłogi i sufitu. W tym zastosowaniu liczą się nie tylko zasięg i jakość danych, ale też masa, pobór mocy, martwe strefy oraz łatwość integracji z ROS 2.

## Najważniejsze wnioski

**Unitree L1** zapewnia najbogatszą chmurę 3D i pełne 360° w poziomie. Ma duży zasięg i oficjalne wsparcie ROS 2, lecz waży 230 g, pobiera około 6 W i jest duży jak na drona 3,5″. W typowym ustawieniu widzi ściany oraz sufit, ale nie podłogę, dlatego wymaga dodatkowego czujnika skierowanego w dół. To rozwiązanie jakościowo najlepsze, ale obarczone największym ryzykiem mechanicznym i energetycznym.

**CygLiDAR D2** jest znacznie lżejszy i generuje obraz głębi 160 × 60 w polu 120° × 65°. Jeden moduł dobrze sprawdzi się jako przedni sensor, lecz pozostawia ślepe boki i tył, a jego bezpiecznie przyjmowany zasięg w trybie 3D wynosi około 2 m. Zastosowanie trzech modułów poprawia pokrycie poziome, ale zwiększa masę do około 93 g i koszt do około 546 USD, przez co wariant staje się mało atrakcyjny.

**VL53L1X** mierzy tylko jedną odległość. Układ sześciu czujników skierowanych do przodu, tyłu, na boki, w górę i w dół jest bardzo lekki i został skutecznie użyty w badaniach nad mapowaniem wnętrz przez mikrodrona. Powstająca mapa jest jednak rzadka i opiera się głównie na dużych, płaskich powierzchniach. Wąskie pola widzenia mogą łatwo pominąć małą przeszkodę.

**VL53L5CX** mierzy 64 strefy w polu 45° × 45°. Sześć modułów nadal waży niewiele, a każdy dostarcza mały obraz głębi zamiast pojedynczego pomiaru. Cztery sensory poziome nie zapewniają stałego pokrycia całych 360°, dlatego dron powinien okresowo obracać się wokół osi pionowej. Jest to najlepszy kompromis między masą, ceną, jakością danych i dojrzałością dostępnych przykładów badawczych.

**VL53L8CX** ma podobne pole widzenia i rozdzielczość jak VL53L5CX, ale lepiej radzi sobie ze światłem otoczenia oraz może korzystać z interfejsu SPI. Wymaga jednak bardziej złożonego zasilania i ma mniej gotowych integracji ROS 2. Jest dobrym kandydatem do kolejnej wersji systemu, gdy prototyp oparty na VL53L5CX potwierdzi założenia konstrukcyjne.

**LDROBOT LD06 z dwoma pionowymi ToF** zapewnia natychmiastowy skan 360° w jednej płaszczyźnie oraz osobne pomiary podłogi i sufitu. Jest bardzo dobry do nawigacji 2D i mapy 2,5D, ale może nie zauważyć przeszkód znajdujących się nad lub pod płaszczyzną skanowania. To najlepsza alternatywa, jeżeli ważniejsze od bogatej geometrii 3D jest ciągłe wykrywanie ścian dookoła drona.

## Rekomendacja

Do pierwszego prototypu najlepiej wybrać **sześć VL53L5CX**: cztery poziome co 90° oraz po jednym skierowanym w górę i w dół. Taki układ jest lekki, stosunkowo niedrogi i poparty wynikami badań na małych dronach. Wymaga jednak dobrej estymacji pozycji, synchronizacji z IMU oraz kontrolowanych obrotów yaw w celu uzupełniania martwych stref.

Jeżeli system musi widzieć ściany we wszystkich kierunkach bez obracania drona, lepszym wyborem będzie **LD06 oraz dwa pionowe sensory ToF**. **Unitree L1** warto rozważyć dopiero po pomiarze zapasu ciągu, próbie z masą zastępczą i sprawdzeniu miejsca na ramie.

| Wariant | Problem | Rodzaj danych i pole widzenia | Zasięg | Masa sensorów | Pobór mocy | Orientacyjny koszt | Najlepsze zastosowanie | Główne ograniczenie |
|---|---|---|---|---:|---:|---:|---|---|
| **[Rama SEEKER35](https://dronexpert.eu/rama-deepspace-seeker35-fpv-frame-35inch-dc-dla-dji-o4pro-p-16354.html)** *(odniesienie)* | — | — | — | 106 g (±5 g) | — | — | punkt odniesienia dla budżetu masy | — |
| **[Unitree L1](https://shop.unitree.com/products/unitree-4d-lidar-l1)** | za ciężki | chmura 3D, 360° × 90° | 10–30 m zależnie od wersji i celu | 230 g | ok. 6 W | 249–309 USD | najpełniejsze mapowanie 3D | duża masa i gabaryt; niewidoczna dolna półsfera |
| **[1 × CygLiDAR D2](https://www.sparkfun.com/cygbot-cyglidar-d2.html)** | martwe strefy | obraz 3D 160 × 60, 120° × 65° | ok. 2 m w 3D; do 7 m w 2D | ok. 31 g | 1,2 W | ok. 182 USD | przednie wykrywanie przeszkód | ślepe boki i tył, krótki zasięg 3D |
| **[3 × CygLiDAR D2](https://www.sparkfun.com/cygbot-cyglidar-d2.html)** | za ciężki i drogi | trzy szerokie obrazy głębi, nominalnie 360° poziomo | ok. 2 m w 3D | ok. 93 g | 3,6 W | ok. 546 USD | bliskie pokrycie dookoła | wysoka cena i masa, słabe pokrycie pionowe |
| **[6 × VL53L1X](https://www.pololu.com/product/3415)** | rzadka mapa | sześć pojedynczych pomiarów, stożki 15–27° | do 4 m w dobrych warunkach | ok. 3 g na płytkach Pololu | ok. 0,34 W | ok. 138 USD | najlżejsze mapowanie płaskich wnętrz | bardzo rzadka mapa i duże martwe strefy |
| **[6 × VL53L5CX](https://www.adafruit.com/product/6503)** | luki azymutalne | sześć obrazów 8 × 8, po 45° × 45° | do 4 m, mniej dla ciemnych celów | ok. 11,4 g na płytkach Adafruit | ok. 1,3–1,9 W | ok. 120 USD | lekki prototyp mapowania i nawigacji | luki w pokryciu poziomym; potrzebny obrót yaw |
| **[6 × VL53L8CX](https://www.pololu.com/product/3419)** | trudna integracja | sześć obrazów 8 × 8, po 45° × 45° | do 4 m w dobrych warunkach | zależna od płytki | ok. 1,3 W dla układów | od ok. 45 EUR za układy | lekki system ToF odporniejszy na światło | trudniejsze zasilanie i mniej gotowego ROS 2 |
| **[LD06](https://www.robot-maker.com/shop/capteurs/468-lidar-ld06-468.html) + 2 pionowe ToF** | brak 3D w pionie | skan 2D 360° oraz pomiar góra–dół | LD06 do 12 m na jasnym celu | ok. 43–46 g | ok. 0,9 W + ToF | ok. 100–150 EUR/USD | ciągła nawigacja 360° i mapa 2,5D | brak pełnej geometrii nad i pod płaszczyzną skanu |
