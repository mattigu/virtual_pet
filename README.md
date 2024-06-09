# Wirtualny pupil
Autorzy: Marta Piraszewska, Mateusz Guliński, Aleksandra Szczypawka

## Cel Projektu
Celem projektu było stworzenie gry/symulatora opieki nad zwierzęciem.<br>

Zadaniem użytkownika jest dbanie o swojego wirtualnego pupila. Gracz dba, aby zwierzak był:
* Najedzony
* Umytyt
* Wyspany
* Zadwolony
* Odpowiednio ubrany

Ponato można uruchomić minigrę, a także dokupować atrybuty: jedzenie, ubrania, artykuły higieniczne.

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
* Zmiana pokojów: strzałki prawo-lewo<br>
* Zmiana aktualnie wybranego atrybutu: A(lewo), D(prawo)<br>
* Otworzenie/zamknięcie sklepu: i<br>
* Uruchominie minigry: X<br>
* Poruszanie się w minigrze: strzałki prawo-lewo<br>
* Aby wykonać akcję z atrybutem, należy kliknąć myszką na przedmiot, przytrzymać i przesunąć na zwierzaka. Wtedy zostanie wykonana akcja np. nakarmienie, przedmiot wykorzystany, a statystki zwierzaka wzrosną.<br>


## Szczegółowy opis rozygrywki
Statystki zwierzaka to paski znajdujące się na górze ekranu.<br>
Spadają one wraz z czasem, a zadaniem użytkownika jest dbanie o potrzeby swojego pupila.<br>

* Jeśli jest głodny, należy przejść do kuchni, wybrać jedzenie i nakarmić zwierzaka (najechać myszką na przedmiot, przytrzymać przycisk i przesunąć na zwierzaka, patrz: Krótka instrukcja obsługi).
* Jeśli jest brudny, należy przejść do łazienki, wybrać atrykuł higieczniny, a zwierzak zostanie umyty.
* Jeśli jest zmęczony, należy przejść do sypialni i przeciągnąć lampę na zwierzaka, a on zaśnie. Aby go obudzić należy ponownie przeciągnąć na niego lampę.
* Uwaga! Zwierzak podczas snu nie może być karmiony, przebierany ani myty, opisane wyżej akcje nie zadziałają gdy będzie podczas snu.
* Jeśli ekwipunek jest pusty, należy dokupić atrybut w sklepie: przycisk i,  kliknięcie na wybrany produkt. Jeśli masz wystrczającą ilość pieniędzy, zakup zostanie zrealizowany, a produkt pojawi się w ekwipunku.
* Monety oraz punkty poziomu zbiera się podczas minigry.
<img src="pet_in_kitchen.png" alt="pet in kitchen" width="400"/>
<img src="shop.png" alt="shop" width="400"/>


## Minigra
* Włączenie: przycisk x
* Sterowanie: strzałki prawo-lewo
* Należy przesuwać zwierzaka tak, aby łapał jedzenie, natomiast unikał elementów, które nie są jadalne(np młotek, książka)
* Nie można dopuścić, aby jedzenie spadło na ziemię
* Za każdy złapany atrybut zwierzak otrzymuje jedną monetę
* Podczas gry rośnie statystyka zabawy u zwierzaka

<img src="minigame.png" alt="minigame" width="400"/>

## Dodatkowe informacje
Status gry jest zapisywany, można w dowolnym momencie wyłączyć ją i następnie wznowić.<br>