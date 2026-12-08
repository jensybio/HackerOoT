# Hero of Blocks — Reception BGM

**Dato:** 8. desember 2026  
**Musikk:** Indi-Go-Gos Concert (`NA_BGM_INDIGO_GO_CONCERT`)  
**Status:** Miks lydtestet i spillet; permanent arrangement gjenstår.

## Kunstnerisk intensjon

Musikken skal ønske spilleren velkommen med den ikoniske vokalen ved første gjennomspilling, og deretter trekke seg tilbake til et rolig, nedstrippet instrumentalt komp. Resepsjonen skal ikke føles som en evig pågående konsert. Saksofon- og trompetsoloene fjernes fra start. Musikken skal gi plass til SFX og karakterinteraksjoner.

## Mikserverdier

Verdiene er multiplikatorer fra HoB Music Mixer (127 = uendret originalnivå, 0 = stille), ikke absolutte kanalvolumer.

| Kanal (desimal) | Instrument | Første loop | Senere loops |
|---|---|---:|---:|
| 00 | | 127 | 127 |
| 01 | | 127 | 127 |
| 02 | Saksofon | 0 | 0 |
| 03 | | 127 | 127 |
| 04 | | 127 | 127 |
| 05 | Trompet | 0 | 0 |
| 06 | Piano | 87 | 87 |
| 07 | | 127 | 127 |
| 08 | | 127 | 127 |
| 09 | | 127 | 127 |
| 10 | Synth | 87 | 87 |
| 11 | | 127 | 127 |
| 12 | | 127 | 127 |
| 13 | Hovedvokal | 82 | 0 |
| 14 | Vokal-delay | 127* | 0 |
| 15 | | 127 | 127 |

* Kanal 14: 127 er foreløpig originalnivå, ikke en endelig separat lydtestet verdi. Test balansen mot hovedvokalen på 82. Kanal 14 inneholder en forsinket vokal som fungerer som en delay-effekt. Begge vokalkanalene skal være stille i senere loops.

## Implementering senere

- [ ] Overfør mikserverdiene til det permanente arrangementet av Indi-Go-Gos Concert for resepsjonen.
- [ ] Bevar originalens volumautomatisering, fades og musikalske uttrykk der de fortsatt er ønsket. Ikke erstatt grunnvolumene direkte med tallene ovenfor uten å ta hensyn til at dette er multiplikatorer.
- [ ] La hovedvokalen og delayen høres bare ved første gjennomspilling. La delayen klinge ut naturlig før det instrumentale arrangementet fortsetter.
- [ ] Test looping og overgangen til det instrumentale arrangementet i Ares.
- [ ] Test mot fottrinn, SFX og karakterinteraksjoner i resepsjonen.

## Debug Mixer — teknisk merknad

Miksen ble utviklet med HoB Music Viewer, som kan justere kanalvolum i sanntid. Ved restart av musikksekvensen kan lydmotoren nullstille volumskaleringen mens debug-arrayet beholder de gamle verdiene. Derfor er visningen ikke nødvendigvis identisk med faktisk lyd etter restart. Dette er et separat problem som gjenstår å løse i debug-verktøyet.
