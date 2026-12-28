# Reaktori 0.2.0

Reaktori on soitettava kuvitteellinen voimalaitos. Sen 16 stereoääntä reagoivat
kosketusvoimakkuuteen ja ±2 puolisävelen pitch bendiin. Ääni syntyy reaaliajassa
ilman näytteitä. Reaktorityypit ovat tulkintoja siitä, mitä huoltotunnelin seinän
takana voisi kuvitella tapahtuvan.

## Miksi koneisto ja urku soivat eri tahtiin?

Kahden hiukan erivireisen äänen välinen huojunta tekee pitkästä soinnusta levottoman.
Tämä alkuperäinen interferenssiurku säilyy jokaisessa tyypissä. Sen rinnalla soi kaksi
uutta kerrosta, joita voi säätää itsenäisesti.

- **Foundation** (oletus 0,54) tuo lattiaan värinän. Kaksi hitaasti erkaantuvaa
  konetaajuutta pysyy tyypistä riippuen noin 32–47 hertsin tuntumassa. Mukana on
  myös niiden yläsäveliä ja 100 hertsin sähköhuminaa. Sointua vaihtaessa koneisto
  jatkaa samalla nopeudella. Vanha Machinery-pumppu seuraa edelleen alinta nuottia.
  Koneiston voimakkuus seuraa soittamista ja hiipuu äänten mukana.
- **Character** (oletus 0,73) sekoittaa urkuun tyypin oman aaltomuodon ja liikkeen.
  Täydelläkin asetuksella osa urusta jää kuuluviin. Ylimmissä rekistereissä uuden
  kerroksen voimakkuus vähenee korkeiden osasävelten hillitsemiseksi.

Kun molemmat säätimet ovat nollassa, käytössä on 0.1-version sointi.
Vanhan version tallennettu kymmenen säätimen tila ladataan automaattisesti näin.
Aiemmat parametrien tunnisteet ja järjestys säilyvät.

## Tyypit ja tilat

Type vaihtuu pehmeästi kesken pidetyn soinnun. Kunkin tyypin alkuperäisten
kuuden miksauspainon lisäksi Character tuo seuraavat erot.

| Numero | Type | Kuunneltava piirre |
|---|---|---|
| 0 | PWR | Kahden hitaasti huojuvan paineaallon yhteinen alaoktaavi |
| 1 | BWR | Kuplien rytmissä esiin nousevat ylä-äänet |
| 2 | RBMK | Eri tahtiin sykkivät tummat kanavat |
| 3 | CANDU | Kaksi epävireistä putkea, joiden väliä sointi kulkee |
| 4 | AGR | Kohinan karhentamat vokaalimaiset puhallukset |
| 5 | Sodium | Metallinen vaihemodulaatio epäharmonisella taajuussuhteella |
| 6 | Molten salt | Hidas liike alaoktaavin ja sen kolmannen osasävelen välillä |
| 7 | Research | Kolmannen, viidennen ja kuudennen osasävelen valonvälähdykset |
| 8 | Fusion | Sisäkkäinen vaihemodulaatio ja liikkuvat sivuäänet |

Place-valinnat 0–6 ovat valvomo, halli, turbiinit, tunneli, vesi, sydän ja talvi.
Ne muuttavat vaimennusta, kaikua sekä koneiston ja hohteen suhdetta. Halli on oletus.

**Seinän takana** syntyy valinnalla Tunnel (3). Character tuo kuulijan lähelle
ilmanvaihdon ja loisteputken sirinän. Samalla se vaimentaa kaukana soivan urun
ylätaajuuksia 270 hertsin alipäästösuotimella. Foundation kulkee seinän vaimennuksen
ohi, jotta jalkoihin asti tuntuva värinä säilyy. Kokeile CANDUlla samaa pitkää
sointua hallissa ja tunnelissa.

## Säätimet Powerista Spent fueliin (0–1)

- Power ohjaa pohjasointia ja Coolant nesteen ja ilman ääniä.
- Afterglow määrää nousun ja hännän. Suurimmillaan häntä voi kuulua yli minuutin.
- Machinery säätää pumppuja, Clicks satunnaisia mittariääniä ja Blue glow yläsäveliä.
- Instability voimistaa metallisia sivuääniä.
- Spent fuel vaimentaa pidettyjä ääniä. Arvolla 1 sointu tulee esiin vasta vapautettaessa.
  Muisti käyttää samoja 16 ääntä, joten uusi kosketus samaan säveleen käyttää sen äänen uudelleen.

Renderöijän argumentit ovat Type ja Place kokonaislukuina, sitten edellä luetellut kahdeksan säädintä ja viimeisinä Foundation sekä Character.
Jälkihehku-oton arvot ovat 7 5 .5 .3 .9 .2 .1 .85 .4 .8 0 0.

## Kääntäminen

CMake 3.22+, C++20 ja verkkoyhteys JUCE 8.0.6:n hakemiseen.
Windowsissa Visual Studio 2022 ja Desktop development with C++.

    cmake -S . -B build
    cmake --build build --config Release

VST3 ja Standalone löytyvät build/Reaktori_artefacts/Release-kansiosta.
Soittimessa on JUCE-vakioeditori. Standalone tarvitsee MIDI-syötteen.

## Kuuntelutesti

Pluginin kanssa saman Engine.h-moottorin jakava renderöijä soittaa yhtä sointua 33 sekuntia ja jättää 12 sekuntia hännälle.
Valinnaiset argumentit ovat säätimien järjestyksessä.
Esimerkki Bashissa tai Windowsin cmd:ssä valmiilla render-ohjelmalla.

    g++ -O3 -std=c++20 render.cpp -o render
    ./render | ffmpeg -f f32le -ar 48000 -ac 2 -i - -b:a 320k demo.mp3

CANDU-hallivertailun voi toistaa seuraavilla renderöijän argumenteilla.

- Alkuperäinen halli `3 1 .68 .45 .6 .54 .27 .54 .38 0 0 0`
- Uusi halli `3 1`
- Huoltotunneli `3 3`

Koekuuntelun 45 sekunnin MP3-otoissa äänenvoimakkuus on tasattu kiinteällä vahvistuksella ottoa kohden tasolle −18 LUFS. Raakarenderöijä säilyttää alkuperäiset tasoerot.

Testi vertaa uusia kerroksia erikseen kaikilla yhdeksällä tyypillä, tarkistaa tunnelin lähisoinnin ja testaa hiljaisuuden, äänten kierrätyksen, lähtötason ja lyhyen hännän kolmella näytetaajuudella.

    g++ -O3 -std=c++20 test.cpp -o test-engine
    ./test-engine
