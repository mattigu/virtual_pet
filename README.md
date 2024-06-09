# Interaktywny symulator zwierzaka
Autorzy: Marta Piraszewska, Mateusz Guliński, Aleksandra Szczypawka

## Cel Projektu
Celem projektu było stworzenie gry/symulatora opieki nad zwierzęciem, na kształt popularnych aplikacji.<br>

Zadaniem użytkownika jest dbanie o swojego wirtualnego pupila, poprzez
* Karmienie
* Mycie
* Usypianie
* Gry z nim w gry
* Przebieranie go

Dodatkowo można dokupować atrybuty takie jak jedzenie, ubrania, artykuły higieniczne.

## Uruchomienie
Po pobraniu repozytorium należy zainstalować bibliotekę sdl2.<br>

```
sudo apt update
sudo apt install libsdl2-dev
```
Może okazać się, że pomimo instalacji występują problemy z uruchomieniem biblioteki. Wtedy należy w pliku cmake wstawić ścieżkę do biblioteki. Można ją znaleźć wpisując:
```
sudo find /usr -name "libSDL2_ttf.so" 2>/dev/null
```

```
sudo find /usr -name "SDL_ttf.h" 2>/dev/null
```

## Krótka instrukcja obsługi
zmiana pokojów - strzałki prawo-lewo<br>
zmiana aktualnie wybranego atrybuty, spośród dostępnych atybutów - A(lewo), D (prawo)<br>
otworzenie/zamknięcie sklepu - i<br>
przycisk X uruchamia minigrę<br>
aby wykonać akcję z atrybutem należy kliknąć myszką na item, przytrzymać i przesunąć na zwierzaka. Wtedy zostanie wykonana akcja np nakarmienie, przedmiot wkorzystany, a statystki zwierzaka wzrosną<br>


## Szczegółowy opis rozygrywki
Statystki zwierzaka spadają wraz z czasem, a zadaniem użytkownika jest dbanie o potrzeby pupila.<br>
Statystki zwierzaka to paski znajdujące się na górze ekranu.<br>
* Jeśli jest głodny, należy przejść do kuchni i wybrać spośród dostępnego ekwipunku jedzenie. Nastęnie należy przytrzymać myszką na wybranym produkcie i przeciągnąć na zwierzaka - a on zje.
* Jeśli jest brudny, należy przejść do łazienki i wybrać spośród dostępnych atrybutów. Nastęnie należy przytrzymać myszką na wybranym produkcie i przeciągnąć na zwierzaka - a on zostanie umyty.
* Jeśli jest zmęczony, należy przejść do sypialni i przeciągnąć lampę na zwierzaka, a on zaśnie. Aby go obudzić ponownie przeciągnij na niego lampę.
* Uwaga! Zwierzak podczas snu nie może być karmiony, przebierany ani myty, opisane wyżej akcje nie zadziałają gdy będzie podczas snu.
* Jeśli ekwipunek jest pusty należy dokupić atrybut w sklepie(przycisk i, następnie kliknięcie na wybrany produkt. Jeśli masz wystrczającą ilość pieniędzy, zakup zostanie zrealizowany a produkt pojawi się w ekwipunku)
* Monety oraz punkty poziomu zbiera się podczas minigry ()
<img src="pet_in_kitchen.png" alt="pet in kitchen" width="400"/>
<img src="shop.png" alt="shop" width="400"/>


## Minigra
* Aby włączyć należy nacisnąć x
* Sterowanie: strzałki prawo-lewo
* Należy przesuwać zwierzaka tak, aby złapał jedzenie, natomiast unikać elementów, które jadalne nie są(np młotek, książka)
* Nie można dopuścić aby jedzenie spadło na ziemię
* Za każdy złapany atrybut zwierzak otrzymuje jedną monetę
* Podczas gry rośnie statystyka zabawy u zwierzaka

<img src="minigame.png" alt="minigame" width="400"/>