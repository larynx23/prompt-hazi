# Repo szerkezet

A projekt modulokra bontott alap szerkezete:

- include/app: alkalmazas szintu publikus interfeszek
- include/core: konvertalo logika publikus interfeszei
- include/gui: GUI reteg publikus interfeszei
- src/app: alkalmazas orchestration implementacio
- src/core: konvertalo logika implementacio
- src/gui: GUI implementacio
- tests: alap teszt celok
- docs: dokumentacio

## Build

- Konfiguracio: cmake -S . -B build
- Forditas: cmake --build build
- Teszt: ctest --test-dir build
