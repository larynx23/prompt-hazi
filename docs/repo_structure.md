# Repo szerkezet

A projekt modulokra bontott alap szerkezete:

- include/app: alkalmazas szintu publikus interfeszek
- include/core: konvertalo logika publikus interfeszei
- include/gui: Qt GUI publikus interfeszei
- src/app: alkalmazas orchestration implementacio
- src/core: konvertalo logika implementacio
- src/gui: Qt GUI implementacio (QMainWindow + paneles layout)
- tests: alap teszt celok (C++ unit/smoke tesztek)
- docs: dokumentacio

## Build

- Konfiguracio: cmake -S . -B build
- Forditas: cmake --build build
- Teszt: ctest --test-dir build

## GUI

Az alkalmazás Qt5-alapú grafikus felületet használ. A jelenlegi layout két egyenlő szélességű panelből áll:
- Bal oldal: bemeneti szövegmező (JSON/YAML/TOML)
- Jobb oldal: kimeneti szövegmező

A layout még kezdeti állapotú, a cél a későbbi konvertálási logika és a vezérlőgombok hozzáadása.
