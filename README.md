# Reaktori 0.1

Soitettava kuvitteellinen voimalaitos. 16 stereoääntä, velocity ja ±2 puolisävelen pitch bend.
Tyypit ovat sointivärejä. Kaikki äänet syntyvät reaaliajassa ilman näytteitä.

Type-valikko muuttaa kuutta ominaisuutta yhdessä. Valinta vaihtuu pehmeästi, joten
saman soinnun voi pitää pohjassa eri tyyppejä kokeillessa.

| Numero | Type | Kuunneltava piirre |
|---|---|---|
| 0 | PWR | Pehmeä, kyllästyvä runkoääni |
| 1 | BWR | Nousevat kuplat |
| 2 | RBMK | Moottorien epätasainen syke |
| 3 | CANDU | Metallin ja lasimaisten äänten yhdistelmä |
| 4 | AGR | Ilmavirta |
| 5 | Sodium | Metallinen vaihemodulaatio |
| 6 | Molten salt | Hitaasti aaltoileva pohja |
| 7 | Research | Korkeiden osasävelten hohde |
| 8 | Fusion | Kirkas liikkuva spektri |

Place-valinnat 0–6 ovat valvomo, halli, turbiinit, tunneli, vesi, sydän ja talvi.
Ne muuttavat vaimennusta, kaikua sekä koneiston ja hohteen suhdetta. Halli on oletus.
Paikat ovat stereomiksauksia.

Muut säätimet järjestyksessä välillä 0–1

- Power ohjaa pohjasointia ja Coolant nesteen ja ilman ääniä.
- Afterglow määrää nousun ja hännän. Suurimmillaan häntä voi kuulua yli minuutin.
- Machinery säätää pumppuja, Clicks satunnaisia mittariääniä ja Blue glow yläsäveliä.
- Instability voimistaa metallisia sivuääniä.
- Spent fuel vaimentaa pidettyjä ääniä. Arvolla 1 sointu tulee esiin vasta vapautettaessa.
  Muisti käyttää samoja 16 ääntä, joten uusi kosketus samaan säveleen käyttää sen äänen uudelleen.

Renderöijän kaksi ensimmäistä argumenttia ovat Type ja Place kokonaislukuina.
Jälkihehku-oton arvot ovat 7 5 .5 .3 .9 .2 .1 .85 .4 .8.
## Kääntäminen

CMake 3.22+, C++20 ja verkkoyhteys JUCE 8.0.6:n hakemiseen.
Windowsissa Visual Studio 2022 ja Desktop development with C++.

    cmake -S . -B build
    cmake --build build --config Release

VST3 ja Standalone löytyvät build/Reaktori_artefacts/Release-kansiosta.
Ensiversiossa on JUCE-vakioeditori. Standalone tarvitsee MIDI-syötteen.

## Kuuntelutesti

Riippumaton renderöijä soittaa yhtä sointua 33 sekuntia ja jättää 12 sekuntia hännälle.
Valinnaiset argumentit ovat säätimien järjestyksessä.
Esimerkki Bashissa tai Windowsin cmd:ssä valmiilla render-ohjelmalla.

    g++ -O3 -std=c++20 render.cpp -o render
    ./render | ffmpeg -f f32le -ar 48000 -ac 2 -i - -b:a 320k demo.mp3

Testi tarkistaa hiljaisuuden, äänten kierrätyksen, lähtötason ja lyhyen hännän kolmella näytetaajuudella.

    g++ -O3 -std=c++20 test.cpp -o test-engine
    ./test-engine
